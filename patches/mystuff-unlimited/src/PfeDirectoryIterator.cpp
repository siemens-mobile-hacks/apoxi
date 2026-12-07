#include "PfeDirectoryIterator.h"
#include "PfeEntryReader.h"
#include "PfeStorageDevice.h"
#include "pfe_database.h"

PfeDirectoryIterator::PfeDirectoryIterator(const Pathname &dir_pathname, const FileFilterPtr &filter,
		const PfeNode &node) :
	DirectoryIterator(dir_pathname, filter, WString(PfeStorageDevice::DEVICE_ID)), m_node(node),
	m_ids(nullptr), m_count(0), m_subfolders(0), m_pos(0) {
	if (node.kind == PfeNode::Root)
		m_count = PFE_CATEGORY_COUNT;
	if (node.kind == PfeNode::Folder)
		m_ids = new uint16_t[PFE_MAX_SUBFOLDERS + PFE_MAX_FILES];
	if (m_ids) {
		if (node.IsCategoryFolder())
			m_subfolders = PfeListSubfolders(*node.category, m_ids);
		m_count = m_subfolders + PfeListFiles(node.folder, m_ids + m_subfolders);
	}
	Load();
	ApplyInitialFilter();
}

PfeDirectoryIterator::~PfeDirectoryIterator() {
	delete[] m_ids;
}

DirectoryIterator &PfeDirectoryIterator::AtomicIncrement() {
	m_pos++;
	Load();
	return *this;
}

void PfeDirectoryIterator::Load() {
	Pathname &current = m_cur_path.GetPathname();
	PfeEntryReader *reader = new PfeEntryReader;
	for (; reader && m_pos < m_count; m_pos++) {
		const wchar_t *name = nullptr;
		if (m_node.kind == PfeNode::Root) {
			name = PFE_CATEGORIES[m_pos].name;
		} else if (m_pos < m_subfolders) {
			if (reader->ReadFolder(m_ids[m_pos]))
				name = reader->name;
		} else if (reader->ReadFile(m_ids[m_pos])) {
			name = reader->name;
		}
		if (!name || !name[0])
			continue;
		current.Init(m_dir_pathname.ToWString());
		current.Add(WString(name));
		delete reader;
		return;
	}
	delete reader;
	current.Reset();
#if !APOXI_NO_RFS_LAST_ERROR
	m_last_error = File::EndOfDirectoryError;
#endif
}
