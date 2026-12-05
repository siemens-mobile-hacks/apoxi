#include <Afs/Rfs/RootFileSystem.hpp>
#include <Afs/Rfs/StorageDevice.hpp>
#include <Afs/Rfs/StorageDeviceIterator.hpp>
#include <Afs/Rfs/StorageDeviceFilter.hpp>
#include <Auxiliary/String.hpp>
#include "capability.h"
#include "FsTextData.h"
#include "storage_space.h"

namespace {

#if defined(PANASONIC_VS7VQ21A)
const wchar_t MODEL[] = L"VS7";
#else
const wchar_t MODEL[] = L"705P";
#endif

void AddMemory(WString &xml, const WString &device_id) {
	FsStorageSpace space;
	if (!FsGetStorageSpace(device_id, space))
		return;
	xml << L"<Memory>\r\n<MemType>" << device_id << L"</MemType>\r\n";
	xml << L"<Free>" << static_cast<INT32>(space.free) << L"</Free>\r\n";
	xml << L"<Used>" << static_cast<INT32>(space.used) << L"</Used>\r\n</Memory>\r\n";
}

}

BinData *FsCreateCapability() {
	WString xml(L"<?xml version=\"1.0\"?>\r\n<!DOCTYPE Capability SYSTEM \"obex-capability.dtd\">\r\n");
	xml << L"<Capability Version=\"1.0\">\r\n<General>\r\n<Manufacturer>Panasonic</Manufacturer>\r\n";
	xml << L"<Model>" << MODEL << L"</Model>\r\n";
	StorageDeviceIteratorPtr it = RootFileSystem::GetStorageDeviceIterator(StorageDeviceFilterPtr());
	for (; it.IsValid() && it->IsValid(); it->Increment()) {
		const WString &device_id = it->GetStorageDeviceId();
		if (RootFileSystem::IsDirectory(Path(Pathname(), device_id)))
			AddMemory(xml, device_id);
	}
	xml << L"</General>\r\n</Capability>\r\n";
	return FsTextData::CreateInstance(xml.ToUtf8String());
}
