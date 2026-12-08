#if !defined(Apoxi_ApoxiFeatures_hpp)
#define Apoxi_ApoxiFeatures_hpp

// Component: bit-field word @+8 (m_delete_on_cleanup, m_parent_area);
// DrawableObject::m_parent_area and Set/GetParentArea removed.
// Headers: Gui/Component.hpp, Gui/DrawableObject.hpp.
// Found: VENUS_V1_2.10.27 (705p Component ctor a0f80ed8, DrawableObject ctor a0f50490).
// Confirmed: SON80_V1_2.10.15, SON80_V1_2.10.15.26, GEMSTONE15_V2.15.1.
// Not in: LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_COMPONENT_FLAGS) || (APOXI_HAS_COMPONENT_FLAGS != 0 && APOXI_HAS_COMPONENT_FLAGS != 1)
#error "APOXI_HAS_COMPONENT_FLAGS must be defined as 0 or 1"
#endif

// CloseWindowAction: INT m_exit_code @+0x2c, passed to Window::Close().
// Headers: Gui/CloseWindowAction.hpp.
// Found: VENUS_V1_2.10.27 (705p Execute a119606e).
// Confirmed: SON80_V1_2.10.15, SON80_V1_2.10.15.26, GEMSTONE15_V2.15.1.
// Not in: LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_CLOSE_WINDOW_EXIT_CODE) || (APOXI_HAS_CLOSE_WINDOW_EXIT_CODE != 0 && APOXI_HAS_CLOSE_WINDOW_EXIT_CODE != 1)
#error "APOXI_HAS_CLOSE_WINDOW_EXIT_CODE must be defined as 0 or 1"
#endif

// MessageMapContainer<T>: ExecutionContext* m_context between m_dispatcher and m_msg_map;
// Init(dispatcher, msg_map, context); Register/Unregister use the stored context.
// Headers: Kernel/MessageMap.hpp.
// Found: VENUS_V1_2.10.27 (705p Init a0f0cae4, Register a0f0caec).
// Confirmed: SON80_V1_2.10.15, SON80_V1_2.10.15.26, GEMSTONE15_V2.15.1.
// Not in: LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_MESSAGE_MAP_CONTEXT) || (APOXI_HAS_MESSAGE_MAP_CONTEXT != 0 && APOXI_HAS_MESSAGE_MAP_CONTEXT != 1)
#error "APOXI_HAS_MESSAGE_MAP_CONTEXT must be defined as 0 or 1"
#endif

// StorageDevice: nested MediaNotificationTcc @+0x18 (ThreadContextConsumer, owner, media flag).
// Headers: Afs/Rfs/StorageDevice.hpp, Kernel/ThreadContextConsumer.hpp.
// Found: VENUS_V1_2.10.27 (705p StorageDevice ctor a0e5a9b0, Tcc ctor a0e5a994).
// Confirmed: SON80_V1_2.10.15, SON80_V1_2.10.15.26, GEMSTONE15_V2.15.1.
// RTTI present (layout not checked): VENUS_V1_2.10.26, MERCURY_V1_2.10.38, GAIA_V1_02.10.42,
// 2.13.0, TIME_02.18.37.
// Not in: LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_MEDIA_NOTIFICATION_TCC) || (APOXI_HAS_MEDIA_NOTIFICATION_TCC != 0 && APOXI_HAS_MEDIA_NOTIFICATION_TCC != 1)
#error "APOXI_HAS_MEDIA_NOTIFICATION_TCC must be defined as 0 or 1"
#endif

// ObexDataServer: UINT32 m_buffer_read_pos after m_data_progress, BOOLEAN m_more_data after
// m_is_event_handled; AcceptData/ProvideData take BOOLEAN more_data (chunked transfer).
// Headers: Obex/ObexDataServer.hpp.
// Found: VENUS_V1_2.10.27 (705p AcceptData a118bff8, ProvideData a118c080).
// Confirmed: SON80_V1_2.10.15, SON80_V1_2.10.15.26, GEMSTONE15_V2.15.1.
// Not in: LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_OBEX_MORE_DATA) || (APOXI_HAS_OBEX_MORE_DATA != 0 && APOXI_HAS_OBEX_MORE_DATA != 1)
#error "APOXI_HAS_OBEX_MORE_DATA must be defined as 0 or 1"
#endif

