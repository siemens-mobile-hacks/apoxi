#pragma once
#include <Kernel/Types.hpp>

struct LcObexXmlBuffer {
	char *data;
	UINT32 capacity;
	UINT32 length;
};

extern "C" LcObexXmlBuffer lcobex_xml_buffer;
