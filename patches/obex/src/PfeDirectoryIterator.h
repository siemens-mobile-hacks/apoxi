#pragma once
#include <stdint.h>
#include <Afs/Rfs/DirectoryIterator.hpp>
#include "PfeNode.h"

class PfeDirectoryIterator : public DirectoryIterator {
	public:
		PfeDirectoryIterator(const Pathname &dir_pathname, const FileFilterPtr &filter, const PfeNode &node);
		virtual ~PfeDirectoryIterator();

	protected:
		virtual DirectoryIterator &AtomicIncrement();

	private:
		void Load();

		PfeNode m_node;
		uint16_t *m_ids;
		uint32_t m_count;
		uint32_t m_subfolders;
		uint32_t m_pos;
};