// ObexServer: no UINT32 m_data_progress (m_active_oper_id follows m_connection_id @+0x64).
// ObexDataServer: no UINT32 m_data_progress (AcceptData stores max_data_size in m_data_size @+0x94).
// Headers: Obex/ObexServer.hpp, Obex/ObexDataServer.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 ObexServer ctor a0a0e100, ObexDataServer::AcceptData a090b48e).
// Confirmed: LEOPARD_V2_2.3.16.4 (VS3 ObexServer ctor a0930768, ObexDataServer ctor a083cd58).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0.
#if !defined(APOXI_NO_OBEX_PROGRESS) || (APOXI_NO_OBEX_PROGRESS != 0 && APOXI_NO_OBEX_PROGRESS != 1)
#error "APOXI_NO_OBEX_PROGRESS must be defined as 0 or 1"
#endif

// File: no OpenStreaming, CreateStreaming, DoReadStreaming, DoReadStreamingAsync, DoWriteStreaming,
// DoWriteStreamingAsync.
// Headers: Afs/Rfs/File.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 RamFileImp vtable a0d143e4: Open, IsOpen, Close, Create, CreateDir).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamFileImp vtable of 26 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RamFileImp vtable of 38 or more slots).
#if !defined(APOXI_NO_FILE_STREAMING) || (APOXI_NO_FILE_STREAMING != 0 && APOXI_NO_FILE_STREAMING != 1)
#error "APOXI_NO_FILE_STREAMING must be defined as 0 or 1"
#endif

// File: no Move (Copy follows Delete).
// Headers: Afs/Rfs/File.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 File vtable a0d4dd78: Delete, File::Copy a08f2780, Rename).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamFileImp vtable of 26 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (705p File::Move a10295a0).
#if !defined(APOXI_NO_FILE_MOVE) || (APOXI_NO_FILE_MOVE != 0 && APOXI_NO_FILE_MOVE != 1)
#error "APOXI_NO_FILE_MOVE must be defined as 0 or 1"
#endif

// File: no Split (Rename follows Copy).
// Headers: Afs/Rfs/File.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 File vtable a0d4dd78: Delete, File::Copy a08f2780, Rename).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamFileImp vtable of 26 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (705p File::Split a1029a00).
#if !defined(APOXI_NO_FILE_SPLIT) || (APOXI_NO_FILE_SPLIT != 0 && APOXI_NO_FILE_SPLIT != 1)
#error "APOXI_NO_FILE_SPLIT must be defined as 0 or 1"
#endif

// File: no SetArchive, IsArchive (GetSize follows IsHidden).
// Headers: Afs/Rfs/File.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 RamFileImp vtable a0d143e4: IsHidden, GetSize, GetCreationDate,
// GetModificationDate, GetStorageDeviceId).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamFileImp vtable of 26 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RamFileImp vtable of 38 or more slots).
#if !defined(APOXI_NO_FILE_ARCHIVE) || (APOXI_NO_FILE_ARCHIVE != 0 && APOXI_NO_FILE_ARCHIVE != 1)
#error "APOXI_NO_FILE_ARCHIVE must be defined as 0 or 1"
#endif

// File: no GetAttributes (GetCreationDate follows GetSize).
// Headers: Afs/Rfs/File.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 RamFileImp vtable a0d143e4: IsHidden, GetSize, GetCreationDate,
// GetModificationDate, GetStorageDeviceId).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamFileImp vtable of 26 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RamFileImp vtable of 38 or more slots).
#if !defined(APOXI_NO_FILE_ATTRIBUTES) || (APOXI_NO_FILE_ATTRIBUTES != 0 && APOXI_NO_FILE_ATTRIBUTES != 1)
#error "APOXI_NO_FILE_ATTRIBUTES must be defined as 0 or 1"
#endif

