#include <string.h>
#include <fat_fs.h>
#include <rtfs.h>
#include "fat_volume_label.h"

namespace {

const INT16 FAT32 = 8;
const UINT32 DIRENT_SIZE = 32;
const UINT32 DIRENTS_PER_BLOCK = 512 / DIRENT_SIZE;
const int DIRENT_ATTRIBUTE = 11;
const UINT8 DIRENT_END = 0x00;
const UINT8 DIRENT_DELETED = 0xe5;
const UINT8 ATTRIBUTE_VOLUME = 0x08;
const UINT8 ATTRIBUTE_DIRECTORY = 0x10;
const UINT8 ATTRIBUTE_LONG_NAME = 0x0f;
const UINT8 ATTRIBUTE_LONG_NAME_MASK = 0x3f;
const UINT32 BOOT_BLOCK = 0;
const UINT8 EXTENDED_BOOT_SIGNATURE = 0x29;
const int FAT16_BOOT_SIGNATURE = 0x26;
const int FAT16_BOOT_LABEL = 0x2b;
const int FAT32_BOOT_SIGNATURE = 0x42;
const int FAT32_BOOT_LABEL = 0x47;
const UINT8 NO_NAME[FAT_VOLUME_LABEL_LENGTH] = {'N', 'O', ' ', 'N', 'A', 'M', 'E', ' ', ' ', ' ', ' '};
const UINT8 BLANK[FAT_VOLUME_LABEL_LENGTH] = {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '};

struct DirentPosition {
	UINT32 block;
	UINT32 index;
};

bool IsVolumeLabel(const UINT8 *dirent) {
	UINT8 attribute = dirent[DIRENT_ATTRIBUTE];
	if ((attribute & ATTRIBUTE_LONG_NAME_MASK) == ATTRIBUTE_LONG_NAME)
		return false;
	return (attribute & (ATTRIBUTE_VOLUME | ATTRIBUTE_DIRECTORY)) == ATTRIBUTE_VOLUME;
}

bool NextRootBlock(DDRIVE &drive, UINT32 &block) {
	if (drive.fasize != FAT32) {
		block = block + 1 < drive.firstclblock ? block + 1 : 0;
		return true;
	}
	UINT32 cluster = pc_sec2cluster(&drive, block);
	if (pc_sec2cluster(&drive, block + 1) == cluster) {
		block++;
		return true;
	}
	UINT32 next;
	if (!pc_faxx(&drive, cluster, &next))
		return false;
	block = next >= 2 && next <= drive.maxfindex ? pc_cl2sector(&drive, next) : 0;
	return true;
}

bool FindVolumeLabel(DDRIVE &drive, DirentPosition &label, DirentPosition &free) {
	label.block = 0;
	free.block = 0;
	for (UINT32 block = drive.rootblock; block != 0;) {
		BLKBUFF *buffer = pc_read_blk(&drive, block);
		if (!buffer)
			return false;
		bool end = false;
		for (UINT32 index = 0; index < DIRENTS_PER_BLOCK && !end && !label.block; index++) {
			const UINT8 *dirent = buffer->data + index * DIRENT_SIZE;
			end = dirent[0] == DIRENT_END;
			if (end || dirent[0] == DIRENT_DELETED) {
				if (!free.block)
					free = {block, index};
			} else if (IsVolumeLabel(dirent)) {
				label = {block, index};
			}
		}
		pc_free_buf(buffer, FALSE);
		if (end || label.block)
			return true;
		if (!NextRootBlock(drive, block))
			return false;
	}
	return true;
}

bool WriteAndFree(BLKBUFF *buffer) {
	bool written = pc_write_blk(buffer);
	pc_free_buf(buffer, !written);
	return written;
}

bool WriteDirent(DDRIVE &drive, const DirentPosition &position, const UINT8 *label, bool create) {
	BLKBUFF *buffer = pc_read_blk(&drive, position.block);
	if (!buffer)
		return false;
	UINT8 *dirent = buffer->data + position.index * DIRENT_SIZE;
	if (create) {
		for (UINT32 i = 0; i < DIRENT_SIZE; i++)
			dirent[i] = 0;
		dirent[DIRENT_ATTRIBUTE] = ATTRIBUTE_VOLUME;
	}
	if (label)
		memcpy(dirent, label, FAT_VOLUME_LABEL_LENGTH);
	else
		dirent[0] = DIRENT_DELETED;
	return WriteAndFree(buffer);
}

bool WriteBootLabel(DDRIVE &drive, const UINT8 *label) {
	BLKBUFF *buffer = pc_read_blk(&drive, BOOT_BLOCK);
	if (!buffer)
		return false;
	bool fat32 = drive.fasize == FAT32;
	if (buffer->data[fat32 ? FAT32_BOOT_SIGNATURE : FAT16_BOOT_SIGNATURE] != EXTENDED_BOOT_SIGNATURE) {
		pc_free_buf(buffer, FALSE);
		return true;
	}
	memcpy(buffer->data + (fat32 ? FAT32_BOOT_LABEL : FAT16_BOOT_LABEL), label, FAT_VOLUME_LABEL_LENGTH);
	return WriteAndFree(buffer);
}

bool ReadVolumeLabel(DDRIVE &drive, UINT8 *label) {
	DirentPosition position, free;
	if (!FindVolumeLabel(drive, position, free))
		return false;
	if (!position.block) {
		memcpy(label, BLANK, FAT_VOLUME_LABEL_LENGTH);
		return true;
	}
	BLKBUFF *buffer = pc_read_blk(&drive, position.block);
	if (!buffer)
		return false;
	memcpy(label, buffer->data + position.index * DIRENT_SIZE, FAT_VOLUME_LABEL_LENGTH);
	pc_free_buf(buffer, FALSE);
	return true;
}

bool WriteVolumeLabel(DDRIVE &drive, const UINT8 *label) {
	bool remove = memcmp(label, BLANK, FAT_VOLUME_LABEL_LENGTH) == 0;
	DirentPosition position, free;
	if (!FindVolumeLabel(drive, position, free))
		return false;
	if (position.block) {
		if (!WriteDirent(drive, position, remove ? nullptr : label, false))
			return false;
	} else if (!remove) {
		if (!free.block || !WriteDirent(drive, free, label, true))
			return false;
	}
	return WriteBootLabel(drive, remove ? NO_NAME : label);
}

}

extern "C" UINT32 storage_fat_handle_volume_label(FatRequest *request) {
	INT driveno = request->drive;
	if (!pc_memory_init() || !pc_validate_driveno(driveno) || !check_media(driveno, FALSE))
		return FALSE;
	DDRIVE *drive = pc_drno2dr(driveno);
	if (!drive)
		return FALSE;
	UINT8 *label = static_cast<UINT8 *>(request->buffer);
	if (request->code == FAT_REQUEST_READ_VOLUME_LABEL)
		return ReadVolumeLabel(*drive, label);
	return WriteVolumeLabel(*drive, label);
}
