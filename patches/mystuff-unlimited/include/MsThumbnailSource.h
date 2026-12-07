#pragma once
#include <Kernel/Types.hpp>

class Pathname;

struct MsThumbnailSource {
	MsThumbnailSource();

	UINT16 id;
	const UINT8 *data;
	UINT32 size;
	const Pathname *pathname;
	BOOLEAN drm_protected;
	UINT8 client;
	BOOLEAN any_size;
};

static_assert(__builtin_offsetof(MsThumbnailSource, pathname) == 0xc, "MsThumbnailSource layout");
static_assert(__builtin_offsetof(MsThumbnailSource, any_size) == 0x12, "MsThumbnailSource layout");
