#pragma once
#include <firmware_config.h>

// MsFile::CreateThumbnail takes a BinData source; there is no MsFile::DrawThumbnail.
// Headers: mystuff-unlimited MsFile.h.
// Found: VS7VQ21A (CreateThumbnail a09b36ea).
// Not in: 705PVA58 (CreateThumbnail(const UINT8 *) a0437794, DrawThumbnail a0436e18), 705PVA57.
#if !defined(MS_HAS_BIN_DATA_THUMBNAIL) || (MS_HAS_BIN_DATA_THUMBNAIL != 0 && MS_HAS_BIN_DATA_THUMBNAIL != 1)
#error "MS_HAS_BIN_DATA_THUMBNAIL must be defined as 0 or 1"
#endif

// MsFile::FindFolder.
// Headers: mystuff-unlimited MsFile.h.
// Found: 705PVA58 (a043b8d8).
// Confirmed: 705PVA57.
// Not in: VS7VQ21A (not found).
#if !defined(MS_HAS_FIND_FOLDER) || (MS_HAS_FIND_FOLDER != 0 && MS_HAS_FIND_FOLDER != 1)
#error "MS_HAS_FIND_FOLDER must be defined as 0 or 1"
#endif

// MsGetFreeSpace(client, free_bytes, category_type, free_permille) instead of MsGetFreeSpace(client, free_bytes).
// Headers: mystuff-unlimited my_stuff.h.
// Found: VS7VQ21A (a09b137e).
// Not in: 705PVA58 (a0438208), 705PVA57.
#if !defined(MS_HAS_FREE_SPACE_BY_CATEGORY) || \
	(MS_HAS_FREE_SPACE_BY_CATEGORY != 0 && MS_HAS_FREE_SPACE_BY_CATEGORY != 1)
#error "MS_HAS_FREE_SPACE_BY_CATEGORY must be defined as 0 or 1"
#endif

// My Stuff categories Games (0x25, folder 0x27) and Templates (0x26, folder 0x28).
// Headers: mystuff-unlimited my_stuff.h, obex-ftp obex.h.
// Found: 705PVA58 (LcObexApp::PcXMLFolderEncProcess a0fb752a lists both folders).
// Confirmed: 705PVA57.
// Not in: VS7VQ21A (LcObexApp::PcXMLFolderEncProcess a08ce830).
#if !defined(MS_HAS_GAMES_CATEGORY) || (MS_HAS_GAMES_CATEGORY != 0 && MS_HAS_GAMES_CATEGORY != 1)
#error "MS_HAS_GAMES_CATEGORY must be defined as 0 or 1"
#endif

// MyStuffService::MyStuffNotify, the virtual method before MyStuffDeleteFile.
// Headers: mystuff-unlimited MyStuffService.h.
// Found: 705PVA58 (the delete helper a0fb64be of LcObexApp calls MyStuffDeleteFile through slot +0xc at a0fb6526).
// Confirmed: 705PVA57.
// Not in: VS7VQ21A (the delete helper a08cdfc2 calls it through slot +0x8 at a08ce026).
#if !defined(MS_HAS_MYSTUFF_NOTIFY) || (MS_HAS_MYSTUFF_NOTIFY != 0 && MS_HAS_MYSTUFF_NOTIFY != 1)
#error "MS_HAS_MYSTUFF_NOTIFY must be defined as 0 or 1"
#endif

// PanaFileDataSink::RegisterFileUnlocked, vtable slot +0x28 before CommitFile.
// Headers: mystuff-unlimited PanaFileDataSink.h.
// Found: 705PVA58 (vtable a0d8a3fc: +0x28 a03b6208, CommitFile +0x2c a03b6218).
// Needs MS_HAS_SINK_CONTENT_INFO (trailer_size).
// Confirmed: 705PVA57.
// Not in: VS7VQ21A (vtable a0d27e24: CommitFile +0x28 a09b76c4).
#if !defined(MS_HAS_REGISTER_FILE_UNLOCKED) || \
	(MS_HAS_REGISTER_FILE_UNLOCKED != 0 && MS_HAS_REGISTER_FILE_UNLOCKED != 1)
#error "MS_HAS_REGISTER_FILE_UNLOCKED must be defined as 0 or 1"
#endif

// PanaFileDataSink::CreateInstance takes content, digest and trailer_size; RegisterFile takes trailer_size.
// Headers: mystuff-unlimited PanaFileDataSink.h, my_stuff.h.
// Found: 705PVA58 (CreateInstance a03b5aa8).
// Confirmed: 705PVA57.
// Not in: VS7VQ21A (CreateInstance(name, size, drm, client) a09b72da, RegisterFile(folder, drm) a09b751c).
#if !defined(MS_HAS_SINK_CONTENT_INFO) || (MS_HAS_SINK_CONTENT_INFO != 0 && MS_HAS_SINK_CONTENT_INFO != 1)
#error "MS_HAS_SINK_CONTENT_INFO must be defined as 0 or 1"
#endif

