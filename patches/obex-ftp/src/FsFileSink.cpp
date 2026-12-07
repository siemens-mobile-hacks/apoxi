#include <string.h>
#include <Afs/Rfs/RootFileSystem.hpp>
#include <Afs/Rfs/StorageDevice.hpp>
#include "FsFileSink.h"
#include "obex.h"

namespace {

const uint32_t MIN_BUFFER_SIZE = 0x4000;
const uint32_t PACKET_SIZE = OBEX_MAX_PACKET > MIN_BUFFER_SIZE ? OBEX_MAX_PACKET : MIN_BUFFER_SIZE;

uint32_t BufferSize(const FilePtr &file) {
#if !APOXI_NO_STORAGE_GEOMETRY
	StorageDevicePtr device = RootFileSystem::GetStorageDevice(file->GetStorageDeviceId());
	UINT32 cluster = 0;
	if (device.IsValid() && device->GetClusterSize(cluster) && cluster && cluster <= PACKET_SIZE)
		return PACKET_SIZE / cluster * cluster;
#endif
	return PACKET_SIZE;
}

}

FsFileSink::FsFileSink(const FilePtr &file, ExecutionContext *context, ContextExecuteMsg::CallbackFn flush,
	void *flush_arg) :
	DataSink(c_drm_invalid_local_id), m_file(file), m_context(context), m_flush(flush),
	m_flush_arg(flush_arg), m_size(0),
	m_buffer_size(BufferSize(file)),
	m_buffers{new uint8_t[m_buffer_size], new uint8_t[m_buffer_size]},
	m_active(m_buffers[0]), m_buffered(0), m_pending(nullptr), m_pending_offset(0), m_failed(false) {
}

FsFileSink::~FsFileSink() {
	Close();
	delete[] m_buffers[0];
	delete[] m_buffers[1];
}

BOOLEAN FsFileSink::Open() {
	m_size = 0;
	m_buffered = 0;
	m_pending = nullptr;
	m_failed = false;
	if (m_file->Create(0))
		return TRUE;
	return m_file->Delete() && m_file->Create(0);
}

BOOLEAN FsFileSink::Close() {
	if (!m_file->IsOpen())
		return !m_failed;
	bool flushed = FlushPending() && FlushActive();
	bool closed = m_file->Close();
	return flushed && closed && !m_failed;
}

BOOLEAN FsFileSink::IsOpen() const {
	return m_file->IsOpen();
}

UINT32 FsFileSink::Write(const void *buf, UINT32 nbytes) {
	return Write(m_size, buf, nbytes);
}

UINT32 FsFileSink::Write(UINT32 offset, const void *buf, UINT32 nbytes) {
	if (m_failed)
		return 0;
	if (!m_buffers[0] || !m_buffers[1] || offset != m_size) {
		if (!FlushPending() || !FlushActive() || !m_file->Write(buf, offset, nbytes))
			return 0;
		if (offset + nbytes > m_size)
			m_size = offset + nbytes;
		return nbytes;
	}
	const uint8_t *data = static_cast<const uint8_t *>(buf);
	uint32_t left = nbytes;
	while (left) {
		uint32_t part = m_buffer_size - m_buffered;
		if (part > left)
			part = left;
		memcpy(m_active + m_buffered, data, part);
		m_buffered += part;
		m_size += part;
		data += part;
		left -= part;
		if (m_buffered == m_buffer_size) {
			if (!FlushPending())
				return 0;
			QueueActive();
		}
	}
	return nbytes;
}

BOOLEAN FsFileSink::GetSize(UINT32 &size) const {
	size = m_size;
	return TRUE;
}

bool FsFileSink::FlushPending() {
	if (!m_pending)
		return !m_failed;
	uint8_t *pending = m_pending;
	m_pending = nullptr;
	if (!m_file->Write(pending, m_pending_offset, m_buffer_size))
		m_failed = true;
	return !m_failed;
}

bool FsFileSink::FlushActive() {
	if (!m_buffered)
		return true;
	uint32_t buffered = m_buffered;
	m_buffered = 0;
	return m_file->Write(m_active, m_size - buffered, buffered);
}

void FsFileSink::QueueActive() {
	m_pending = m_active;
	m_pending_offset = m_size - m_buffer_size;
	m_active = m_active == m_buffers[0] ? m_buffers[1] : m_buffers[0];
	m_buffered = 0;
	ContextExecuteMsg msg(m_context, m_flush, m_flush_arg);
	MessageRouter::Post(msg);
}
