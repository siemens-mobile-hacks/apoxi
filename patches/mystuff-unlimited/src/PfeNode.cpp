#include <Afs/Rfs/Pathname.hpp>
#include <Auxiliary/WStrUtil.hpp>
#include "PfeNode.h"
#include "PfeEntryReader.h"
#include "pfe_database.h"

namespace {

bool FindFile(PfeEntryReader &reader, const WString &name, PfeNode &node) {
	uint16_t *ids = new uint16_t[PFE_MAX_FILES];
	if (!ids)
		return false;
	bool found = false;
	uint32_t count = PfeListFiles(node.folder, ids);
	for (uint32_t i = 0; i < count && !found; i++) {
		if (!reader.ReadFile(ids[i]) || WStrCmp(name.GetCString(), reader.name) != 0)
			continue;
		node.kind = PfeNode::File;
		node.file = ids[i];
		node.size = reader.info.size;
		found = true;
	}
	delete[] ids;
	return found;
}

bool FindSubfolder(PfeEntryReader &reader, const WString &name, PfeNode &node) {
#if defined(PANASONIC_VS7VQ21A)
	uint16_t ids[PFE_MAX_SUBFOLDERS];
	uint32_t count = PfeListSubfolders(*node.category, ids);
	for (uint32_t i = 0; i < count; i++) {
		if (!reader.ReadFolder(ids[i]) || WStrCmp(name.GetCString(), reader.name) != 0)
			continue;
		node.folder = ids[i];
		return true;
	}
	return false;
#else
	return reader.file.FindFolder(name, node.category->type, &node.folder);
#endif
}

bool Lookup(const WString &name, PfeNode &node) {
	PfeEntryReader *reader = new PfeEntryReader;
	if (!reader)
		return false;
	bool found = (node.IsCategoryFolder() && FindSubfolder(*reader, name, node)) || FindFile(*reader, name, node);
	delete reader;
	return found;
}

}

bool PfeNode::IsCategoryFolder() const {
	return kind == Folder && folder == category->folder;
}

PfeNode PfeNode::Resolve(const Pathname &pathname) {
	PfeNode node = {Root, nullptr, 0, 0, 0};
	unsigned count = pathname.GetSegmentCount();
	if (count == 0)
		return node;

	node.kind = NotFound;
	WString first = pathname.GetSegmentAt(0);
	for (uint32_t i = 0; i < PFE_CATEGORY_COUNT; i++) {
		if (WStrCmp(first.GetCString(), PFE_CATEGORIES[i].name) == 0) {
			node.kind = Folder;
			node.category = &PFE_CATEGORIES[i];
			node.folder = PFE_CATEGORIES[i].folder;
			break;
		}
	}
	for (unsigned i = 1; i < count && node.kind != NotFound; i++) {
		if (node.kind != Folder || !Lookup(pathname.GetSegmentAt(i), node))
			node.kind = NotFound;
	}
	return node;
}
