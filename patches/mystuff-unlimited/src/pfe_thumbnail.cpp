#include <MsFile.h>
#if defined(PANASONIC_VS7VQ21A)
#include "PfeThumbnailThreadlet.h"
#else
#include <Gui/Bitmap.hpp>
#include <Kernel/ExecutionContext.hpp>
#include <Kernel/MessageRouter.hpp>
#include <Kernel/MsgTypes.hpp>
#include <MsThumbnailSource.h>
#include <my_stuff.h>
#include "pfe_file_info.h"
#include "pfe_thumbnail.h"
#endif

#if defined(PANASONIC_VS7VQ21A)
extern "C" INT pfe_schedule_thumbnail(MsFile *file, BinData *source, INT write_mode, INT from_file, UINT16 id) {
	PfeThumbnailThreadlet *threadlet = PfeThumbnailThreadlet::Create(id);
	if (!threadlet)
		return file->CreateThumbnail(source, write_mode, from_file, id);
	threadlet->Execute(FALSE);
	return 0;
}
#else
namespace {

const UINT32 THUMBNAIL_OFFSET = 0x80;
const UINT32 THUMBNAIL_FLAG_OFFSET = 0xe;

void WriteThumbnail(MsFile &file, const Bitmap &picture) {
	if (file.Write(picture.GetBits(), THUMBNAIL_OFFSET, PFE_THUMBNAIL_PIXELS * sizeof(DDrvAtom)) != MsWritten)
		return;
	UINT8 has_thumbnail = 1;
	file.Write(&has_thumbnail, THUMBNAIL_FLAG_OFFSET, sizeof(has_thumbnail));
}

void CreateThumbnail(UINT16 id) {
	MsFileInfo info;
	MsFile source_file(MS_FILE_MODE);
	bool known = PfeReadFileInfo(source_file, id, MS_OPEN_READ, info);
	source_file.Close();
	if (!known)
		return;
	Bitmap picture(PFE_THUMBNAIL_WIDTH, PFE_THUMBNAIL_HEIGHT);
	if (!picture.IsValid())
		return;
	MsThumbnailSource source;
	source.id = id;
	if (source_file.DrawThumbnail(source, info.format, info.type, &picture) != MsOk)
		return;
	MsFileInfo current;
	MsFile file(MS_FILE_MODE);
	if (PfeReadFileInfo(file, id, MS_OPEN_WRITE, current) && PfeIsSameFile(current, info))
		WriteThumbnail(file, picture);
	file.Close();
}

void CreatePendingThumbnail(void *id) {
	UINT16 *pending = static_cast<UINT16 *>(id);
	CreateThumbnail(*pending);
	delete pending;
}

}

extern "C" void pfe_schedule_thumbnail(MsFile *file, UINT16 id) {
	UINT16 *pending = nullptr;
	if (file->m_info.type == MsCategoryPictures && file->m_info.drm == MS_DRM_NONE)
		pending = new UINT16(id);
	if (!pending) {
		file->CreateThumbnail(nullptr, 0, 1, id);
		return;
	}
	ContextExecuteMsg msg(&ExecutionContext::GetCurrentContext(), CreatePendingThumbnail, pending);
	MessageRouter::Post(msg);
}
#endif
