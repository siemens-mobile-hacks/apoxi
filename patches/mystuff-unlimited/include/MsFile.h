#pragma once
#include <Auxiliary/WString.hpp>
#include <MsDateTime.h>
#include <MsFileInfo.h>

class BinData;
class Bitmap;
struct MsThumbnailSource;

#if defined(PANASONIC_VS7VQ21A)
const INT MS_FILE_MODE = 7;
#else
const INT MS_FILE_MODE = 10;
#endif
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
#if defined(PANASONIC_VS7VQ21A)
		INT CreateThumbnail(BinData *source, INT write_mode, INT from_file, UINT16 id);
#else
		INT CreateThumbnail(const UINT8 *data, INT write_mode, INT from_file, UINT16 id);
		INT DrawThumbnail(MsThumbnailSource &source, INT format, INT category, Bitmap *thumbnail);
#endif
		INT GetFolderName(UINT16 folder, WCHAR *name, MsDateTime *date);
#if !defined(PANASONIC_VS7VQ21A)
		BOOLEAN FindFolder(const WString &name, INT category_type, UINT16 *folder);
#endif
		INT CreateFolder(UINT16 &new_folder, const WCHAR *name, INT category_type);
		INT DeleteFolder(UINT16 folder);

	private:
#if defined(PANASONIC_VS7VQ21A)
		UINT8 m_pad_0[4];

	public:
		UINT32 m_data_size;

	private:
		UINT8 m_pad_8[0x1c - 0x8];
#else
		UINT8 m_pad_0[0x1c] __attribute__((aligned(4)));
#endif

	public:
		MsFileInfo m_info;

	private:
#if defined(PANASONIC_VS7VQ21A)
		UINT8 m_pad_88[0x96 - 0x88];
#else
		UINT8 m_pad_a8[0xc4 - 0xa8];
#endif
};

static_assert(__builtin_offsetof(MsFile, m_info) == 0x1c, "MsFile layout");
#if defined(PANASONIC_VS7VQ21A)
static_assert(__builtin_offsetof(MsFile, m_data_size) == 0x4, "MsFile layout");
static_assert(sizeof(MsFile) == 0x98, "MsFile size");
#else
static_assert(sizeof(MsFile) == 0xc4, "MsFile size");
#endif
