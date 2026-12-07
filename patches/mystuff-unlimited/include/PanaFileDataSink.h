#pragma once
#include <Auxiliary/DataSink.hpp>

class PanaFileDataSink : public DataSink {
	public:
#if defined(PANASONIC_VS7VQ21A)
		static PanaFileDataSink *CreateInstance(const WCHAR *name, UINT32 size, UINT8 drm, INT client);
#else
		static PanaFileDataSink *CreateInstance(const WCHAR *name, UINT32 size, UINT8 drm, INT client,
			UINT16 content, const UINT8 *digest, UINT32 trailer_size);
		static PanaFileDataSink *CreateStreamingInstance(const WCHAR *name, UINT8 drm, INT client, UINT16 content);
#endif

		virtual BOOLEAN DeleteFile();
#if defined(PANASONIC_VS7VQ21A)
		virtual BOOLEAN RegisterFile(UINT16 folder, UINT8 drm);
#else
		virtual BOOLEAN RegisterFile(UINT16 folder, UINT8 drm, UINT32 trailer_size);
		virtual BOOLEAN RegisterFileUnlocked(UINT16 folder, UINT8 drm, UINT32 trailer_size);
#endif
		virtual BOOLEAN CommitFile(UINT32 size, UINT32 trailer_size);
		virtual void ReleaseInstance();
};

static_assert(sizeof(PanaFileDataSink) == sizeof(DataSink), "PanaFileDataSink declares no members");
