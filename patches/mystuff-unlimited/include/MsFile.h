#pragma once
#include <Auxiliary/WString.hpp>
#include <MsDateTime.h>
#include <MsFileInfo.h>

class BinData;
class Bitmap;
struct MsThumbnailSource;

const INT MS_OPEN_READ = 0;
const INT MS_OPEN_WRITE = 1;

class MsFile {
	public:
		MsFile(INT mode);
		~MsFile();
		INT Open(UINT16 id, INT mode);
		INT GetInfo(MsFileInfo &info);
		INT Write(const void *data, UINT32 offset, UINT32 length);
		INT Close();
#if MS_HAS_BIN_DATA_THUMBNAIL
		INT CreateThumbnail(BinData *source, INT write_mode, INT from_file, UINT16 id);
#else
		INT CreateThumbnail(const UINT8 *data, INT write_mode, INT from_file, UINT16 id);
		INT DrawThumbnail(MsThumbnailSource &source, INT format, INT category, Bitmap *thumbnail);
#endif
		INT GetFolderName(UINT16 folder, WCHAR *name, MsDateTime *date);
#if MS_HAS_FIND_FOLDER
		BOOLEAN FindFolder(const WString &name, INT category_type, UINT16 *folder);
#endif
		INT CreateFolder(UINT16 &new_folder, const WCHAR *name, INT category_type);
		INT DeleteFolder(UINT16 folder);

	private:
		UINT8 m_pad_0[4];

	public:
		UINT32 m_data_size;

	private:
		UINT8 m_pad_8[0x1c - 0x8];

	public:
		MsFileInfo m_info;

	private:
		UINT8 m_pad_after_info[MS_FILE_DATA_END - 0x1c - sizeof(MsFileInfo)];
};

static_assert(__builtin_offsetof(MsFile, m_info) == 0x1c, "MsFile layout");
static_assert(__builtin_offsetof(MsFile, m_data_size) == 0x4, "MsFile layout");
static_assert(sizeof(MsFile) == ((MS_FILE_DATA_END + 3) & ~3), "MsFile size");
