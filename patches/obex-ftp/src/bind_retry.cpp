#include <Auxiliary/String.hpp>
#include <Kernel/MessageRouter.hpp>
#include <Kernel/MsgTypes.hpp>
#include <Kernel/Os/Mutex.hpp>
#include <Obex/ObexAddress.hpp>
#include <Obex/ObexServerDispatcher.hpp>
#include <LcObexApp.h>

class BtRequest;

namespace {

enum BindRetryState : UINT8 {
	BindRetryIdle,
	BindRetryWaiting,
	BindRetryClosing,
	BindRetryOpening,
	BindRetryReleased,
};

const INT BT_RC_PENDING = 3;
const CHAR FTP_URL[] = "*://{target=H'F9EC7BC4-953C-11D2-984E-525400DC9E09'}";

void Post(LcObexApp &app, ContextExecuteMsg::CallbackFn fn) {
	ContextExecuteMsg msg(&app, fn, &app.m_server);
	MessageRouter::Post(msg);
}

void CloseServer(void *server_ptr) {
	LcObexDataServer &server = *static_cast<LcObexDataServer *>(server_ptr);
	if (server.m_put.bind_retry.state != BindRetryWaiting)
		return;
	server.m_put.bind_retry.state = BindRetryClosing;
	if (server.Close().IsError())
		server.m_put.bind_retry = FsBindRetry();
}

void ReopenServer(void *server_ptr) {
	LcObexDataServer &server = *static_cast<LcObexDataServer *>(server_ptr);
	UINT8 state = server.m_put.bind_retry.state;
	if (state != BindRetryOpening && state != BindRetryReleased)
		return;
	if (server.Open(String(FTP_URL), ObexServerDispatcher::SdbAutoRegister).IsError())
		server.m_put.bind_retry = FsBindRetry();
}

void OnRequestReleased(void *server_ptr) {
	LcObexDataServer &server = *static_cast<LcObexDataServer *>(server_ptr);
	FsBindRetry &retry = server.m_put.bind_retry;
	switch (retry.state) {
		case BindRetryWaiting:
			retry.retried = FALSE;
			CloseServer(server_ptr);
			break;
		case BindRetryOpening:
			retry.state = BindRetryReleased;
			break;
		default:
			break;
	}
}

}

extern "C" {

void fs_on_bind(LcObexDataServer *server, const ObexAddrPtr &addr, ObexResult result) {
	if (!addr)
		return;
	FsBindRetry &retry = server->m_put.bind_retry;
	ObexTransportId transport = addr->GetTransportId();
	if (result.GetErrorCode() != ObexResult::ResourceNotAvailable) {
		if (retry.state != BindRetryIdle && retry.transport == transport)
			retry = FsBindRetry();
		return;
	}
	bool retry_now = retry.state != BindRetryOpening && !retry.retried;
	retry.transport = transport;
	retry.state = BindRetryWaiting;
	if (!retry_now)
		return;
	retry.retried = TRUE;
	Post(*LcObexApp::GetInstance(), CloseServer);
}

void fs_on_close(LcObexDataServer *server, ObexResult result) {
	if (server->m_put.bind_retry.state != BindRetryClosing)
		return;
	server->m_put.bind_retry.state = BindRetryOpening;
	Post(*LcObexApp::GetInstance(), ReopenServer);
}

void fs_release_request_mutex(Mutex *mutex, BtRequest *request, INT result) {
	mutex->Release();
	if (!request || result == BT_RC_PENDING)
		return;
	LcObexApp &app = *LcObexApp::GetInstance();
	UINT8 state = app.m_server.m_put.bind_retry.state;
	if (state == BindRetryWaiting || state == BindRetryOpening)
		Post(app, OnRequestReleased);
}

}
