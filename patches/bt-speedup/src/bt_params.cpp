#include <stddef.h>
#include <Kernel/Os/OsClass.hpp>
#include <BtLpParamDefaults.h>
#include <BtParam.h>
#include <BtPlatformPool.h>

namespace {

const UINT16 BT_PARAM_HCI_MAX_RX_PACKET = 0x100;
const UINT16 BT_PARAM_HCI_MAX_TX_PACKET = 0x101;
const UINT16 BT_PARAM_LP_FIRST = 0xa101;
const UINT16 BT_PARAM_L2CAP_MTU = 0x403;
const UINT16 BT_PARAM_L2CAP_RESEND_DELAY = 0x406;
const UINT16 BT_PARAM_RFCOMM_MAX_FRAME = 0x502;
const INT32 RESEND_DELAY_MS = 1;
const INT32 L2CAP_MTU = 1013;
const INT32 HCI_ACL_HEADER = 4;
const INT32 L2CAP_HEADER = 4;
const INT32 HCI_MAX_PACKET = L2CAP_MTU + L2CAP_HEADER + HCI_ACL_HEADER;
const INT32 RFCOMM_MAX_FRAME = 1000;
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

}

extern "C" {

void bt_set_params(BtParam *params) {
	BtParam *lp_params = FindParam(params, BT_PARAM_LP_FIRST);
	if (lp_params) {
		for (size_t i = 0; i < LP_PARAM_COUNT - 1; i++)
			lp_params[i].value = bt_lp_param_defaults.values[i];
		lp_params[LP_PARAM_COUNT - 1].value = bt_lp_param_defaults.values[LP_PARAM_COUNT - 1] >> 1;
	}
	SetParam(params, BT_PARAM_L2CAP_RESEND_DELAY, RESEND_DELAY_MS);
	SetParam(params, BT_PARAM_HCI_MAX_RX_PACKET, HCI_MAX_PACKET);
	SetParam(params, BT_PARAM_HCI_MAX_TX_PACKET, HCI_MAX_PACKET);
	SetParam(params, BT_PARAM_L2CAP_MTU, L2CAP_MTU);
	SetParam(params, BT_PARAM_RFCOMM_MAX_FRAME, RFCOMM_MAX_FRAME);
}

void *bt_platform_static_alloc(UINT32 size) {
	size = (size + 3) & ~3u;
	BtPlatformPool &pool = bt_platform_pool;
	if (static_cast<UINT32>(pool.end - pool.next) < size)
		return Os::Alloc(size);
	void *block = pool.next;
	pool.next += size;
	return block;
}

}
