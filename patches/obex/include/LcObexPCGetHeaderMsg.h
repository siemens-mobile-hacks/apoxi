#pragma once
#include <Kernel/Message.hpp>
#include <LcObexGetInfo.h>

class LcObexApp;

class LcObexPCGetHeaderMsg : public ContextMsg {
	public:
		LcObexPCGetHeaderMsg(LcObexApp *app, const LcObexGetInfo &info);
		virtual ~LcObexPCGetHeaderMsg();
		virtual const MsgMetaData &GetMetaData() const;
		virtual Message *Clone() const;

	private:
		UINT8 m_code;
};

static_assert(sizeof(LcObexPCGetHeaderMsg) == 0x10, "LcObexPCGetHeaderMsg size");
