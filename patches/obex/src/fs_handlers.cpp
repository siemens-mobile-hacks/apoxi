#include <Afs/Rfs/RootFileSystem.hpp>
#include <Afs/Rfs/File.hpp>
#include <Afs/Rfs/FileDataSink.hpp>
#include <Afs/Rfs/FileBinData.hpp>
#include <Afs/Rfs/Pathname.hpp>
#include <Kernel/MessageRouter.hpp>
#include <Obex/ObexHeader.hpp>
#include <Obex/ObexHeaderList.hpp>
#include <LcObexApp.h>
#include <LcObexPCSetPathMsg.h>
#include <LcObexPCPutHeaderMsg.h>
#include <LcObexPCPutDataMsg.h>
#include <LcObexPCPutDelMsg.h>
#include <LcObexPCGetHeaderMsg.h>
#include <LcObexPCDataReqMsg.h>
#include "obex.h"
#include "folder_listing.h"
#include "fs_path.h"
#include "PfeStorageDevice.h"

static_assert(__builtin_offsetof(LcObexApp, m_state) == LCOBEXAPP_STATE_OFFSET, "LCOBEXAPP_STATE_OFFSET");

namespace {

enum FsMode : uint8_t {
	FsModePcSuite = 0x01,
	FsModePfePut = 0x02,
};

enum SetPathFlag : uint8_t {
	SetPathBackup = 0x01,
	SetPathCreateAllowed = 0x02,
};

const int MAX_PATH_LENGTH = 200;
const uint32_t PUT_MAX_SIZE = 0x7fffffff;
const wchar_t ROOT_PATH[] = L"/";

bool HeaderName(const ObexHeaderList &headers, WString &name) {
	ObexHeaderList::ConstIterator header = headers.Find(ObexHeader::Name);
	if (!header.IsValid())
		return false;
	name = header->ToWString();
	return !name.IsEmpty();
}

template <class Msg, class Info>
void Post(const Info &info) {
	Msg msg(LcObexApp::GetInstance(), info);
	MessageRouter::Post(msg);
}

void PostSetPath(LcObexDataServer &server, uint8_t code) {
	server.m_setpath.code = code;
	server.m_setpath.mode = LcObexInfoModeFiles;
	server.m_setpath.folder = FOLDER_FS;
	Post<LcObexPCSetPathMsg>(server.m_setpath);
}

template <class Msg>
void PostPut(LcObexDataServer &server) {
	server.m_put.code = ObexObject::RespOk;
	server.m_put.mode = 0;
	server.m_put.flag = 0;
	Post<Msg>(server.m_put);
}

void ReleasePutSink(LcObexDataServer &server) {
	DataSink *sink = server.m_put.fs_sink;
	if (!sink)
		return;
	sink->Close();
	delete sink;
	server.m_put.fs_sink = nullptr;
}

void BeginPfePut(LcObexApp &app, uint16_t folder, uint32_t length) {
	LcObexPutInfo &put = app.m_server.m_put;
	app.m_get.name = app.m_put.name;
	app.m_setpath.folder = folder;
	put.fs_mode |= FsModePfePut;
	put.code = ObexObject::RespOk;
	put.mode = LcObexInfoModeObject;
	put.flag = 1;
	put.length = length;
	put.id = LC_OBEX_OBJECT_NEW;
}

void EndPfePut(LcObexApp &app) {
	LcObexPutInfo &put = app.m_server.m_put;
	if (!(put.fs_mode & FsModePfePut))
		return;
	put.fs_mode &= ~FsModePfePut;
	put.length = 0;
	app.m_put.name = app.m_get.name;
	app.m_setpath.folder = FOLDER_FS;
}

bool EnterFs(LcObexApp &app) {
	if (app.m_server.m_put.fs_mode & (FsModePcSuite | FsModePfePut))
		return false;
	if (app.m_setpath.folder != FOLDER_FS) {
		PfeStorageDevice::Install();
		app.m_put.name = ROOT_PATH;
		app.m_setpath.folder = FOLDER_FS;
	}
	return true;
}

}

