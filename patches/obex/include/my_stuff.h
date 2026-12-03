#pragma once
#include <Kernel/Types.hpp>

const INT MS_CLIENT_LCOBEX = 0x14;

enum MsResult {
	MsOk = 0,
	MsTruncated = 9,
};

INT MsGetSubfolders(INT client, UINT16 *ids, UINT32 bytes, UINT32 &count, INT category_type);
INT MsGetFiles(INT client, UINT16 *ids, UINT32 bytes, UINT32 &count, INT folder);
