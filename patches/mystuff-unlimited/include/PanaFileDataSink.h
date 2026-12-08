#pragma once
#include <Auxiliary/DataSink.hpp>
#include <MsFile.h>
#include <MsFileHeader.h>

class PanaFileDataSink : public DataSink, public MsFile {
	public:
#if MS_HAS_SINK_CONTENT_INFO
		static PanaFileDataSink *CreateInstance(const WCHAR *name, UINT32 size, UINT8 drm, INT client,
			UINT16 content, const UINT8 *digest, UINT32 trailer_size);
#else
		static PanaFileDataSink *CreateInstance(const WCHAR *name, UINT32 size, UINT8 drm, INT client);
#endif
#if MS_HAS_STREAMING_SINK
		static PanaFileDataSink *CreateStreamingInstance(const WCHAR *name, UINT8 drm, INT client, UINT16 content);
#endif

		virtual BOOLEAN Close();
		virtual UINT32 Write(const void HUGE *buf, UINT32 nbytes);
		virtual BOOLEAN DeleteFile();
#if MS_HAS_SINK_CONTENT_INFO
		virtual BOOLEAN RegisterFile(UINT16 folder, UINT8 drm, UINT32 trailer_size);
#else
		virtual BOOLEAN RegisterFile(UINT16 folder, UINT8 drm);
#endif
#if MS_HAS_REGISTER_FILE_UNLOCKED
		virtual BOOLEAN RegisterFileUnlocked(UINT16 folder, UINT8 drm, UINT32 trailer_size);
#endif
		virtual BOOLEAN CommitFile(UINT32 size, UINT32 trailer_size);
		virtual void ReleaseInstance();

	private:
		UINT8 m_pad_after_file[0xc];

	public:
		MsFileHeader m_header;
};

static_assert(__builtin_offsetof(PanaFileDataSink, m_header) == ((0x8 + MS_FILE_DATA_END + 0xc + 3) & ~3),
	"PanaFileDataSink layout");
