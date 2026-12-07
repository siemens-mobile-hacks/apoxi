#pragma once
#include <Kernel/Message.hpp>
#include <LcObexPutInfo.h>

class LcObexApp;

class LcObexPCPutDataMsg : public ContextMsg {
	public:
		LcObexPCPutDataMsg(LcObexApp *app, const LcObexPutInfo &info);
		virtual ~LcObexPCPutDataMsg();
		virtual const MsgMetaData &GetMetaData() const;
		virtual Message *Clone() const;

	private:
		LcObexPutInfo m_info;
};

static_assert(sizeof(LcObexPCPutDataMsg) == 0x1c, "LcObexPCPutDataMsg size");
