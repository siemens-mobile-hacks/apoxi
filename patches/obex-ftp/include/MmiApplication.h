#pragma once
#include <Kernel/Application.hpp>
#include <Kernel/Timer.hpp>

class MmiApplication : public Application {
	public:
		Timer m_timer;
};

static_assert(sizeof(MmiApplication) == sizeof(Application) + sizeof(Timer), "MmiApplication size");
