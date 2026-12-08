#pragma once
#include <AddOns/Services/Service.hpp>

class LcObexService : public Service {
};

static_assert(sizeof(LcObexService) == sizeof(Service), "LcObexService declares no members");
