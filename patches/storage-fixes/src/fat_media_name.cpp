#include <Afs/Rfs/StorageDevice.hpp>
#include <Auxiliary/WString.hpp>
#include <fat_fs.h>
#include "fat_volume_label.h"

namespace {

const char INVALID_LABEL_CHARS[] = "\"*+,./:;<=>?[\\]|";

bool RunFatRequest(UINT8 code, UINT8 *label) {
	INT request = fat_request_alloc(code);
	if (request == FAT_REQUEST_COUNT)
		return false;
	fat_requests[request].drive = static_cast<INT16>(fat_find_device(FAT_MMC_DRIVE));
	fat_requests[request].buffer = label;
	FatRequestMessage message;
	message.request = static_cast<UINT32>(request);
	fat_request_send(&message, TRUE);
	return fat_request_wait(request);
}

bool IsValidLabelChar(WCHAR c) {
	if (c <= ' ' || c > '~')
		return c == ' ';
	for (const char *invalid = INVALID_LABEL_CHARS; *invalid; invalid++) {
		if (c == static_cast<WCHAR>(*invalid))
			return false;
	}
	return true;
}

}

extern "C" {

BOOLEAN storage_fat_set_media_name(StorageDevice *, const WString &name) {
	INT length = name.GetLength();
	if (length > FAT_VOLUME_LABEL_LENGTH)
		return FALSE;
	const WCHAR *chars = name.GetCString();
	UINT8 label[FAT_VOLUME_LABEL_LENGTH];
	for (INT i = 0; i < FAT_VOLUME_LABEL_LENGTH; i++) {
		WCHAR c = i < length ? chars[i] : ' ';
		if (!IsValidLabelChar(c))
			return FALSE;
		label[i] = static_cast<UINT8>(c >= 'a' && c <= 'z' ? c - 'a' + 'A' : c);
	}
	return RunFatRequest(FAT_REQUEST_WRITE_VOLUME_LABEL, label);
}

BOOLEAN storage_fat_get_media_name(const StorageDevice *, WString &name) {
	UINT8 label[FAT_VOLUME_LABEL_LENGTH];
	if (!RunFatRequest(FAT_REQUEST_READ_VOLUME_LABEL, label))
		return FALSE;
	WCHAR chars[FAT_VOLUME_LABEL_LENGTH];
	INT length = 0;
	for (INT i = 0; i < FAT_VOLUME_LABEL_LENGTH; i++) {
		if (!IsValidLabelChar(label[i]))
			return FALSE;
		chars[i] = label[i];
		if (label[i] != ' ')
			length = i + 1;
	}
	name = WString(chars, length);
	return TRUE;
}

}
