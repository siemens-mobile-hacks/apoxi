#pragma once
#include <Kernel/Message.hpp>
#include <LcObexPutInfo.h>

class LcObexApp;

class LcObexPCPutDelMsg : public ContextMsg {
	public:
		LcObexPCPutDelMsg(LcObexApp *app, const LcObexPutInfo &info);
		virtual ~LcObexPCPutDelMsg();
		virtual const MsgMetaData &GetMetaData() const;
		virtual Message *Clone() const;

	private:
		LcObexPutInfo m_info;
};

static_assert(sizeof(LcObexPCPutDelMsg) == 0x1c, "LcObexPCPutDelMsg size");
