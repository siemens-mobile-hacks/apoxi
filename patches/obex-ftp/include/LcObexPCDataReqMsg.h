#pragma once
#include <Kernel/Message.hpp>
#include <LcObexGetInfo.h>

class LcObexApp;

class LcObexPCDataReqMsg : public ContextMsg {
	public:
		LcObexPCDataReqMsg(LcObexApp *app, const LcObexGetInfo &info);
		virtual ~LcObexPCDataReqMsg();
		virtual const MsgMetaData &GetMetaData() const;
		virtual Message *Clone() const;

	private:
		LcObexGetInfo m_info;
};

static_assert(sizeof(LcObexPCDataReqMsg) == 0x18, "LcObexPCDataReqMsg size");
