#include <string.h>
#include <Auxiliary/String.hpp>
#include "FsTextData.h"

FsTextData::FsTextData(uint8_t *data, uint32_t length) : m_data(data), m_length(length) {
}

FsTextData::~FsTextData() {
	delete[] m_data;
}

BinData *FsTextData::CreateInstance(const String &text) {
	uint32_t length = text.GetLength();
	uint8_t *data = new uint8_t[length];
	if (!data)
		return nullptr;
	memcpy(data, text.GetCString(), length);
	BinData *instance = new FsTextData(data, length);
	if (!instance)
		delete[] data;
	return instance;
}

BOOLEAN FsTextData::Read(UINT32 idx, UINT8 &val) const {
	return Read(idx, &val, 1) == 1;
}

UINT32 FsTextData::Read(UINT32 idx, void *buf, UINT32 byte_count) const {
	if (idx >= m_length)
		return 0;
	if (byte_count > m_length - idx)
		byte_count = m_length - idx;
	memcpy(buf, m_data + idx, byte_count);
	return byte_count;
}
