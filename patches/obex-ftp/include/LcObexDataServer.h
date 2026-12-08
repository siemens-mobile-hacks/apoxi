#pragma once
#include <Obex/ObexDataServer.hpp>
#include <Auxiliary/WString.hpp>
#include <LcObexSetPathInfo.h>
#include <LcObexPutInfo.h>
#include <LcObexGetInfo.h>

class String;

const UINT16 LC_OBEX_OBJECT_NEW = 0xffff;

enum LcObexInfoMode : UINT8 {
	LcObexInfoModeFiles = 2,
	LcObexInfoModeObject = 3,
};

class LcObexDataServer : public ObexDataServer {
	public:
		BOOLEAN GetObexHeaderInfo(INT id, const ObexHeaderList &headers, WString &unicode, String &bytes, UINT32 &value);
		BOOLEAN ChangeToId(WString name, UINT8 mode, UINT16 *id);

		virtual void OnConnect(const ObexHeaderList &headers, UINT8 flags);
		virtual void OnPutHeaders(const ObexHeaderList &headers);
		virtual void OnGetHeaders(const ObexHeaderList &headers);
		virtual void OnSetPath(const ObexHeaderList &headers, UINT8 flags);
		virtual void OnDelete();
		virtual void OnDataAvailable();
		virtual void OnDataRequested();
		virtual void OnPutComplete(ObexResult result);

		UINT8 m_state;
		LcObexSetPathInfo m_setpath;
		LcObexPutInfo m_put;
		LcObexGetInfo m_get;
};

static_assert(__builtin_offsetof(LcObexDataServer, m_put) - __builtin_offsetof(LcObexDataServer, m_setpath) ==
	sizeof(LcObexSetPathInfo), "LcObexDataServer layout");
static_assert(__builtin_offsetof(LcObexDataServer, m_get) - __builtin_offsetof(LcObexDataServer, m_put) ==
	sizeof(LcObexPutInfo), "LcObexDataServer layout");
