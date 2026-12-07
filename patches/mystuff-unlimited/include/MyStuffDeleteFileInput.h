#pragma once
#include <Kernel/Types.hpp>

class MyStuffDeleteFileInput {
	public:
		MyStuffDeleteFileInput(void *observer, UINT8 client, UINT16 id, UINT8 flag) :
			m_observer(observer), m_client(client), m_id(id), m_flag(flag) {
		}

		virtual ~MyStuffDeleteFileInput();

	private:
		void *m_observer;
		UINT8 m_client;
		UINT16 m_id;
		UINT8 m_flag;
};

static_assert(sizeof(MyStuffDeleteFileInput) == 0x10, "MyStuffDeleteFileInput size");
