#pragma once
#include <Auxiliary/DataSink.hpp>
#if defined(PANASONIC_VS7VQ21A)
#include <MsFile.h>
#include <MsFileHeader.h>
#endif

#if defined(PANASONIC_VS7VQ21A)
class PanaFileDataSink : public DataSink, public MsFile {
#else
class PanaFileDataSink : public DataSink {
#endif
	public:
#if defined(PANASONIC_VS7VQ21A)
		static PanaFileDataSink *CreateInstance(const WCHAR *name, UINT32 size, UINT8 drm, INT client);
#else
		static PanaFileDataSink *CreateInstance(const WCHAR *name, UINT32 size, UINT8 drm, INT client,
			UINT16 content, const UINT8 *digest, UINT32 trailer_size);
		static PanaFileDataSink *CreateStreamingInstance(const WCHAR *name, UINT8 drm, INT client, UINT16 content);
#endif

		virtual BOOLEAN Close();
		virtual UINT32 Write(const void HUGE *buf, UINT32 nbytes);
		virtual BOOLEAN DeleteFile();
#if defined(PANASONIC_VS7VQ21A)
		virtual BOOLEAN RegisterFile(UINT16 folder, UINT8 drm);
#else
		virtual BOOLEAN RegisterFile(UINT16 folder, UINT8 drm, UINT32 trailer_size);
		virtual BOOLEAN RegisterFileUnlocked(UINT16 folder, UINT8 drm, UINT32 trailer_size);
#endif
		virtual BOOLEAN CommitFile(UINT32 size, UINT32 trailer_size);
		virtual void ReleaseInstance();

#if defined(PANASONIC_VS7VQ21A)
	private:
		UINT8 m_pad_9e[0xac - 0x9e];

	public:
		MsFileHeader m_header;
#endif
};

#if defined(PANASONIC_VS7VQ21A)
static_assert(__builtin_offsetof(PanaFileDataSink, m_header) == 0xac, "PanaFileDataSink layout");
static_assert(sizeof(PanaFileDataSink) == 0x114, "PanaFileDataSink size");
#else
static_assert(sizeof(PanaFileDataSink) == sizeof(DataSink), "PanaFileDataSink declares no members");
#endif
