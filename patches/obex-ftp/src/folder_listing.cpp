#include <Afs/Rfs/RootFileSystem.hpp>
#include <Afs/Rfs/DirectoryIterator.hpp>
#include <Afs/Rfs/FileFilter.hpp>
#include <Afs/Rfs/StorageDeviceIterator.hpp>
#include <Afs/Rfs/StorageDeviceFilter.hpp>
#include <Auxiliary/String.hpp>
#include <stdio.h>
#include <string.h>
#include <LcObexXmlBuffer.h>
#include "folder_listing.h"
#include "obex.h"

namespace {

const uint32_t MAX_ENTRIES = 2000;

struct Category {
	const wchar_t *name;
	uint16_t folder;
};

const Category CATEGORIES[] = {
	{L"Pictures", FOLDER_PICTURES},
	{L"Sounds", FOLDER_SOUNDS},
	{L"Videos", FOLDER_VIDEOS},
#if !defined(PANASONIC_VS7VQ21A)
	{L"Games", FOLDER_GAMES},
	{L"Templates", FOLDER_TEMPLATES},
#endif
};

const wchar_t *XmlEntity(wchar_t c) {
	switch (c) {
		case '&':
			return L"&amp;";
		case '<':
			return L"&lt;";
		case '>':
			return L"&gt;";
		case '"':
			return L"&quot;";
		default:
			return nullptr;
	}
}

void XmlEscape(WString &out, const WString &text) {
	const wchar_t *chars = text.GetCString();
	int start = 0;
	for (int i = 0; chars[i]; i++) {
		const wchar_t *entity = XmlEntity(chars[i]);
		if (!entity)
			continue;
		out << text.Substring(start, i - start) << entity;
		start = i + 1;
	}
	out << text.Substring(start);
}

bool XmlEntry(bool is_dir, const WString &name, uint32_t size) {
	WString line(is_dir ? L"<folder name=\"" : L"<file name=\"");
	XmlEscape(line, name);
	if (!is_dir)
		line << L"\" size=\"" << static_cast<int32_t>(size);
	line << L"\"/>\r\n";
	String utf8 = line.ToUtf8String();
	uint32_t length = utf8.GetLength();
	LcObexXmlBuffer &xml = lcobex_xml_buffer;
	if (xml.length + length > xml.capacity)
		return false;
	memcpy(xml.data + xml.length, utf8.GetCString(), length);
	xml.length += length;
	return true;
}

}

bool FsListDevices() {
	StorageDeviceIteratorPtr it = RootFileSystem::GetStorageDeviceIterator(StorageDeviceFilterPtr());
	for (; it.IsValid() && it->IsValid(); it->Increment()) {
		const WString &name = it->GetStorageDeviceId();
		if (!RootFileSystem::IsDirectory(Path(Pathname(), name)))
			continue;
		if (!XmlEntry(true, name, 0))
			return false;
	}
	return true;
}

bool FsListDirectory(const Path &dir) {
	DirectoryIteratorPtr iter = RootFileSystem::GetDirectoryIterator(dir, FileFilterPtr());
	if (!iter.IsValid())
		return false;
	uint32_t entries = 0;
	for (DirectoryIterator *it = iter.Get(); it->IsValid() && entries++ < MAX_ENTRIES; it->Increment()) {
		Path entry(it->GetPath());
		WString leaf = entry.GetPathname().GetLeaf();
		if (leaf.IsEmpty() || entry == dir)
			continue;
		FilePtr file = RootFileSystem::GetFile(entry);
		bool is_dir = file.IsValid() && file->IsDirectory();
		uint32_t size = 0;
		if (!is_dir && file.IsValid())
			file->GetSize(size);
		if (!XmlEntry(is_dir, leaf, size))
			return false;
	}
	return true;
}

bool FsIsCategoryFolder(uint16_t folder) {
	for (const Category &category : CATEGORIES) {
		if (category.folder == folder)
			return true;
	}
	return false;
}

bool FsListCategories() {
	for (const Category &category : CATEGORIES) {
		char number[8];
		sprintf(number, "%.2d ", category.folder);
		WString name(number);
		name << category.name;
		if (!XmlEntry(true, name, 0))
			return false;
	}
	return true;
}
