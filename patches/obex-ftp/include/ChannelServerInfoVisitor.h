#pragma once
#include <Obex/ObexServerVisitor.hpp>

class ObexChannel;

class ChannelServerInfoVisitor : public ObexServerVisitor {
	public:
		ChannelServerInfoVisitor(const ObexChannel &channel);
		virtual BOOLEAN VisitObexServer(const ObexServer &server);

	protected:
		const ObexChannel &m_channel;
};
