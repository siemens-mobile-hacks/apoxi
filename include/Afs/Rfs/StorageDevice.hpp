/*  ------------------------------------------------------------------------
    Copyright (C) COMNEON electronic technology GmbH & Co. OHG.
    All rights reserved.
    ------------------------------------------------------------------------
    This document contains proprietary information belonging to COMNEON.
    Passing on and copying of this document, use and communication of its
    contents is not permitted without prior written authorisation.
    ------------------------------------------------------------------------ */

#if !defined(Apoxi_StorageDevice_hpp)
#define Apoxi_StorageDevice_hpp

#include <Auxiliary/BitVector.hpp>
#include <Afs/Rfs/RootFileSystem.hpp>
#include <Afs/Rfs/File.hpp>
#if APOXI_HAS_MEDIA_NOTIFICATION_TCC
#include <Kernel/ThreadContextConsumer.hpp>
#endif

class StorageDevice
{
    public:
        enum DeviceCapability {
            DirectorySupport = 0,
            Removable = 1,
            ReadOnly = 2,
            ExchangeableMedia = 3,
#if !APOXI_NO_STORAGE_MEDIA_STATUS
            MediaAvailableStatusNotification = 4,
            DEVICE_CAPABILITY_COUNT = 5
#else
            DEVICE_CAPABILITY_COUNT = 4
#endif
        };

        enum ScanResult {
            ScanOk,

            ScanNotSupported,

            ScanProblemDetected,
            ScanRepairableProblemDetected,
            ScanNonRepairableProblemDetected,

            ScanProblemRepaired,

            ScanRepairFailed,

            ScanInternalError
        };

    protected:
        StorageDevice(const WString &device_Id, const WString &name);

    public:
        virtual ~StorageDevice();

        const WString& GetId() const
            { return m_device_Id; }

        const WString& GetName() const
            { return m_name; }

        virtual BOOLEAN SetMediaName(const WString &name);

        virtual BOOLEAN GetMediaName(WString &name) const;

#if !APOXI_NO_STORAGE_MEDIA_STATUS
        virtual BOOLEAN GetMediaAvailableStatus(BOOLEAN &media_present) const
            { return FALSE; }
#endif

        virtual UINT32 GetFreeVolumeSize() const = 0;

        virtual UINT32 GetTotalVolumeSize() const = 0;

        virtual UINT32 GetUsedVolumeSize() const = 0;

#if !APOXI_NO_STORAGE_GEOMETRY
        virtual BOOLEAN GetSectorSize(UINT32 &size) const
            { return FALSE; }

        virtual BOOLEAN GetClusterSize(UINT32 &size) const
            { return FALSE; }
#endif

        virtual BOOLEAN IsReady() const = 0;

        BOOLEAN IsCapabilitySupported(DeviceCapability device_capability)
            const;

        virtual BOOLEAN IsDirectory(const Pathname &pathname) const = 0;

        virtual BOOLEAN Exists(const Pathname &pathname) const = 0;

        virtual BOOLEAN Flush();

        virtual BOOLEAN Format(BOOLEAN quick = FALSE) = 0;

#if !APOXI_NO_STORAGE_SCANDISK
        virtual ScanResult ScanDisk(BOOLEAN do_repair = FALSE)
            { return ScanNotSupported; }
#endif

#if !APOXI_NO_RFS_LAST_ERROR
        virtual File::Error GetLastError() const 
            { return m_last_error; }
#endif

        virtual WString GetNativeFilePathname(const Pathname &pathname) const
            = 0;

        virtual WString GetNativeDirectoryPathname(const Pathname &pathname)
            const = 0;

        virtual UINT8 GetDefaultChunkSize() const = 0;

#if !APOXI_NO_STORAGE_NATIVE_PROPERTY
        virtual BOOLEAN SetNativeProperty(UINT prop_id, const void *val)
            { return FALSE; }

        virtual BOOLEAN GetNativeProperty(UINT prop_id, void *val) const
            { return FALSE; }
#endif

#if !APOXI_NO_STORAGE_OPEN_FILE_COUNTER
        virtual BOOLEAN GetOpenFilesCounter(UINT &counter) const;
#endif

    protected:
        static BOOLEAN Register(StorageDevicePtr device);

        void SetDeviceCapability(DeviceCapability device_capability,
            BOOLEAN value);

#if !APOXI_NO_STORAGE_MEDIA_STATUS
        virtual void OnNotifyMediaAvailableStatus(BOOLEAN media_present)
            { }
#endif

        void NotifyMediaAvailableStatus(BOOLEAN media_present);

        virtual FilePtr CreateFileObject(const Pathname &pathname) const = 0;

        virtual DirectoryIteratorPtr CreateDirectoryIterator(
            const Pathname &dir_pathname, const FileFilterPtr &filter) const
            = 0;

#if !APOXI_NO_STORAGE_SHUTDOWN
        virtual BOOLEAN Shutdown();
#endif

#if !APOXI_NO_STORAGE_OPEN_FILE_COUNTER
        void IncrementOpenFileCounter() {
            ++m_open_file_counter;
        }

        void DecrementOpenFileCounter() {
            --m_open_file_counter;
        }
#endif

        friend class RootFileSystem;
        friend class File;

#if !APOXI_NO_RFS_LAST_ERROR
        // The last error returned by the driver
        mutable File::Error m_last_error;
#endif

    private:
        const WString &m_device_Id;
        const WString &m_name;

#if !APOXI_NO_STORAGE_OPEN_FILE_COUNTER
        UINT m_open_file_counter;
#endif

        BitVector<DEVICE_CAPABILITY_COUNT> m_device_capabilities;
#if APOXI_HAS_MEDIA_NOTIFICATION_TCC
        class MediaNotificationTcc : public ThreadContextConsumer {
            public:
                MediaNotificationTcc(StorageDevice &owner);

            private:
                StorageDevice &m_owner;
                BOOLEAN m_media_present;
        };

        MediaNotificationTcc m_media_notification_tcc;
#endif
};

#endif  // Apoxi_StorageDevice_hpp