// File: no GetAccessDate (GetStorageDeviceId follows GetModificationDate).
// Headers: Afs/Rfs/File.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 RamFileImp vtable a0d143e4: IsHidden, GetSize, GetCreationDate,
// GetModificationDate, GetStorageDeviceId).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamFileImp vtable of 26 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RamFileImp vtable of 38 or more slots).
#if !defined(APOXI_NO_FILE_ACCESS_DATE) || (APOXI_NO_FILE_ACCESS_DATE != 0 && APOXI_NO_FILE_ACCESS_DATE != 1)
#error "APOXI_NO_FILE_ACCESS_DATE must be defined as 0 or 1"
#endif

// DirectoryIterator: no GetLastError, no m_last_error (size 0x14).
// StorageDevice: no GetLastError, no m_last_error (m_device_Id @+4).
// Headers: Afs/Rfs/DirectoryIterator.hpp, Afs/Rfs/StorageDevice.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 DirectoryIterator ctor a09fca98, StorageDevice ctor a0aa8a9c).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamDirectoryIteratorImp vtable of 6 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RamDirectoryIteratorImp vtable of 7 or more slots).
#if !defined(APOXI_NO_RFS_LAST_ERROR) || (APOXI_NO_RFS_LAST_ERROR != 0 && APOXI_NO_RFS_LAST_ERROR != 1)
#error "APOXI_NO_RFS_LAST_ERROR must be defined as 0 or 1"
#endif

// StorageDevice: no GetMediaAvailableStatus, OnNotifyMediaAvailableStatus; no MediaAvailableStatusNotification
// capability (DEVICE_CAPABILITY_COUNT 4).
// Headers: Afs/Rfs/StorageDevice.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 RamStorageDeviceImp vtable a0d34d78, IsCapabilitySupported a0aa8ac0).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamStorageDeviceImp vtable of 17 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RamStorageDeviceImp vtable of 27 slots).
#if !defined(APOXI_NO_STORAGE_MEDIA_STATUS) || (APOXI_NO_STORAGE_MEDIA_STATUS != 0 && APOXI_NO_STORAGE_MEDIA_STATUS != 1)
#error "APOXI_NO_STORAGE_MEDIA_STATUS must be defined as 0 or 1"
#endif

// StorageDevice: no GetSectorSize, GetClusterSize.
// Headers: Afs/Rfs/StorageDevice.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 RamStorageDeviceImp vtable a0d34d78, IsCapabilitySupported a0aa8ac0).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamStorageDeviceImp vtable of 17 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RamStorageDeviceImp vtable of 27 slots).
#if !defined(APOXI_NO_STORAGE_GEOMETRY) || (APOXI_NO_STORAGE_GEOMETRY != 0 && APOXI_NO_STORAGE_GEOMETRY != 1)
#error "APOXI_NO_STORAGE_GEOMETRY must be defined as 0 or 1"
#endif

// StorageDevice: no ScanDisk.
// Headers: Afs/Rfs/StorageDevice.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 RamStorageDeviceImp vtable a0d34d78, IsCapabilitySupported a0aa8ac0).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamStorageDeviceImp vtable of 17 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RamStorageDeviceImp vtable of 27 slots).
#if !defined(APOXI_NO_STORAGE_SCANDISK) || (APOXI_NO_STORAGE_SCANDISK != 0 && APOXI_NO_STORAGE_SCANDISK != 1)
#error "APOXI_NO_STORAGE_SCANDISK must be defined as 0 or 1"
#endif

// StorageDevice: no SetNativeProperty, GetNativeProperty.
// Headers: Afs/Rfs/StorageDevice.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 RamStorageDeviceImp vtable a0d34d78, IsCapabilitySupported a0aa8ac0).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamStorageDeviceImp vtable of 17 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RamStorageDeviceImp vtable of 27 slots).
#if !defined(APOXI_NO_STORAGE_NATIVE_PROPERTY) || (APOXI_NO_STORAGE_NATIVE_PROPERTY != 0 && APOXI_NO_STORAGE_NATIVE_PROPERTY != 1)
#error "APOXI_NO_STORAGE_NATIVE_PROPERTY must be defined as 0 or 1"
#endif

