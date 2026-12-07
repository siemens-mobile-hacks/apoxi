#include <string.h>
#include <AddOns/MultiMedia/ImageFactory.hpp>
#include <Gui/Bitmap.hpp>
#include <Gui/BitmapDc.hpp>
#include <Gui/Image.hpp>
#include <Kernel/Application.hpp>
#include <Kernel/MessageRouter.hpp>
#include <Kernel/MsgTypes.hpp>
#include <Kernel/System.hpp>
#include <MsFile.h>
#include <PFileBinData.h>
#include <fit_image_size.h>
#include <locale_config.h>
#include <my_stuff.h>
#include "PfeThumbnailThreadlet.h"
#include "pfe_file_info.h"
#include "pfe_thumbnail.h"

static_assert(sizeof(Threadlet) == 0x1c, "Threadlet size");
static_assert(sizeof(Bitmap) == 0x14, "Bitmap size");

namespace {

const UINT32 THUMBNAIL_OFFSET = 0x68;
const UINT BLACK_THUMBNAIL_FEATURE = 0x30;
const DDrvAtom BLACK = 0x0000;
const DDrvAtom WHITE = 0xffff;
const DDrvAtom FRAME_LIGHT = 0x9495;
const DDrvAtom FRAME_DARK = 0x4a4a;

void DrawFrame(DDrvAtom *thumbnail) {
	for (XYDIM x = 0; x < PFE_THUMBNAIL_WIDTH; x++) {
		thumbnail[x] = FRAME_LIGHT;
		thumbnail[(PFE_THUMBNAIL_HEIGHT - 1) * PFE_THUMBNAIL_WIDTH + x] = FRAME_DARK;
	}
	for (XYDIM y = 0; y < PFE_THUMBNAIL_HEIGHT; y++) {
		thumbnail[y * PFE_THUMBNAIL_WIDTH] = FRAME_LIGHT;
		thumbnail[y * PFE_THUMBNAIL_WIDTH + PFE_THUMBNAIL_WIDTH - 1] = FRAME_DARK;
	}
}

void ComposeThumbnail(DDrvAtom *thumbnail, const Bitmap &picture, bool framed) {
	DDrvAtom background = framed ? WHITE : BLACK;
	for (UINT32 i = 0; i < PFE_THUMBNAIL_PIXELS; i++)
		thumbnail[i] = background;
	XYDIM margin = framed ? 1 : 0;
	XYDIM width = picture.GetWidth();
	XYDIM height = picture.GetHeight();
	XYDIM left = margin + (PFE_THUMBNAIL_WIDTH - 2 * margin - width) / 2;
	XYDIM top = margin + (PFE_THUMBNAIL_HEIGHT - 2 * margin - height) / 2;
	const DDrvAtom *source = picture.GetBits();
	for (XYDIM y = 0; y < height; y++)
		memcpy(thumbnail + (top + y) * PFE_THUMBNAIL_WIDTH + left, source + y * width, width * sizeof(DDrvAtom));
	if (framed)
		DrawFrame(thumbnail);
}

}

PfeThumbnailThreadlet *PfeThumbnailThreadlet::Create(UINT16 id) {
	MsFileInfo info;
	MsFile file(MS_FILE_MODE);
	bool known = PfeReadFileInfo(file, id, MS_OPEN_READ, info);
	file.Close();
	if (!known || info.type != MsCategoryPictures)
		return nullptr;
	BinData *data = PFileBinData::CreateInstance(MS_FILE_MODE, id);
	if (!data)
		return nullptr;
	bool framed = !IsLocaleFeatureEnabled(BLACK_THUMBNAIL_FEATURE);
	PfeThumbnailThreadlet *threadlet = new PfeThumbnailThreadlet(info, framed, data);
	if (!threadlet)
		data->ReleaseInstance();
	return threadlet;
}

PfeThumbnailThreadlet::PfeThumbnailThreadlet(const MsFileInfo &file, bool framed, BinData *data) :
	m_owner(System::GetActiveApplication()), m_file(file), m_framed(framed), m_decoded(false), m_data(data),
	m_image(nullptr), m_picture(nullptr) {
}

PfeThumbnailThreadlet::~PfeThumbnailThreadlet() {
	delete m_picture;
}

INT PfeThumbnailThreadlet::Fn() {
	m_decoded = Decode();
	return 0;
}

bool PfeThumbnailThreadlet::Decode() {
	BOOLEAN decodable = FALSE;
	m_image = ImageFactory::CreateImage(m_data, &decodable);
	if (!m_image || !decodable)
		return false;
	XYDIM margin = m_framed ? 1 : 0;
	XYDIM width = PFE_THUMBNAIL_WIDTH - 2 * margin;
	XYDIM height = PFE_THUMBNAIL_HEIGHT - 2 * margin;
	FitImageSize(m_image, &width, &height);
	m_picture = new Bitmap(width, height);
	if (!m_picture || !m_picture->IsValid())
		return false;
	DDrvAtom *bits = m_picture->GetBits();
	for (UINT32 i = 0; i < static_cast<UINT32>(width * height); i++)
		bits[i] = BLACK;
	BitmapDc dc(m_picture);
	dc.BitmapDc::AdjustBoundingRect();
	return m_image->Draw(&dc, 0, 0, 0, width, height);
}

void PfeThumbnailThreadlet::OnEndOfExecute() {
	ContextExecuteMsg msg(m_owner, Save, this);
	MessageRouter::Post(msg);
}

void PfeThumbnailThreadlet::Save(void *threadlet) {
	PfeThumbnailThreadlet *thumbnail = static_cast<PfeThumbnailThreadlet *>(threadlet);
	thumbnail->ReleaseData();
	if (thumbnail->m_decoded)
		thumbnail->Write();
	delete thumbnail;
}

void PfeThumbnailThreadlet::ReleaseData() {
	if (m_image)
		ImageFactory::DestroyImage(m_image);
	else
		m_data->ReleaseInstance();
	m_image = nullptr;
	m_data = nullptr;
}

void PfeThumbnailThreadlet::Write() const {
	DDrvAtom *thumbnail = new DDrvAtom[PFE_THUMBNAIL_PIXELS];
	if (!thumbnail)
		return;
	ComposeThumbnail(thumbnail, *m_picture, m_framed);
	MsFile file(MS_FILE_MODE);
	MsFileInfo current;
	if (PfeReadFileInfo(file, m_file.id, MS_OPEN_WRITE, current) && PfeIsSameFile(current, m_file))
		file.Write(thumbnail, THUMBNAIL_OFFSET, PFE_THUMBNAIL_PIXELS * sizeof(DDrvAtom));
	file.Close();
	delete[] thumbnail;
}
