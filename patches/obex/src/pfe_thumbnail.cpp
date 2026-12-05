#include <MsFile.h>
#include "PfeThumbnailThreadlet.h"

extern "C" INT pfe_schedule_thumbnail(MsFile *file, BinData *source, INT write_mode, INT from_file, UINT16 id) {
	PfeThumbnailThreadlet *threadlet = PfeThumbnailThreadlet::Create(id);
	if (!threadlet)
		return file->CreateThumbnail(source, write_mode, from_file, id);
	threadlet->Execute(FALSE);
	return 0;
}
