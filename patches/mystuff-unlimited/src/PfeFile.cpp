#include <my_stuff.h>
#include <MsFile.h>
#include <PFileBinData.h>
#include <PanaFileDataSink.h>
#include "PfeFile.h"
#include "PfeStorageDevice.h"
#include "pfe_database.h"

#if !MS_HAS_STREAMING_SINK
namespace {

const uint32_t UNKNOWN_SIZE_DECLARED = 1;

}
#endif

PfeFile::PfeFile(const Pathname &pathname, const PfeNode &node) :
	File(pathname, WString(PfeStorageDevice::DEVICE_ID)), m_node(node), m_data(nullptr), m_sink(nullptr),
	m_sink_folder(0), m_size(node.size) {
}

PfeFile::~PfeFile() {
	Close();
}

BOOLEAN PfeFile::Open(OpenMode open_mode) {
	if (open_mode != ReadOnlyMode || m_node.kind != PfeNode::File)
		return Fail(AccessDeniedError);
	if (!m_data)
		m_data = PFileBinData::CreateInstance(MS_CLIENT_LCOBEX, m_node.file);
	if (!m_data)
		return Fail(OpeningError);
	m_size = m_data->GetLength();
	m_state.m_open_mode = open_mode;
	m_state.m_cur_file_pos = 0;
	return TRUE;
}

BOOLEAN PfeFile::Close() {
	if (m_data) {
		m_data->ReleaseInstance();
		m_data = nullptr;
	}
	if (!m_sink)
		return TRUE;
	bool registered = CloseAndRegisterSink();
	m_sink->ReleaseInstance();
	m_sink = nullptr;
	return registered ? TRUE : Fail(WriteError);
}

bool PfeFile::CloseAndRegisterSink() {
#if !MS_HAS_STREAMING_SINK
	if (!m_size)
		return false;
	m_sink->m_data_size = m_size;
	m_sink->m_info.size = m_size;
	m_sink->m_header.data_size = m_size;
#endif
#if MS_HAS_SINK_CONTENT_INFO
	return m_sink->Close() && m_sink->RegisterFile(m_sink_folder, MS_DRM_NONE, 0);
#else
	return m_sink->Close() && m_sink->RegisterFile(m_sink_folder, MS_DRM_NONE);
#endif
}

BOOLEAN PfeFile::Create(UINT32 size) {
	if (IsOpen())
		return Fail(AlreadyOpenError);
	if (m_node.kind != PfeNode::NotFound)
		return Fail(AlreadyExistsError);
	Pathname parent(GetPath().GetPathname());
	WString name = parent.GetLeaf();
	parent.RemoveLeaf();
	PfeNode parent_node = PfeNode::Resolve(parent);
	if (parent_node.kind != PfeNode::Folder)
		return Fail(AccessDeniedError);
	m_sink = CreateSink(name, size);
	if (!m_sink)
		return Fail(OpeningError);
	m_sink_folder = parent_node.folder;
	m_size = 0;
	m_state.m_open_mode = ReadAndWriteMode;
	m_state.m_cur_file_pos = 0;
	return TRUE;
}

PanaFileDataSink *PfeFile::CreateSink(const WString &name, UINT32 size) const {
#if MS_HAS_STREAMING_SINK
	if (!size)
		return PanaFileDataSink::CreateStreamingInstance(name.GetCString(), MS_DRM_NONE, MS_CLIENT_LCOBEX,
			MS_CONTENT_BY_NAME);
#else
	if (!size)
		size = UNKNOWN_SIZE_DECLARED;
#endif
#if MS_HAS_SINK_CONTENT_INFO
	return PanaFileDataSink::CreateInstance(name.GetCString(), size, MS_DRM_NONE, MS_CLIENT_LCOBEX,
		MS_CONTENT_BY_NAME, nullptr, 0);
#else
	return PanaFileDataSink::CreateInstance(name.GetCString(), size, MS_DRM_NONE, MS_CLIENT_LCOBEX);
#endif
}

BOOLEAN PfeFile::CreateDir() {
	if (m_node.kind != PfeNode::NotFound)
		return Fail(AccessDeniedError);
	Pathname parent(GetPath().GetPathname());
	WString name = parent.GetLeaf();
	parent.RemoveLeaf();
	PfeNode parent_node = PfeNode::Resolve(parent);
	if (!parent_node.IsCategoryFolder())
		return Fail(AccessDeniedError);
	MsFile *file = new MsFile(MS_FILE_MODE);
	if (!file)
		return Fail(AccessDeniedError);
	uint16_t id = 0;
	bool created = file->CreateFolder(id, name.GetCString(), parent_node.category->type) == MsOk;
	delete file;
	return created ? TRUE : Fail(AccessDeniedError);
}

BOOLEAN PfeFile::Delete() {
	if (m_sink) {
		m_sink->ReleaseInstance();
		m_sink = nullptr;
		return TRUE;
	}
	bool deleted = false;
	if (m_node.kind == PfeNode::File) {
		deleted = PfeDeleteFile(m_node.file);
	} else if (m_node.kind == PfeNode::Folder && !m_node.IsCategoryFolder()) {
		MsFile *file = new MsFile(MS_FILE_MODE);
		deleted = file && file->DeleteFolder(m_node.folder) == MsOk;
		delete file;
	}
	if (!deleted)
		return Fail(AccessDeniedError);
	m_node.kind = PfeNode::NotFound;
	return TRUE;
}

BOOLEAN PfeFile::GetSize(UINT32 &size) const {
	if (m_node.kind != PfeNode::File && !m_sink)
		return Fail(OperationNotAllowedError);
	size = m_size;
	return TRUE;
}

BOOLEAN PfeFile::DoRead(void *buffer, UINT32 offset, UINT32 count) {
	uint32_t bytes_read;
	return DoRead(buffer, offset, count, bytes_read) && bytes_read == count;
}

BOOLEAN PfeFile::DoRead(void *buffer, UINT32 offset, UINT32 max_count, UINT32 &bytes_read) {
	bytes_read = 0;
	if (!m_data)
		return Fail(NotOpenError);
	if (offset > m_size)
		return Fail(RangeError);
	if (max_count > m_size - offset)
		max_count = m_size - offset;
	if (max_count)
		bytes_read = m_data->Read(offset, buffer, max_count);
	if (bytes_read != max_count)
		return Fail(IOError);
	return TRUE;
}

BOOLEAN PfeFile::DoWrite(const void *buffer, UINT32 offset, UINT32 count) {
	if (!m_sink)
		return Fail(NotOpenError);
	if (offset != m_size)
		return Fail(OperationNotAllowedError);
#if !MS_HAS_STREAMING_SINK
	if (count > MS_MAX_FILE_SIZE - m_size)
		return Fail(WriteError);
#endif
	if (m_sink->Write(buffer, count) != count)
		return Fail(WriteError);
	m_size += count;
	return TRUE;
}

#if !APOXI_NO_FILE_STREAMING
BOOLEAN PfeFile::DoReadStreaming(void *buffer, UINT32 count, UINT32 &bytes_read) {
	if (!DoRead(buffer, m_state.m_cur_file_pos, count, bytes_read))
		return FALSE;
	m_state.m_cur_file_pos += bytes_read;
	return TRUE;
}
#endif

BOOLEAN PfeFile::Fail(Error error) const {
	m_state.m_last_error = error;
	return FALSE;
}
