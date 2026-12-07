#pragma once
#include <FatRequest.h>
#include <FatRequestMessage.h>

const INT FAT_REQUEST_COUNT = 20;
const UINT32 FAT_MMC_DRIVE = 1;

extern "C" {
extern FatRequest fat_requests[FAT_REQUEST_COUNT];
INT fat_request_alloc(UINT32 code);
UINT32 fat_find_device(UINT32 drive);
void fat_request_send(FatRequestMessage *message, BOOLEAN wait);
UINT32 fat_request_wait(INT request);
UINT32 fat_get_total_space(UINT32 drive);
}
