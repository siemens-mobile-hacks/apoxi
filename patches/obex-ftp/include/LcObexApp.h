#pragma once
#include <Obex/ObexResult.hpp>
#include <LcObexDataServer.h>
#include <LcObexService.h>
#include <MmiApplication.h>

class BinData;

class LcObexApp : public MmiApplication, public LcObexService {
	public:
		static LcObexApp *GetInstance();

		void PcResponseToRemoteDevice(const UINT32 &code);
		INT PcGetMyStuffObject();
		BOOLEAN PcXMLFolderEncProcess(UINT16 *folders);

		void PcPutDataMsgReceived(const LcObexPutInfo &info);
		void PcPutDelMsgReceived(const LcObexPutInfo &info);
		void PcPutDataCompMsgReceived();
		void PcPutCompMsgReceived(const ObexResult &result);

		UINT8 m_state;

	private:
		UINT8 m_pad_after_state[LCOBEXAPP_SERVER_OFFSET - sizeof(MmiApplication) - sizeof(LcObexService) - 1];

	public:
		LcObexDataServer m_server;

	private:
		UINT8 m_pad_after_server[LCOBEXAPP_SETPATH_OFFSET - LCOBEXAPP_SERVER_OFFSET - sizeof(LcObexDataServer)];

	public:
		LcObexSetPathInfo m_setpath;
		LcObexPutInfo m_put;
		LcObexGetInfo m_get;

	private:
		UINT8 m_pad_after_get[LCOBEXAPP_GET_OBJECT_OFFSET - LCOBEXAPP_SETPATH_OFFSET - sizeof(LcObexSetPathInfo) -
			sizeof(LcObexPutInfo) - sizeof(LcObexGetInfo)];

	public:
		BinData *m_get_object;
};

static_assert(__builtin_offsetof(LcObexApp, m_server) == LCOBEXAPP_SERVER_OFFSET, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_setpath) == LCOBEXAPP_SETPATH_OFFSET, "LcObexApp layout");
static_assert(__builtin_offsetof(LcObexApp, m_get_object) == LCOBEXAPP_GET_OBJECT_OFFSET, "LcObexApp layout");
