#pragma once
#include <Kernel/Types.hpp>
#include "BLKBUFF.h"
#include "DDRIVE.h"

extern "C" {
BOOLEAN pc_memory_init();
BOOLEAN pc_validate_driveno(INT driveno);
BOOLEAN check_media(INT driveno, BOOLEAN ok_to_automount);
DDRIVE *pc_drno2dr(INT driveno);
BLKBUFF *pc_read_blk(DDRIVE *pdrive, UINT32 blockno);
BOOLEAN pc_write_blk(BLKBUFF *pblk);
void pc_free_buf(BLKBUFF *pblk, BOOLEAN waserr);
BOOLEAN pc_faxx(DDRIVE *pdrive, UINT32 clno, UINT32 *pvalue);
UINT32 pc_cl2sector(DDRIVE *pdrive, UINT32 cluster);
UINT32 pc_sec2cluster(DDRIVE *pdrive, UINT32 blockno);
}
