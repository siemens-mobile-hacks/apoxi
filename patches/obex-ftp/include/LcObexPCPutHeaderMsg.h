#pragma once
#include <Kernel/Message.hpp>
#include <LcObexPutInfo.h>

class LcObexApp;

class LcObexPCPutHeaderMsg : public ContextMsg {
	public:
		LcObexPCPutHeaderMsg(LcObexApp *app, const LcObexPutInfo &info);
		virtual ~LcObexPCPutHeaderMsg();
		virtual const MsgMetaData &GetMetaData() const;
		virtual Message *Clone() const;

	private:
		UINT8 m_code;
};

static_assert(sizeof(LcObexPCPutHeaderMsg) == 0x10, "LcObexPCPutHeaderMsg size");
