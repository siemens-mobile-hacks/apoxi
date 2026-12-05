#pragma once
#include <Kernel/Application.hpp>

class MmiApplication : public Application {
	public:
#if defined(PANASONIC_VS7VQ21A)
		UINT8 m_pad_30[0x4c - 0x30];
#else
		UINT8 m_pad_30[0x48 - 0x30];
#endif
};

#if defined(PANASONIC_VS7VQ21A)
static_assert(sizeof(MmiApplication) == 0x4c, "MmiApplication size");
#else
static_assert(sizeof(MmiApplication) == 0x48, "MmiApplication size");
#endif
