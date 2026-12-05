#include <stddef.h>
#include <Kernel/Os/OsClass.hpp>
#include <BtLpParamDefaults.h>
#include <BtParam.h>
#include <BtPlatformPool.h>
#include <GoepConnection.h>
#include <ObexHandle.h>
#include <ObexRegisterServerReq.h>
#include "obex.h"

namespace {

const UINT16 GOEP_CONNECTIONS = 2;
const int OBEX_HANDLES = 4;

const UINT16 BT_PARAM_HCI_MAX_RX_PACKET = 0x100;
const UINT16 BT_PARAM_HCI_MAX_TX_PACKET = 0x101;
const UINT16 BT_PARAM_LP_FIRST = 0xa101;
const UINT16 BT_PARAM_L2CAP_MTU = 0x403;
const UINT16 BT_PARAM_RFCOMM_MAX_FRAME = 0x502;
const UINT16 BT_PARAM_L2CAP_RESEND_DELAY = 0x406;
const UINT16 BT_PARAM_GOEP_RESEND_DELAY = 0xc00;
const UINT16 BT_PARAM_GOEP_MAX_PACKET = 0xc02;
const UINT16 BT_PARAM_GOEP_CONNECTIONS = 0xc04;
const INT32 RESEND_DELAY_MS = 1;
const INT32 L2CAP_MTU = 1013;
const INT32 HCI_ACL_HEADER = 4;
const INT32 L2CAP_HEADER = 4;
const INT32 HCI_MAX_PACKET = L2CAP_MTU + L2CAP_HEADER + HCI_ACL_HEADER;
static_assert(RFCOMM_MAX_FRAME % 4 == 0 && RFCOMM_MAX_FRAME / 4 <= 0xff, "RFCOMM_MAX_FRAME must fit movs and lsls #2");
const size_t LP_PARAM_COUNT = sizeof(bt_lp_param_defaults.values) / sizeof(bt_lp_param_defaults.values[0]);

BtParam *FindParam(BtParam *params, UINT16 id) {
	for (BtParam *param = params; param->id; param++) {
		if (param->id == id)
			return param;
	}
	return nullptr;
}

void SetParam(BtParam *params, UINT16 id, INT32 value) {
	BtParam *param = FindParam(params, id);
	if (param)
		param->value = value;
}

UINT8 **ObexHandleBuffers(UINT8 *goep_buffers) {
	return reinterpret_cast<UINT8 **>(goep_buffers + GOEP_CONNECTIONS * OBEX_MAX_PACKET);
}

}

extern "C" {

void fs_bt_set_params(BtParam *params) {
	BtParam *lp_params = FindParam(params, BT_PARAM_LP_FIRST);
	if (lp_params) {
		for (size_t i = 0; i < LP_PARAM_COUNT - 1; i++)
			lp_params[i].value = bt_lp_param_defaults.values[i];
		lp_params[LP_PARAM_COUNT - 1].value = bt_lp_param_defaults.values[LP_PARAM_COUNT - 1] >> 1;
	}
	SetParam(params, BT_PARAM_L2CAP_RESEND_DELAY, RESEND_DELAY_MS);
	SetParam(params, BT_PARAM_GOEP_RESEND_DELAY, RESEND_DELAY_MS);
	SetParam(params, BT_PARAM_GOEP_MAX_PACKET, OBEX_MAX_PACKET);
	SetParam(params, BT_PARAM_GOEP_CONNECTIONS, GOEP_CONNECTIONS);
	SetParam(params, BT_PARAM_HCI_MAX_RX_PACKET, HCI_MAX_PACKET);
	SetParam(params, BT_PARAM_HCI_MAX_TX_PACKET, HCI_MAX_PACKET);
	SetParam(params, BT_PARAM_L2CAP_MTU, L2CAP_MTU);
	SetParam(params, BT_PARAM_RFCOMM_MAX_FRAME, RFCOMM_MAX_FRAME);
}

void *fs_bt_platform_static_alloc(UINT32 size) {
	size = (size + 3) & ~3u;
	BtPlatformPool &pool = bt_platform_pool;
	if (static_cast<UINT32>(pool.end - pool.next) < size)
		return Os::Alloc(size);
	void *block = pool.next;
	pool.next += size;
	return block;
}

UINT8 *fs_bt_goep_buffer(UINT32, UINT32 index) {
	if (index != 0)
		return goep_connections[0].buffer + index * OBEX_MAX_PACKET;
	UINT8 *buffers = static_cast<UINT8 *>(Os::Alloc(GOEP_CONNECTIONS * OBEX_MAX_PACKET + OBEX_HANDLES * sizeof(UINT8 *)));
	if (!buffers)
		return nullptr;
	UINT8 **handle_buffers = ObexHandleBuffers(buffers);
	for (int i = 0; i < OBEX_HANDLES; i++)
		handle_buffers[i] = nullptr;
	return buffers;
}

void fs_bt_obex_handle_buffer(ObexHandle *handle, const ObexRegisterServerReq *req) {
	UINT8 *&buffer = ObexHandleBuffers(goep_connections[0].buffer)[handle - obex_handles];
	if (!buffer)
		buffer = static_cast<UINT8 *>(Os::Alloc(OBEX_MAX_PACKET));
	if (!buffer) {
		handle->buffer = req->header_buffer;
		handle->buffer_room = req->header_buffer_size - OBEX_HANDLE_RESERVE;
		return;
	}
	handle->buffer = buffer;
	handle->buffer_room = OBEX_MAX_PACKET - OBEX_HANDLE_RESERVE;
}

}
