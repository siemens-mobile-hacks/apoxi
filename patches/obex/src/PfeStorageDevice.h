#pragma once
#include <stdint.h>
#include <Afs/Rfs/StorageDevice.hpp>

class Path;

struct PfeDeviceNames {
	WString id;
	WString name;

	PfeDeviceNames();
};

class PfeStorageDevice : private PfeDeviceNames, public StorageDevice {
	public:
		static const wchar_t DEVICE_ID[];

		static void Install();
		static bool FindFolder(const Path &path, uint16_t &folder);

		virtual UINT32 GetFreeVolumeSize() const { return 0; }
		virtual UINT32 GetTotalVolumeSize() const;
		virtual UINT32 GetUsedVolumeSize() const;
		virtual BOOLEAN IsReady() const { return TRUE; }
		virtual BOOLEAN IsDirectory(const Pathname &pathname) const;
		virtual BOOLEAN Exists(const Pathname &pathname) const;
		virtual BOOLEAN Format(BOOLEAN) { return FALSE; }
		virtual WString GetNativeFilePathname(const Pathname &pathname) const { return pathname.ToWString(); }
		virtual WString GetNativeDirectoryPathname(const Pathname &pathname) const { return pathname.ToWString(); }
		virtual UINT8 GetDefaultChunkSize() const { return 0; }

	protected:
		virtual FilePtr CreateFileObject(const Pathname &pathname) const;
		virtual DirectoryIteratorPtr CreateDirectoryIterator(const Pathname &dir_pathname,
			const FileFilterPtr &filter) const;

	private:
		PfeStorageDevice();
};
