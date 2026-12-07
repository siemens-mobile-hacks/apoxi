#include <string.h>
#include <Kernel/MessageRouter.hpp>
#include <Kernel/MsgTypes.hpp>
#include <LcObexApp.h>
#include "FsFileBinData.h"
#include "obex.h"

#if APOXI_NO_RFS_DATA_ADAPTERS
FsFileBinData::FsFileBinData(const FilePtr &file, uint32_t length, ReadAhead *ahead) :
	m_file(file), m_length(length), m_ahead(ahead) {
	if (m_ahead)
		m_ahead->owner = this;
}

FsFileBinData::~FsFileBinData() {
	if (m_ahead) {
		m_ahead->owner = nullptr;
		Release(m_ahead);
	}
	m_file->Close();
}

BinData *FsFileBinData::CreateInstance(const FilePtr &file) {
	UINT32 length;
	if (!file->Open(File::ReadOnlyMode))
		return nullptr;
	if (!file->GetSize(length)) {
		file->Close();
		return nullptr;
	}
	uint8_t *buffer = new uint8_t[OBEX_MAX_PACKET];
	ReadAhead *ahead = buffer ? new ReadAhead{nullptr, 1, buffer, 0, 0, 0} : nullptr;
	if (buffer && !ahead)
		delete[] buffer;
	BinData *data = new FsFileBinData(file, length, ahead);
	if (!data) {
		if (ahead)
			Release(ahead);
		file->Close();
	}
	return data;
}

BOOLEAN FsFileBinData::Read(UINT32 idx, UINT8 &val) const {
	return Read(idx, &val, 1) == 1;
}

UINT32 FsFileBinData::Read(UINT32 idx, void *buf, UINT32 byte_count) const {
	if (idx >= m_length)
		return 0;
	if (byte_count > m_length - idx)
		byte_count = m_length - idx;
	UINT32 bytes_read = 0;
	if (m_ahead && m_ahead->size && idx == m_ahead->offset && byte_count <= m_ahead->size) {
		memcpy(buf, m_ahead->buffer, byte_count);
		bytes_read = byte_count;
	} else if (!m_file->Read(buf, idx, byte_count, bytes_read)) {
		return 0;
	}
	PostReadAhead(idx + bytes_read, byte_count);
	return bytes_read;
}

void FsFileBinData::PostReadAhead(uint32_t offset, uint32_t size) const {
	if (!m_ahead)
		return;
	m_ahead->size = 0;
	if (offset >= m_length || size > OBEX_MAX_PACKET)
		return;
	m_ahead->offset = offset;
	m_ahead->wanted = m_length - offset < size ? m_length - offset : size;
	m_ahead->refs++;
	ContextExecuteMsg msg(LcObexApp::GetInstance(), OnReadAheadMsg, m_ahead);
	MessageRouter::Post(msg);
}

void FsFileBinData::OnReadAheadMsg(void *ahead_ptr) {
	ReadAhead *ahead = static_cast<ReadAhead *>(ahead_ptr);
	if (ahead->owner && ahead->wanted) {
		uint32_t size = ahead->wanted;
		ahead->wanted = 0;
		UINT32 bytes_read = 0;
		if (ahead->owner->m_file->Read(ahead->buffer, ahead->offset, size, bytes_read) && bytes_read == size)
			ahead->size = size;
	}
	Release(ahead);
}

void FsFileBinData::Release(ReadAhead *ahead) {
	if (--ahead->refs)
		return;
	delete[] ahead->buffer;
	delete ahead;
}
#endif
