#pragma once
#include <ChannelServerInfoVisitor.h>

class ConnDiscServerInfoVisitor : public ChannelServerInfoVisitor {
	public:
		ConnDiscServerInfoVisitor(const ObexChannel &channel, BOOLEAN connected, BOOLEAN has_target);
		virtual BOOLEAN VisitObexServer(const ObexServer &server);

		BOOLEAN m_connected;
		BOOLEAN m_has_target;
		BOOLEAN m_default_server;
};

static_assert(__builtin_offsetof(ConnDiscServerInfoVisitor, m_connected) == 8, "ConnDiscServerInfoVisitor layout");
static_assert(__builtin_offsetof(ConnDiscServerInfoVisitor, m_default_server) == 0xa, "ConnDiscServerInfoVisitor layout");
