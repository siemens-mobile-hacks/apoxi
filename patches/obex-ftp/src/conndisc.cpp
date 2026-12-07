#include <Obex/ObexServer.hpp>
#include <ConnDiscServerInfoVisitor.h>

extern "C" BOOLEAN obex_conndisc_bound(const ConnDiscServerInfoVisitor &visitor, const ObexServer &server) {
	return server.IsBoundToTarget() && !(visitor.m_connected && server.IsConnected());
}