// StorageDevice: no GetOpenFilesCounter, IncrementOpenFileCounter, DecrementOpenFileCounter, m_open_file_counter
// (m_device_capabilities follows m_name).
// Headers: Afs/Rfs/File.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 RamStorageDeviceImp vtable a0d34d78, IsCapabilitySupported a0aa8ac0).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamStorageDeviceImp vtable of 17 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RamStorageDeviceImp vtable of 27 slots).
#if !defined(APOXI_NO_STORAGE_OPEN_FILE_COUNTER) || (APOXI_NO_STORAGE_OPEN_FILE_COUNTER != 0 && APOXI_NO_STORAGE_OPEN_FILE_COUNTER != 1)
#error "APOXI_NO_STORAGE_OPEN_FILE_COUNTER must be defined as 0 or 1"
#endif

// StorageDevice: no Shutdown.
// Headers: Afs/Rfs/StorageDevice.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 RamStorageDeviceImp vtable a0d34d78, IsCapabilitySupported a0aa8ac0).
// Confirmed: LEOPARD_V2_2.3.16.4 (RamStorageDeviceImp vtable of 17 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RamStorageDeviceImp vtable of 27 slots).
#if !defined(APOXI_NO_STORAGE_SHUTDOWN) || (APOXI_NO_STORAGE_SHUTDOWN != 0 && APOXI_NO_STORAGE_SHUTDOWN != 1)
#error "APOXI_NO_STORAGE_SHUTDOWN must be defined as 0 or 1"
#endif

// No FileDataSink, FileDataSource, FileBinData.
// Headers: Afs/Rfs/FileDataSink.hpp, Afs/Rfs/FileDataSource.hpp, Afs/Rfs/FileBinData.hpp.
// Found: LEOPARD_V3_2.3.19.9 (no RTTI or source path of the three classes).
// Confirmed: LEOPARD_V2_2.3.16.4.
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (RTTI of all three classes).
#if !defined(APOXI_NO_RFS_DATA_ADAPTERS) || (APOXI_NO_RFS_DATA_ADAPTERS != 0 && APOXI_NO_RFS_DATA_ADAPTERS != 1)
#error "APOXI_NO_RFS_DATA_ADAPTERS must be defined as 0 or 1"
#endif

// RootFileSystem: no DeleteFile.
// Headers: Afs/Rfs/RootFileSystem.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 MoveFile a08f38c6 is followed by GetDirectoryIterator a08f395e).
// Confirmed: none checked.
// Not in: VENUS_V1_2.10.27 (705p RootFileSystem::DeleteFile a101d998).
#if !defined(APOXI_NO_RFS_DELETE_FILE) || (APOXI_NO_RFS_DELETE_FILE != 0 && APOXI_NO_RFS_DELETE_FILE != 1)
#error "APOXI_NO_RFS_DELETE_FILE must be defined as 0 or 1"
#endif

// BinData: no Clone (ObtainMemMap follows ReleaseInstance).
// Headers: Auxiliary/BinData.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 BinData vtable a0d4e8b4, PFileBinData::ObtainMemMap a09b717c).
// Confirmed: LEOPARD_V2_2.3.16.4 (BinData vtable of 8 slots).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (BinData vtable of 9 slots).
#if !defined(APOXI_NO_BINDATA_CLONE) || (APOXI_NO_BINDATA_CLONE != 0 && APOXI_NO_BINDATA_CLONE != 1)
#error "APOXI_NO_BINDATA_CLONE must be defined as 0 or 1"
#endif

// WXStrCmp: no locale_sensitive parameter, so WString::CompareTo and WString::Compare have none.
// Headers: Auxiliary/WStrUtil.hpp, Auxiliary/WString.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 WXStrCmp a080edb0, called by Path::operator== a08f2d84).
// Confirmed: none checked.
// Not in: VENUS_V1_2.10.27 (705p WXStrCmp a0f67bfa).
#if !defined(APOXI_NO_WXSTRCMP_LOCALE) || (APOXI_NO_WXSTRCMP_LOCALE != 0 && APOXI_NO_WXSTRCMP_LOCALE != 1)
#error "APOXI_NO_WXSTRCMP_LOCALE must be defined as 0 or 1"
#endif

