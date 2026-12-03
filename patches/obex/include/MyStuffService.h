#pragma once
#include <AddOns/Services/Service.hpp>
#include <MyStuffDeleteFileInput.h>

class MyStuffService : public Service {
	public:
		virtual INT MyStuffNotify();
		virtual INT MyStuffDeleteFile(MyStuffDeleteFileInput &input);
};

extern const Guid MyStuffServiceGuid;
