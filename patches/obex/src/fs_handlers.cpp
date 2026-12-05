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
#include <string.h>
#include "obex.h"
#include "capability.h"
#include "storage_space.h"
#include "folder_listing.h"
#include "fs_path.h"
#include "PfeCategory.h"
#include "PfeStorageDevice.h"
#include "FsFileSink.h"
#include "FsFileBinData.h"

static_assert(__builtin_offsetof(LcObexApp, m_state) == LCOBEXAPP_STATE_OFFSET, "LCOBEXAPP_STATE_OFFSET");

namespace {

enum FsMode : uint8_t {
	FsModePcSuite = 0x01,
	FsModePfePut = 0x02,
	FsModeSink = 0x04,
	FsModeCapability = 0x08,
};

enum SetPathFlag : uint8_t {
	SetPathBackup = 0x01,
	SetPathCreateAllowed = 0x02,
};

const int MAX_PATH_LENGTH = 200;
const uint32_t PUT_MAX_SIZE = 0x7fffffff;
const wchar_t ROOT_PATH[] = L"/";
const char CAPABILITY_TYPE[] = "x-obex/capability";
const UINT8 LCOBEXAPP_STATE_GET_DATA = 0x0c;
#if defined(PANASONIC_VS7VQ21A)
const UINT OBEX_GET_FRAG_SIZE = OBEX_MAX_PACKET - OBEX_HANDLE_RESERVE - OBEX_BODY_RESERVE;
#else
const UINT OBEX_RESPONSE_HEADER = 3;
const UINT OBEX_CONNECTION_ID_HEADER = 5;
const UINT OBEX_BODY_HEADER = 3;
const UINT OBEX_GET_FRAG_SIZE = OBEX_MAX_PACKET - OBEX_RESPONSE_HEADER - OBEX_CONNECTION_ID_HEADER - OBEX_BODY_HEADER;
#endif

bool HeaderName(const ObexHeaderList &headers, WString &name) {
	ObexHeaderList::ConstIterator header = headers.Find(ObexHeader::Name);
	if (!header.IsValid())
		return false;
	name = header->ToWString();
	return !name.IsEmpty();
}

bool IsCapabilityRequest(const ObexHeaderList &headers) {
	if (headers.Find(ObexHeader::Name).IsValid())
		return false;
	ObexHeaderList::ConstIterator type = headers.Find(ObexHeader::Type);
	if (!type.IsValid())
		return false;
	String value = type->ToString();
	uint32_t length = sizeof(CAPABILITY_TYPE) - 1;
	return static_cast<uint32_t>(value.GetLength()) == length && !memcmp(value.GetCString(), CAPABILITY_TYPE, length);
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

bool DeleteFile(const Path &path) {
#if APOXI_NO_RFS_DELETE_FILE
	FilePtr file = RootFileSystem::GetFile(path);
	return file.IsValid() && file->Delete();
#else
	return RootFileSystem::DeleteFile(path);
#endif
}

bool ReleasePutSink(LcObexApp &app, bool complete) {
	LcObexPutInfo &put = app.m_server.m_put;
	if (!(put.fs_mode & FsModeSink))
		return false;
	DataSink *sink = put.fs_sink;
	bool written = sink->Close() && complete;
	delete sink;
	put.fs_mode &= ~FsModeSink;
	put.length = 0;
	if (!written)
		DeleteFile(FsToPath(FsChildPath(app.m_put.name, put.name)));
	return written;
}

bool FitsStorageDevice(const FilePtr &file, uint32_t length) {
	FsStorageSpace space;
	if (!FsGetStorageSpace(file->GetStorageDeviceId(), space))
		return false;
	UINT32 replaced = 0;
	if (!file->GetSize(replaced))
		replaced = 0;
	return length <= space.free + replaced;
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

#if APOXI_NO_RFS_DATA_ADAPTERS
void FlushPutSink(void *server_ptr) {
	LcObexPutInfo &put = static_cast<LcObexDataServer *>(server_ptr)->m_put;
	if (put.fs_mode & FsModePfePut || !(put.fs_mode & FsModeSink))
		return;
	static_cast<FsFileSink *>(put.fs_sink)->FlushPending();
}
#endif

DataSink *CreateFileSink(LcObexApp &app, const FilePtr &file) {
#if APOXI_NO_RFS_DATA_ADAPTERS
	return new FsFileSink(file, &app, FlushPutSink, &app.m_server);
#else
	return new FileDataSink(file, 0, TRUE);
#endif
}

BinData *CreateFileData(const FilePtr &file) {
#if APOXI_NO_RFS_DATA_ADAPTERS
	return FsFileBinData::CreateInstance(file);
#else
	return FileBinData::CreateInstance(file);
#endif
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

INT ProvideGetData(LcObexApp &app, BinData *data, const WString *name) {
	if (!data)
		return ObexObject::RespInternalServerError;
	LcObexDataServer &server = app.m_server;
	ObexHeaderList &headers = server.GetResponseHeaderList();
	if (name)
		headers.AddHeader(ObexHeader::Name, *name);
	headers.AddHeader(ObexHeader::Length, data->GetLength());
	app.m_get_object = data;
	app.m_state = LCOBEXAPP_STATE_GET_DATA;
	return server.ProvideData(data).IsOk() ? ObexObject::RespOk : ObexObject::RespInternalServerError;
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
	if (!PfeIsCategoryFolder(app->m_setpath.folder))
		return FOLDER_LISTING_WITH_FILES;
	return app->PcXMLFolderEncProcess(folders) ? FOLDER_LISTING_WITH_FILES : FOLDER_LISTING_FAILED;
}

void fs_on_connect(LcObexDataServer *server, const ObexHeaderList &headers, UINT8 flags) {
	server->m_state = 0;
	server->m_put.fs_sink = nullptr;
	server->SetGetFragSize(OBEX_GET_FRAG_SIZE);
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
	ReleasePutSink(app, false);
	WString &name = server->m_put.name;
	if (!HeaderName(headers, name)) {
		name = ROOT_PATH;
		PostPut<LcObexPCPutHeaderMsg>(*server);
		return;
	}
	ObexHeaderList::ConstIterator length_header = headers.Find(ObexHeader::Length);
	uint32_t length = length_header.IsValid() ? length_header->ToLong() : 0;
	uint16_t folder;
	if (!PfeStorageDevice::FindFolder(FsToPath(app.m_put.name), folder)) {
		PostPut<LcObexPCPutHeaderMsg>(*server);
		server->m_put.length = length;
		return;
	}
	BeginPfePut(app, folder, length);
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
		ReleasePutSink(app, !result.IsError());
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
	if (DeleteFile(path)) {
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
			DeleteFile(target);
		app->PcPutDataMsgReceived(info);
		return;
	}
	if (!EnterFs(*app)) {
		app->PcPutDataMsgReceived(info);
		return;
	}
	FilePtr file = RootFileSystem::GetFile(FsToPath(FsChildPath(app->m_put.name, server.m_put.name)));
	if (!file.IsValid() || file->IsReadOnly()) {
		app->PcResponseToRemoteDevice(ObexObject::RespForbidden);
		return;
	}
	if (!FitsStorageDevice(file, server.m_put.length)) {
		app->PcResponseToRemoteDevice(ObexObject::RespRequestedEntityTooLarge);
		return;
	}
	DataSink *sink = CreateFileSink(*app, file);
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
	server.m_put.fs_mode |= FsModeSink;
	if (server.AcceptData(sink, PUT_MAX_SIZE).IsError()) {
		ReleasePutSink(*app, false);
		app->PcResponseToRemoteDevice(ObexObject::RespInternalServerError);
	}
}

void fs_app_put_data_comp(LcObexApp *app) {
	if (!EnterFs(*app)) {
		app->PcPutDataCompMsgReceived();
		return;
	}
	bool written = ReleasePutSink(*app, true);
	app->PcResponseToRemoteDevice(written ? ObexObject::RespOk : ObexObject::RespInternalServerError);
}

void fs_app_put_comp(LcObexApp *app, const ObexResult &result) {
	app->PcPutCompMsgReceived(result);
	EndPfePut(*app);
}

void fs_on_get_headers(LcObexDataServer *server, const ObexHeaderList &headers) {
	if (!EnterFs(*LcObexApp::GetInstance())) {
		server->LcObexDataServer::OnGetHeaders(headers);
		return;
	}
	if (IsCapabilityRequest(headers)) {
		server->m_put.fs_mode |= FsModeCapability;
		server->m_get.name = WString();
	} else if (!HeaderName(headers, server->m_get.name)) {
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

BOOLEAN fs_change_to_id(LcObexDataServer *server, WString name, UINT8 mode, UINT16 *id) {
	if (EnterFs(*LcObexApp::GetInstance()))
		return TRUE;
	return server->ChangeToId(name, mode, id);
}

INT fs_get_object(LcObexApp *app) {
	if (!EnterFs(*app))
		return app->PcGetMyStuffObject();

	LcObexDataServer &server = app->m_server;
	if (server.m_put.fs_mode & FsModeCapability) {
		server.m_put.fs_mode &= ~FsModeCapability;
		return ProvideGetData(*app, FsCreateCapability(), nullptr);
	}
	const WString &name = app->m_get.name;
	FilePtr file = RootFileSystem::GetFile(FsToPath(FsChildPath(app->m_put.name, name)));
	if (!file.IsValid())
		return ObexObject::RespNotFound;
	if (file->IsDirectory())
		return ObexObject::RespForbidden;
	BinData *data = CreateFileData(file);
	if (!data)
		return ObexObject::RespNotFound;
	return ProvideGetData(*app, data, &name);
}

}
