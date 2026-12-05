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
#include "PfeThumbnailThreadlet.h"

static_assert(sizeof(Threadlet) == 0x1c, "Threadlet size");
static_assert(sizeof(Bitmap) == 0x14, "Bitmap size");

namespace {

const INT MS_OK = 0;
const INT MS_OPEN_READ = 0;
const INT MS_OPEN_WRITE = 1;
const UINT16 MS_CATEGORY_PICTURES = 2;
const UINT32 THUMBNAIL_OFFSET = 0x68;
const XYDIM THUMBNAIL_WIDTH = 69;
const XYDIM THUMBNAIL_HEIGHT = 52;
const UINT32 THUMBNAIL_PIXELS = THUMBNAIL_WIDTH * THUMBNAIL_HEIGHT;
const UINT BLACK_THUMBNAIL_FEATURE = 0x30;
const DDrvAtom BLACK = 0x0000;
const DDrvAtom WHITE = 0xffff;
const DDrvAtom FRAME_LIGHT = 0x9495;
const DDrvAtom FRAME_DARK = 0x4a4a;

void DrawFrame(DDrvAtom *thumbnail) {
	for (XYDIM x = 0; x < THUMBNAIL_WIDTH; x++) {
		thumbnail[x] = FRAME_LIGHT;
		thumbnail[(THUMBNAIL_HEIGHT - 1) * THUMBNAIL_WIDTH + x] = FRAME_DARK;
	}
	for (XYDIM y = 0; y < THUMBNAIL_HEIGHT; y++) {
		thumbnail[y * THUMBNAIL_WIDTH] = FRAME_LIGHT;
		thumbnail[y * THUMBNAIL_WIDTH + THUMBNAIL_WIDTH - 1] = FRAME_DARK;
	}
}

void ComposeThumbnail(DDrvAtom *thumbnail, const Bitmap &picture, bool framed) {
	DDrvAtom background = framed ? WHITE : BLACK;
	for (UINT32 i = 0; i < THUMBNAIL_PIXELS; i++)
		thumbnail[i] = background;
	XYDIM margin = framed ? 1 : 0;
	XYDIM width = picture.GetWidth();
	XYDIM height = picture.GetHeight();
	XYDIM left = margin + (THUMBNAIL_WIDTH - 2 * margin - width) / 2;
	XYDIM top = margin + (THUMBNAIL_HEIGHT - 2 * margin - height) / 2;
	const DDrvAtom *source = picture.GetBits();
	for (XYDIM y = 0; y < height; y++)
		memcpy(thumbnail + (top + y) * THUMBNAIL_WIDTH + left, source + y * width, width * sizeof(DDrvAtom));
	if (framed)
		DrawFrame(thumbnail);
}

bool ReadFileInfo(MsFile &file, UINT16 id, INT mode, MsFileInfo &info) {
	return file.Open(id, mode) == MS_OK && file.GetInfo(info) == MS_OK;
}

bool IsSameFile(const MsFileInfo &file, const MsFileInfo &other) {
	return file.type == other.type && file.size == other.size && file.date.year == other.date.year &&
		file.date.month == other.date.month && file.date.day == other.date.day && file.date.hour == other.date.hour &&
		file.date.minute == other.date.minute && file.date.second == other.date.second;
}

}

PfeThumbnailThreadlet *PfeThumbnailThreadlet::Create(UINT16 id) {
	MsFileInfo info;
	MsFile file(MS_FILE_MODE);
	bool known = ReadFileInfo(file, id, MS_OPEN_READ, info);
	file.Close();
	if (!known || info.type != MS_CATEGORY_PICTURES)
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
	XYDIM width = THUMBNAIL_WIDTH - 2 * margin;
	XYDIM height = THUMBNAIL_HEIGHT - 2 * margin;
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
	DDrvAtom *thumbnail = new DDrvAtom[THUMBNAIL_PIXELS];
	if (!thumbnail)
		return;
	ComposeThumbnail(thumbnail, *m_picture, m_framed);
	MsFile file(MS_FILE_MODE);
	MsFileInfo current;
	if (ReadFileInfo(file, m_file.id, MS_OPEN_WRITE, current) && IsSameFile(current, m_file))
		file.Write(thumbnail, THUMBNAIL_OFFSET, THUMBNAIL_PIXELS * sizeof(DDrvAtom));
	file.Close();
	delete[] thumbnail;
}
