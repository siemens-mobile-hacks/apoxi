#pragma once
#include <Kernel/Os/Mutex.hpp>

class BtObexImpl {
	public:
		enum ChannelState {
			ChannelFree = 0,
			ChannelAllocated = 1,
			ChannelRegistered = 2
		};

		struct Channel {
			UINT8 pad_0[0x11];
			UINT8 state;
			UINT8 pad_12[0x14 - 0x12];
		};

		static const INT MAX_CHANNELS = 5;

		static BtObexImpl *GetInstance();
		BOOLEAN RegisterSdpRecord(UINT16 channel);

	private:
		UINT8 m_pad_0[0x8] __attribute__((aligned(4)));

	public:
		Channel m_channels[MAX_CHANNELS];

	private:
#if defined(PANASONIC_VS7VQ21A)
		UINT8 m_pad_6c[0x2c00 - 0x6c];
#else
		UINT8 m_pad_6c[0x5cdc - 0x6c];
#endif

	public:
		Mutex m_mutex;
};

static_assert(sizeof(BtObexImpl::Channel) == 0x14, "BtObexImpl::Channel size");
static_assert(__builtin_offsetof(BtObexImpl, m_channels) == 0x8, "BtObexImpl layout");
#if defined(PANASONIC_VS7VQ21A)
static_assert(__builtin_offsetof(BtObexImpl, m_mutex) == 0x2c00, "BtObexImpl layout");
#else
static_assert(__builtin_offsetof(BtObexImpl, m_mutex) == 0x5cdc, "BtObexImpl layout");
#endif