extern "C" {

uint32_t fs_folder_listing(LcObexApp *app, uint16_t *folders) {
	if (EnterFs(*app)) {
		Path dir = FsToPath(app->m_put.name);
		bool listed = dir.GetStorageDeviceId().IsEmpty() ? FsListDevices() : FsListDirectory(dir);
		return listed ? FOLDER_LISTING_DONE : FOLDER_LISTING_FAILED;
	}
	if (app->m_setpath.folder == FOLDER_ROOT)
		return FsListCategories() ? FOLDER_LISTING_DONE : FOLDER_LISTING_FAILED;
	return app->PcXMLFolderEncProcess(folders) ? FOLDER_LISTING_WITH_FILES : FOLDER_LISTING_FAILED;
}

void fs_on_connect(LcObexDataServer *server, const ObexHeaderList &headers, UINT8 flags) {
	server->m_state = 0;
	server->m_put.fs_sink = nullptr;
	server->LcObexDataServer::OnConnect(headers, flags);
	server->m_put.fs_mode = server->m_state == 1 ? FsModePcSuite : 0;
}

void fs_on_set_path(LcObexDataServer *server, const ObexHeaderList &headers, UINT8 flags) {
	LcObexApp &app = *LcObexApp::GetInstance();
	if (!EnterFs(app)) {
		server->LcObexDataServer::OnSetPath(headers, flags);
		return;
	}

	WString &cwd = app.m_put.name;
	WString name;
	bool has_name = HeaderName(headers, name);
	Pathname parent(cwd);
	if (flags & SetPathBackup) {
		parent.RemoveLeaf();
	} else if (!has_name) {
		parent.Reset();
	}
	if (!has_name) {
		cwd = parent.ToWString();
		PostSetPath(*server, ObexObject::RespOk);
		return;
	}

	WString path = FsChildPath(parent.ToWString(), name);
	if (path.GetLength() > MAX_PATH_LENGTH) {
		PostSetPath(*server, ObexObject::RespNotFound);
		return;
	}
	FilePtr dir = RootFileSystem::GetFile(FsToPath(path));
	if (!dir.IsValid() || !dir->IsDirectory()) {
		if (!(flags & SetPathCreateAllowed)) {
			PostSetPath(*server, ObexObject::RespNotFound);
			return;
		}
		if (!dir.IsValid()) {
			PostSetPath(*server, ObexObject::RespForbidden);
			return;
		}
		if (!dir->CreateDir() && dir->GetLastError() != File::NoError) {
			PostSetPath(*server, ObexObject::RespForbidden);
			return;
		}
	}
	cwd = path;
	PostSetPath(*server, ObexObject::RespOk);
}

void fs_on_put_headers(LcObexDataServer *server, const ObexHeaderList &headers) {
	LcObexApp &app = *LcObexApp::GetInstance();
	EndPfePut(app);
	if (!EnterFs(app)) {
		server->LcObexDataServer::OnPutHeaders(headers);
		return;
	}
	ReleasePutSink(*server);
	WString &name = server->m_put.name;
	if (!HeaderName(headers, name)) {
		name = ROOT_PATH;
		PostPut<LcObexPCPutHeaderMsg>(*server);
		return;
	}
	uint16_t folder;
	if (!PfeStorageDevice::FindFolder(FsToPath(app.m_put.name), folder)) {
		PostPut<LcObexPCPutHeaderMsg>(*server);
		return;
	}
	ObexHeaderList::ConstIterator length = headers.Find(ObexHeader::Length);
	BeginPfePut(app, folder, length.IsValid() ? length->ToLong() : 0);
	Post<LcObexPCPutHeaderMsg>(server->m_put);
}

void fs_on_delete(LcObexDataServer *server) {
	LcObexApp &app = *LcObexApp::GetInstance();
	EndPfePut(app);
	if (!EnterFs(app)) {
		server->LcObexDataServer::OnDelete();
		return;
	}
	PostPut<LcObexPCPutDelMsg>(*server);
}

void fs_on_data_available(LcObexDataServer *server) {
	if (!EnterFs(*LcObexApp::GetInstance())) {
		server->LcObexDataServer::OnDataAvailable();
		return;
	}
	PostPut<LcObexPCPutDataMsg>(*server);
}

void fs_on_put_complete(LcObexDataServer *server, ObexResult result) {
	LcObexApp &app = *LcObexApp::GetInstance();
	if (EnterFs(app)) {
		ReleasePutSink(*server);
		app.m_put.flag = 0;
	}
	server->LcObexDataServer::OnPutComplete(result);
}

void fs_app_put_del(LcObexApp *app, const LcObexPutInfo &info) {
	if (!EnterFs(*app)) {
		app->PcPutDelMsgReceived(info);
		return;
	}
	Path path = FsToPath(FsChildPath(app->m_put.name, app->m_server.m_put.name));
	if (RootFileSystem::DeleteFile(path)) {
		app->PcResponseToRemoteDevice(ObexObject::RespOk);
		return;
	}
	if (RootFileSystem::IsDirectory(path)) {
		app->PcResponseToRemoteDevice(ObexObject::RespForbidden);
		return;
	}
	app->PcResponseToRemoteDevice(ObexObject::RespNotFound);
}

void fs_app_put_data(LcObexApp *app, const LcObexPutInfo &info) {
	LcObexDataServer &server = app->m_server;
	if (server.m_put.fs_mode & FsModePfePut) {
		Path target = FsToPath(FsChildPath(app->m_get.name, server.m_put.name));
		if (!RootFileSystem::IsDirectory(target))
			RootFileSystem::DeleteFile(target);
		app->PcPutDataMsgReceived(info);
		return;
	}
	if (!EnterFs(*app)) {
		app->PcPutDataMsgReceived(info);
		return;
	}
	ReleasePutSink(server);
	FilePtr file = RootFileSystem::GetFile(FsToPath(FsChildPath(app->m_put.name, server.m_put.name)));
	if (!file.IsValid()) {
		app->PcResponseToRemoteDevice(ObexObject::RespForbidden);
		return;
	}
	FileDataSink *sink = new FileDataSink(file, 0, TRUE);
	if (!sink) {
		app->PcResponseToRemoteDevice(ObexObject::RespInternalServerError);
		return;
	}
	if (!sink->Open()) {
		delete sink;
		app->PcResponseToRemoteDevice(ObexObject::RespForbidden);
		return;
	}
	server.m_put.fs_sink = sink;
	if (server.AcceptData(sink, PUT_MAX_SIZE, FALSE).IsError()) {
		ReleasePutSink(server);
		app->PcResponseToRemoteDevice(ObexObject::RespInternalServerError);
	}
}

void fs_app_put_data_comp(LcObexApp *app) {
	if (!EnterFs(*app)) {
		app->PcPutDataCompMsgReceived();
		return;
	}
	LcObexDataServer &server = app->m_server;
	bool received = server.m_put.fs_sink != nullptr;
	ReleasePutSink(server);
	app->PcResponseToRemoteDevice(received ? ObexObject::RespOk : ObexObject::RespInternalServerError);
}

void fs_app_put_comp(LcObexApp *app, const ObexResult &result) {
	app->PcPutCompMsgReceived(result);
	EndPfePut(*app);
}

void fs_on_get_headers(LcObexDataServer *server, const ObexHeaderList &headers) {
	if (!EnterFs(*LcObexApp::GetInstance()) || !HeaderName(headers, server->m_get.name)) {
		server->LcObexDataServer::OnGetHeaders(headers);
		return;
	}
	server->m_get.code = ObexObject::RespOk;
	server->m_get.mode = LcObexInfoModeObject;
	server->m_get.id = LC_OBEX_OBJECT_NEW;
	Post<LcObexPCGetHeaderMsg>(server->m_get);
}

void fs_on_data_requested(LcObexDataServer *server) {
	if (!EnterFs(*LcObexApp::GetInstance()) || server->m_get.mode == 0) {
		server->LcObexDataServer::OnDataRequested();
		return;
	}
	server->m_get.code = ObexObject::RespOk;
	Post<LcObexPCDataReqMsg>(server->m_get);
}

INT fs_get_object(LcObexApp *app) {
	if (!EnterFs(*app))
		return app->PcGetMyStuffObject();

	const WString &name = app->m_get.name;
	FilePtr file = RootFileSystem::GetFile(FsToPath(FsChildPath(app->m_put.name, name)));
	if (!file.IsValid())
		return ObexObject::RespNotFound;
	if (file->IsDirectory())
		return ObexObject::RespForbidden;
	BinData *data = FileBinData::CreateInstance(file);
	if (!data)
		return ObexObject::RespNotFound;

	LcObexDataServer &server = app->m_server;
	ObexHeaderList &headers = server.GetResponseHeaderList();
	headers.AddHeader(ObexHeader::Name, name);
	headers.AddHeader(ObexHeader::Length, data->GetLength());
	app->m_get_object = data;
	return server.ProvideData(data, FALSE).IsOk() ? ObexObject::RespOk : ObexObject::RespInternalServerError;
}

}
