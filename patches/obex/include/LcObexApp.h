#pragma once
#include <Obex/ObexResult.hpp>
#include <LcObexDataServer.h>

class BinData;

class LcObexApp {
	public:
		static LcObexApp *GetInstance();

		void PcResponseToRemoteDevice(const UINT32 &code);
		INT PcGetMyStuffObject();
		BOOLEAN PcXMLFolderEncProcess(UINT16 *folders);

		void PcPutDataMsgReceived(const LcObexPutInfo &info);
		void PcPutDelMsgReceived(const LcObexPutInfo &info);
		void PcPutDataCompMsgReceived();
		void PcPutCompMsgReceived(const ObexResult &result);

		UINT8 m_pad_0[0x60];
		UINT8 m_state;
		UINT8 m_pad_61[0x1c34 - 0x61];
		LcObexDataServer m_server;
		UINT8 m_pad_1d0c[0x2364 - 0x1d0c];
		LcObexSetPathInfo m_setpath;
		LcObexPutInfo m_put;
		LcObexGetInfo m_get;
		UINT8 m_pad_2384[4];
		BinData *m_get_object;
};

static_assert(__builtin_offsetof(LcObexApp, m_state) == 0x60, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_server) == 0x1c34, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_setpath) == 0x2364, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_put) == 0x2368, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_get) == 0x2378, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_get_object) == 0x2388, "LcObexApp layout");
