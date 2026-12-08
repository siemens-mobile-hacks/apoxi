#include <Kernel/MessageRouter.hpp>
#include <Kernel/MsgTypes.hpp>
#include <Kernel/Os/Mutex.hpp>
#include <Kernel/Os/MutexObtainer.hpp>
#include <BtObexImpl.h>
#include <LcObexApp.h>
#include "goep_buffers.h"

class BtRequest;

namespace {

const INT BT_RC_PENDING = 3;

void RetrySdpRecords(void *) {
	uint32_t *channels = FsFindSdpRetryChannels();
	if (!channels)
		return;
	BtObexImpl *impl = BtObexImpl::GetInstance();
	MutexObtainer lock(&impl->m_mutex);
	for (int channel = 0; channel < BtObexImpl::MAX_CHANNELS; channel++) {
		uint32_t bit = 1u << channel;
		if (!(*channels & bit))
			continue;
		if (impl->m_channels[channel].state != BtObexImpl::ChannelRegistered || impl->RegisterSdpRecord(channel))
			*channels &= ~bit;
	}
}

}

extern "C" {

void fs_bt_register_sdp_record(BtObexImpl *impl, UINT16 channel) {
	bool registered = impl->RegisterSdpRecord(channel);
	uint32_t *channels = FsFindSdpRetryChannels();
	if (!channels || channel >= BtObexImpl::MAX_CHANNELS)
		return;
	uint32_t bit = 1u << channel;
	if (registered)
		*channels &= ~bit;
	else
		*channels |= bit;
}

void fs_release_request_mutex(Mutex *mutex, BtRequest *request, INT result) {
	mutex->Release();
	if (!request || result == BT_RC_PENDING || !FsFindSdpRetryChannels())
		return;
	ContextExecuteMsg msg(LcObexApp::GetInstance(), RetrySdpRecords, nullptr);
	MessageRouter::Post(msg);
}

}
