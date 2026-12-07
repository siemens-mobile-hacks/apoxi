#pragma once
#include <Kernel/Message.hpp>
#include <LcObexSetPathInfo.h>

class LcObexApp;

class LcObexPCSetPathMsg : public ContextMsg {
	public:
		LcObexPCSetPathMsg(LcObexApp *app, const LcObexSetPathInfo &info);
		virtual ~LcObexPCSetPathMsg();
		virtual const MsgMetaData &GetMetaData() const;
		virtual Message *Clone() const;

	private:
		LcObexSetPathInfo m_info;
};

static_assert(sizeof(LcObexPCSetPathMsg) == 0x10, "LcObexPCSetPathMsg size");
