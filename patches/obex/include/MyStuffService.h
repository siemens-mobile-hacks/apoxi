#pragma once
#include <AddOns/Services/Service.hpp>
#include <MyStuffDeleteFileInput.h>

class MyStuffService : public Service {
	public:
#if !defined(PANASONIC_VS7VQ21A)
		virtual INT MyStuffNotify();
#endif
		virtual INT MyStuffDeleteFile(MyStuffDeleteFileInput &input);
};

extern const Guid MyStuffServiceGuid;
