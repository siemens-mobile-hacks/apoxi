#include <Kernel/Os/OsClass.hpp>
#include <GoepConfig.h>
#include <GoepConnection.h>
#include <ObexHandle.h>
#include <ObexRegisterServerReq.h>
#include "obex.h"
#include "goep_buffers.h"

namespace {

const UINT16 GOEP_CONNECTIONS = 2;
const UINT16 GOEP_RESEND_DELAY_MS = 1;
const int OBEX_HANDLES = 4;

UINT8 **ObexHandleBuffers(UINT8 *goep_buffers) {
	return reinterpret_cast<UINT8 **>(goep_buffers + GOEP_CONNECTIONS * OBEX_MAX_PACKET);
}

uint32_t *SdpRetryChannels(UINT8 *goep_buffers) {
	return reinterpret_cast<uint32_t *>(ObexHandleBuffers(goep_buffers) + OBEX_HANDLES);
}

UINT8 *AllocGoepBuffers() {
	UINT32 size = GOEP_CONNECTIONS * OBEX_MAX_PACKET + OBEX_HANDLES * sizeof(UINT8 *) + sizeof(uint32_t);
	UINT8 *buffers = static_cast<UINT8 *>(Os::Alloc(size));
	if (!buffers)
		return nullptr;
	UINT8 **handle_buffers = ObexHandleBuffers(buffers);
	for (int i = 0; i < OBEX_HANDLES; i++)
		handle_buffers[i] = nullptr;
	*SdpRetryChannels(buffers) = 0;
	return buffers;
}

}

uint32_t *FsFindSdpRetryChannels() {
	return goep_connections && goep_connections[0].buffer ? SdpRetryChannels(goep_connections[0].buffer) : nullptr;
}

extern "C" {

UINT8 *fs_bt_setup_goep_connection(UINT32 index) {
	UINT8 *buffer;
	if (index) {
		buffer = goep_connections[0].buffer + index * OBEX_MAX_PACKET;
	} else {
		buffer = AllocGoepBuffers();
		goep_config.resend_delay = GOEP_RESEND_DELAY_MS;
		goep_config.max_packet = OBEX_MAX_PACKET;
	}
	goep_connections[index].buffer = buffer;
	return buffer;
}

void fs_bt_obex_handle_buffer(ObexHandle *handle, const ObexRegisterServerReq *req) {
	handle->is_client = FALSE;
	UINT8 *goep_buffers = goep_connections[0].buffer;
	UINT8 *buffer = nullptr;
	if (goep_buffers) {
		UINT8 *&handle_buffer = ObexHandleBuffers(goep_buffers)[handle - obex_handles];
		if (!handle_buffer)
			handle_buffer = static_cast<UINT8 *>(Os::Alloc(OBEX_MAX_PACKET));
		buffer = handle_buffer;
	}
	if (!buffer) {
		handle->buffer = req->header_buffer;
		handle->buffer_room = req->header_buffer_size - OBEX_HANDLE_RESERVE;
		return;
	}
	handle->buffer = buffer;
	handle->buffer_room = OBEX_MAX_PACKET - OBEX_HANDLE_RESERVE;
}

}
