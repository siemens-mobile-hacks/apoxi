#include <my_stuff.h>
#include <MsFile.h>
#include <PFileBinData.h>
#include "PfeFile.h"
#include "PfeStorageDevice.h"
#include "pfe_database.h"

PfeFile::PfeFile(const Pathname &pathname, const PfeNode &node) :
	File(pathname, WString(PfeStorageDevice::DEVICE_ID)), m_node(node), m_data(nullptr), m_size(node.size) {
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
	return TRUE;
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
	bool deleted = false;
	if (m_node.kind == PfeNode::File) {
		deleted = PfeDeleteFile(m_node.file);
	} else if (m_node.kind == PfeNode::Folder && !m_node.IsCategoryFolder()) {
		MsFile *file = new MsFile(MS_FILE_MODE);
		deleted = file && file->DeleteFolder(m_node.folder) == MsOk;
		delete file;
	}
	return deleted ? TRUE : Fail(AccessDeniedError);
}

BOOLEAN PfeFile::GetSize(UINT32 &size) const {
	if (m_node.kind != PfeNode::File)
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
