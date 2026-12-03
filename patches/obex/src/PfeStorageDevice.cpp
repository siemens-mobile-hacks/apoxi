#include <Afs/Rfs/RootFileSystem.hpp>
#include <Afs/Rfs/Path.hpp>
#include "PfeStorageDevice.h"
#include "PfeDirectoryIterator.h"
#include "PfeFile.h"
#include "PfeNode.h"

namespace {

const wchar_t DEVICE_NAME[] = L"My Stuff";
const uint32_t VOLUME_SIZE = 1024 * 1024;

}

const wchar_t PfeStorageDevice::DEVICE_ID[] = L"pfe";

PfeDeviceNames::PfeDeviceNames() : id(PfeStorageDevice::DEVICE_ID), name(DEVICE_NAME) {
}

PfeStorageDevice::PfeStorageDevice() : StorageDevice(id, name) {
}

void PfeStorageDevice::Install() {
	if (RootFileSystem::GetStorageDevice(WString(DEVICE_ID)).IsValid())
		return;
	PfeStorageDevice *device = new PfeStorageDevice();
	if (device)
		Register(StorageDevicePtr(device));
}

bool PfeStorageDevice::FindFolder(const Path &path, uint16_t &folder) {
	if (path.GetStorageDeviceId() != WString(DEVICE_ID))
		return false;
	PfeNode node = PfeNode::Resolve(path.GetPathname());
	folder = node.folder;
	return node.kind == PfeNode::Folder;
}

UINT32 PfeStorageDevice::GetTotalVolumeSize() const {
	return VOLUME_SIZE;
}

UINT32 PfeStorageDevice::GetUsedVolumeSize() const {
	return VOLUME_SIZE;
}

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
