#pragma once
#include <Auxiliary/WString.hpp>
#include <MsDateTime.h>
#include <MsFileInfo.h>

const INT MS_FILE_MODE = 10;

class MsFile {
	public:
		MsFile(INT mode);
		~MsFile();
		INT Open(UINT16 id, INT mode);
		INT GetInfo(MsFileInfo &info);
		INT Close();
		INT GetFolderName(UINT16 folder, WCHAR *name, MsDateTime *date);
		BOOLEAN FindFolder(const WString &name, INT category_type, UINT16 *folder);
		INT CreateFolder(UINT16 &new_folder, const WCHAR *name, INT category_type);
		INT DeleteFolder(UINT16 folder);

	private:
		UINT8 m_data[0xc4] __attribute__((aligned(4)));
};