// ObtainableObject: no Mutex m_mutex (size 8, so Image is 0x24 with m_meta_data @+0x8).
// Headers: Auxiliary/ObjectObtainer.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 ObtainableObject ctor a0843664, Image ctor a08461d8).
// Confirmed: LEOPARD_V2_2.3.16.4 (VS3 ObtainableObject ctor a077ce4c).
// Not in: VENUS_V1_2.10.27, VENUS_V1_2.10.26, MERCURY_V1_2.10.37, MERCURY_V1_2.10.38, GAIA_V1_02.10.41,
// GAIA_V1_02.10.42, SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0 (705p ObtainableObject ctor a0f0b97c constructs
// the Mutex @+0x8).
#if !defined(APOXI_NO_OBTAINABLE_OBJECT_MUTEX) || (APOXI_NO_OBTAINABLE_OBJECT_MUTEX != 0 && APOXI_NO_OBTAINABLE_OBJECT_MUTEX != 1)
#error "APOXI_NO_OBTAINABLE_OBJECT_MUTEX must be defined as 0 or 1"
#endif

// ImageBox: INT m_decoded_frame_count after m_frame_count.
// Headers: Gui/ImageBox.hpp.
// Found: VENUS_V1_2.10.27 (705p OnMessage a0fd463c, InitProperties a0fd346c).
// Confirmed: VENUS_V1_2.10.26, MERCURY_V1_2.10.38, GAIA_V1_02.10.42.
// Not in: SON80_V1_2.10.15, SON80_V1_2.10.15.26, 2.13.0, GEMSTONE15_V2.15.1, LEOPARD_V3_2.3.19.9.
#if !defined(APOXI_HAS_IMAGEBOX_DECODED_FRAME_COUNT) || (APOXI_HAS_IMAGEBOX_DECODED_FRAME_COUNT != 0 && APOXI_HAS_IMAGEBOX_DECODED_FRAME_COUNT != 1)
#error "APOXI_HAS_IMAGEBOX_DECODED_FRAME_COUNT must be defined as 0 or 1"
#endif

// Bitmap: no constructor with transparency, compression, copyright, display, buffer and alpha mask options; instead
// Bitmap(width, height, display_idx) and Bitmap(width, height, compressed, external_buffer, free_external_buffer).
// Headers: Gui/Bitmap.hpp.
// Found: VENUS_V1_2.10.27 (705p Bitmap ctors a0fbcf82 and a0fbcfc2, the only ones besides Bitmap() a0fbcf1c).
// Confirmed: VENUS_V1_2.10.26 (705p PVA48 Bitmap ctors a0fe828a and a0fe82ca).
// Not in: LEOPARD_V3_2.3.19.9 (VS7 Bitmap ctor a081e7b0 takes all options).
#if !defined(APOXI_NO_BITMAP_OPTIONS) || (APOXI_NO_BITMAP_OPTIONS != 0 && APOXI_NO_BITMAP_OPTIONS != 1)
#error "APOXI_NO_BITMAP_OPTIONS must be defined as 0 or 1"
#endif

// Application: UINT32 m_unused @+0x18 between m_bits and m_requested_stacksize; the firmware only zeroes it.
// Headers: Kernel/Application.hpp.
// Found: LEOPARD_V3_2.3.19.9 (VS7 Application ctor a0826464 zeroes +0x18, stack size at +0x1c, name at +0x20;
// +0x18 is 0 in all 49 live applications).
// Confirmed: LEOPARD_V2_2.3.16.4 (VS3 Application ctor a0760152: name at +0x20, stack size at +0x1c).
// Not in: VENUS_V1_2.10.27 (705p Application ctor a0f4f4bc: stack size at +0x18), VENUS_V1_2.10.26,
// MERCURY_V1_2.10.37, GAIA_V1_02.10.42, SON80_V1_2.10.15 (destructors clear the name at +0x1c).
#if !defined(APOXI_HAS_APPLICATION_UNUSED_FIELD) || (APOXI_HAS_APPLICATION_UNUSED_FIELD != 0 && APOXI_HAS_APPLICATION_UNUSED_FIELD != 1)
#error "APOXI_HAS_APPLICATION_UNUSED_FIELD must be defined as 0 or 1"
#endif

#endif  // Apoxi_ApoxiFeatures_hpp