// PanaFileDataSink::CreateStreamingInstance, a sink for a file whose size is unknown.
// Headers: mystuff-unlimited PanaFileDataSink.h.
// Found: 705PVA58 (a03b5cc2).
// Needs MS_HAS_SINK_CONTENT_INFO (content).
// Confirmed: 705PVA57.
// Not in: VS7VQ21A (not found; CreateInstance a09b72da is the only creator).
#if !defined(MS_HAS_STREAMING_SINK) || (MS_HAS_STREAMING_SINK != 0 && MS_HAS_STREAMING_SINK != 1)
#error "MS_HAS_STREAMING_SINK must be defined as 0 or 1"
#endif
#if (MS_HAS_STREAMING_SINK || MS_HAS_REGISTER_FILE_UNLOCKED) && !MS_HAS_SINK_CONTENT_INFO
#error "MS_HAS_STREAMING_SINK and MS_HAS_REGISTER_FILE_UNLOCKED need MS_HAS_SINK_CONTENT_INFO"
#endif

// Values that differ between firmwares without a named member behind them.
// MS_CLIENT_LCOBEX, MS_FILE_MODE: My Stuff client and file mode of LcObexApp::PcGetMyStuffObject
// (705PVA58 a0fb743e and a0fb736c, VS7VQ21A a08ce670).
// MS_NAME_CHARS, MS_FILE_INFO_SIZE: MsFileInfo name length and size; format and drm follow the name
// (VS7VQ21A PanaFileDataSink::RegisterFile a09b751c writes drm at info+0x4e).
// MS_FILE_DATA_END: end of the data MsFile's constructor writes (705PVA58 a0433cac, VS7VQ21A a09b1c08).
// MS_CARD_CATEGORY: category of the memory card folders, which has no files of its own; MsGetSubfolders lists them
// (705PVA58 a0438450: type 0x2a, folders 0x2b to 0x34; VS7VQ21A a09b6eca: type 0x1c, folders 0x1d to 0x26) and
// MsFile::GetFolderName names them from the card table (705PVA58 a043b77c, VS7VQ21A a09b6518).
// MS_MAX_FILE_SIZE: chosen by mystuff-unlimited, the largest file its size checks in hooks.S accept.
// BT_OBEX_IMPL_MUTEX_OFFSET: BtObexImpl's channel arrays differ in size (705PVA58 stride 0x11dc, VS7VQ21A 0x76c).
// LCOBEXAPP_*_OFFSET: LcObexApp has different members after m_state (705PVA58 ctor a0fb86b0, VS7VQ21A a08cfbd0).
// PHONE_MODEL: chosen by obex-ftp for x-obex/capability; the firmware reads the model from EEP element 0x1bf7.
#if !defined(MS_CLIENT_LCOBEX)
#error "MS_CLIENT_LCOBEX must be defined"
#endif
#if !defined(MS_FILE_MODE)
#error "MS_FILE_MODE must be defined"
#endif
#if !defined(MS_NAME_CHARS)
#error "MS_NAME_CHARS must be defined"
#endif
#if !defined(MS_FILE_INFO_SIZE)
#error "MS_FILE_INFO_SIZE must be defined"
#endif
#if !defined(MS_FILE_DATA_END)
#error "MS_FILE_DATA_END must be defined"
#endif
#if !defined(MS_CARD_CATEGORY)
#error "MS_CARD_CATEGORY must be defined"
#endif
#if !defined(MS_MAX_FILE_SIZE)
#error "MS_MAX_FILE_SIZE must be defined"
#endif
#if !defined(BT_OBEX_IMPL_MUTEX_OFFSET)
#error "BT_OBEX_IMPL_MUTEX_OFFSET must be defined"
#endif
#if !defined(LCOBEXAPP_SERVER_OFFSET)
#error "LCOBEXAPP_SERVER_OFFSET must be defined"
#endif
#if !defined(LCOBEXAPP_SETPATH_OFFSET)
#error "LCOBEXAPP_SETPATH_OFFSET must be defined"
#endif
#if !defined(LCOBEXAPP_GET_OBJECT_OFFSET)
#error "LCOBEXAPP_GET_OBJECT_OFFSET must be defined"
#endif
#if !defined(PHONE_MODEL)
#error "PHONE_MODEL must be defined"
#endif
