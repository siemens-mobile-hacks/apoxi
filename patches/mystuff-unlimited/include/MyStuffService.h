#pragma once
#include <AddOns/Services/Service.hpp>
#include <MyStuffDeleteFileInput.h>

class MyStuffService : public Service {
	public:
#if MS_HAS_MYSTUFF_NOTIFY
		virtual INT MyStuffNotify();
#endif
		virtual INT MyStuffDeleteFile(MyStuffDeleteFileInput &input);
};

extern const Guid MyStuffServiceGuid;
