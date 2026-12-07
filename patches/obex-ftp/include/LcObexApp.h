#pragma once
#include <Obex/ObexResult.hpp>
#include <LcObexDataServer.h>
#include <MmiApplication.h>

class BinData;

class LcObexApp : public MmiApplication {
	public:
		static LcObexApp *GetInstance();

		void PcResponseToRemoteDevice(const UINT32 &code);
		INT PcGetMyStuffObject();
		BOOLEAN PcXMLFolderEncProcess(UINT16 *folders);

		void PcPutDataMsgReceived(const LcObexPutInfo &info);
		void PcPutDelMsgReceived(const LcObexPutInfo &info);
		void PcPutDataCompMsgReceived();
		void PcPutCompMsgReceived(const ObexResult &result);

#if defined(PANASONIC_VS7VQ21A)
		UINT8 m_pad_4c[0x64 - 0x4c];
		UINT8 m_state;
		UINT8 m_pad_65[0x1d4c - 0x65];
		LcObexDataServer m_server;
		UINT8 m_pad_1e0c[0x25a0 - 0x1e0c];
		LcObexSetPathInfo m_setpath;
		LcObexPutInfo m_put;
		LcObexGetInfo m_get;
		BinData *m_get_object;
#else
		UINT8 m_pad_48[0x60 - 0x48];
		UINT8 m_state;
		UINT8 m_pad_61[0x1c34 - 0x61];
		LcObexDataServer m_server;
		UINT8 m_pad_1d0c[0x2364 - 0x1d0c];
		LcObexSetPathInfo m_setpath;
		LcObexPutInfo m_put;
		LcObexGetInfo m_get;
		UINT8 m_pad_2384[4];
		BinData *m_get_object;
#endif
};

#if defined(PANASONIC_VS7VQ21A)
static_assert(__builtin_offsetof(LcObexApp, m_state) == 0x64, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_server) == 0x1d4c, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_setpath) == 0x25a0, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_put) == 0x25a4, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_get) == 0x25b4, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_get_object) == 0x25c0, "LcObexApp layout");
#else
static_assert(__builtin_offsetof(LcObexApp, m_state) == 0x60, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_server) == 0x1c34, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_setpath) == 0x2364, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_put) == 0x2368, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_get) == 0x2378, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_get_object) == 0x2388, "LcObexApp layout");
#endif
