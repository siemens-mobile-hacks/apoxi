#pragma once
#include <Obex/ObexDataServer.hpp>
#include <Auxiliary/WString.hpp>
#include <LcObexSetPathInfo.h>
#include <LcObexPutInfo.h>
#include <LcObexGetInfo.h>
#include <FsBindRetry.h>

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
#if defined(PANASONIC_VS7VQ21A)
		FsBindRetry m_bind_retry;
#endif
		LcObexSetPathInfo m_setpath;
		LcObexPutInfo m_put;
		LcObexGetInfo m_get;
};

#if defined(PANASONIC_VS7VQ21A)
static_assert(__builtin_offsetof(LcObexDataServer, m_state) == 0x9e, "LcObexDataServer layout");
static_assert(__builtin_offsetof(LcObexDataServer, m_bind_retry) == 0x9f, "LcObexDataServer layout");
static_assert(__builtin_offsetof(LcObexDataServer, m_put) == 0xa4, "LcObexDataServer layout");
static_assert(__builtin_offsetof(LcObexDataServer, m_get) == 0xb4, "LcObexDataServer layout");
static_assert(sizeof(LcObexDataServer) == 0xc0, "LcObexDataServer size");
#else
static_assert(__builtin_offsetof(LcObexDataServer, m_state) == 0xb7, "LcObexDataServer layout");
static_assert(__builtin_offsetof(LcObexDataServer, m_put) == 0xbc, "LcObexDataServer layout");
static_assert(__builtin_offsetof(LcObexDataServer, m_get) == 0xcc, "LcObexDataServer layout");
static_assert(sizeof(LcObexDataServer) == 0xd8, "LcObexDataServer size");
#endif
