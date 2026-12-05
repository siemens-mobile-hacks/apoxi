#pragma once
#include <Auxiliary/BinData.hpp>
#include <Afs/Rfs/File.hpp>

#if APOXI_NO_RFS_DATA_ADAPTERS
class FsFileBinData : public BinData {
	public:
		static BinData *CreateInstance(const FilePtr &file);

		virtual BOOLEAN Read(UINT32 idx, UINT8 &val) const;
		virtual UINT32 Read(UINT32 idx, void *buf, UINT32 byte_count) const;
		virtual UINT32 GetLength() const { return m_length; }

	protected:
		virtual ~FsFileBinData();

	private:
		struct ReadAhead {
			FsFileBinData *owner;
			uint32_t refs;
			uint8_t *buffer;
			uint32_t offset;
			uint32_t size;
			uint32_t wanted;
		};

		FsFileBinData(const FilePtr &file, uint32_t length, ReadAhead *ahead);

		static void OnReadAheadMsg(void *ahead_ptr);
		static void Release(ReadAhead *ahead);
		void PostReadAhead(uint32_t offset, uint32_t size) const;

		FilePtr m_file;
		uint32_t m_length;
		ReadAhead *m_ahead;
};
#endif
