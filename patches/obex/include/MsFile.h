#pragma once
#include <Auxiliary/WString.hpp>
#include <MsDateTime.h>
#include <MsFileInfo.h>

class BinData;

#if defined(PANASONIC_VS7VQ21A)
const INT MS_FILE_MODE = 7;
#else
const INT MS_FILE_MODE = 10;
#endif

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
#endif
		INT GetFolderName(UINT16 folder, WCHAR *name, MsDateTime *date);
#if !defined(PANASONIC_VS7VQ21A)
		BOOLEAN FindFolder(const WString &name, INT category_type, UINT16 *folder);
#endif
		INT CreateFolder(UINT16 &new_folder, const WCHAR *name, INT category_type);
		INT DeleteFolder(UINT16 folder);

	private:
#if defined(PANASONIC_VS7VQ21A)
		UINT8 m_data[0x98] __attribute__((aligned(4)));
#else
		UINT8 m_data[0xc4] __attribute__((aligned(4)));
#endif
};
