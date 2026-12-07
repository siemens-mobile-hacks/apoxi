#include <my_stuff.h>
#include "PfeStorageDevice.h"
#include "PfeDirectoryIterator.h"
#include "PfeFile.h"
#include "PfeNode.h"

namespace {

const wchar_t DEVICE_NAME[] = L"My Stuff";
const UINT32 VOLUME_SIZE_ERROR = 0xffffffff;

}

const wchar_t PfeStorageDevice::DEVICE_ID[] = L"pfe";

PfeDeviceNames::PfeDeviceNames() : id(PfeStorageDevice::DEVICE_ID), name(DEVICE_NAME) {
}

PfeStorageDevice::PfeStorageDevice() : StorageDevice(id, name) {
}

void PfeStorageDevice::Install() {
	PfeStorageDevice *device = new PfeStorageDevice();
	if (device)
		Register(StorageDevicePtr(device));
}

#if defined(PANASONIC_VS7VQ21A)
UINT32 PfeStorageDevice::GetFreeVolumeSize() const {
	return VOLUME_SIZE_ERROR;
}

UINT32 PfeStorageDevice::GetTotalVolumeSize() const {
	return VOLUME_SIZE_ERROR;
}

UINT32 PfeStorageDevice::GetUsedVolumeSize() const {
	return VOLUME_SIZE_ERROR;
}
#else
UINT32 PfeStorageDevice::GetFreeVolumeSize() const {
	UINT32 free_bytes = 0;
	return MsGetFreeSpace(MS_CLIENT_LCOBEX, free_bytes) == MsOk ? free_bytes : VOLUME_SIZE_ERROR;
}

UINT32 PfeStorageDevice::GetTotalVolumeSize() const {
	return ms_capacity;
}

UINT32 PfeStorageDevice::GetUsedVolumeSize() const {
	UINT32 free_bytes = GetFreeVolumeSize();
	if (free_bytes == VOLUME_SIZE_ERROR)
		return VOLUME_SIZE_ERROR;
	return free_bytes < ms_capacity ? ms_capacity - free_bytes : 0;
}
#endif

BOOLEAN PfeStorageDevice::IsDirectory(const Pathname &pathname) const {
	PfeNode::Kind kind = PfeNode::Resolve(pathname).kind;
	return kind == PfeNode::Root || kind == PfeNode::Folder;
}

BOOLEAN PfeStorageDevice::Exists(const Pathname &pathname) const {
	return PfeNode::Resolve(pathname).kind != PfeNode::NotFound;
}

FilePtr PfeStorageDevice::CreateFileObject(const Pathname &pathname) const {
	return FilePtr(new PfeFile(pathname, PfeNode::Resolve(pathname)));
}

DirectoryIteratorPtr PfeStorageDevice::CreateDirectoryIterator(const Pathname &dir_pathname,
		const FileFilterPtr &filter) const {
	return DirectoryIteratorPtr(new PfeDirectoryIterator(dir_pathname, filter, PfeNode::Resolve(dir_pathname)));
}

extern "C" void pfe_register_storage_device() {
	PfeStorageDevice::Install();
}
