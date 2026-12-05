#pragma once
#include <Kernel/Threadlet.hpp>
#include <MsFileInfo.h>

class BinData;
class Bitmap;
class ExecutionContext;
class Image;

class PfeThumbnailThreadlet : public Threadlet {
	public:
		static PfeThumbnailThreadlet *Create(UINT16 id);

		virtual ~PfeThumbnailThreadlet();
		virtual INT Fn();
		virtual void OnEndOfExecute();

	private:
		PfeThumbnailThreadlet(const MsFileInfo &file, bool framed, BinData *data);

		static void Save(void *threadlet);
		bool Decode();
		void ReleaseData();
		void Write() const;

		ExecutionContext *m_owner;
		MsFileInfo m_file;
		bool m_framed;
		bool m_decoded;
		BinData *m_data;
		Image *m_image;
		Bitmap *m_picture;
};
