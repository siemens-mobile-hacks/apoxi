#pragma once
#include <stdint.h>
#include "PfeCategory.h"

class Pathname;

struct PfeNode {
	enum Kind {
		NotFound,
		Root,
		Folder,
		File,
	};

	Kind kind;
	const PfeCategory *category;
	uint16_t folder;
	uint16_t file;
	uint32_t size;

	bool IsCategoryFolder() const;

	static PfeNode Resolve(const Pathname &pathname);
};
