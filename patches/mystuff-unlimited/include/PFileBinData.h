#pragma once
#include <Auxiliary/BinData.hpp>

class PFileBinData : public BinData {
	public:
		static BinData *CreateInstance(INT client, UINT16 id);
};
