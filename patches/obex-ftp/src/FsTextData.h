#pragma once
#include <Auxiliary/BinData.hpp>

class String;

class FsTextData : public BinData {
	public:
		static BinData *CreateInstance(const String &text);

		virtual BOOLEAN Read(UINT32 idx, UINT8 &val) const;
		virtual UINT32 Read(UINT32 idx, void *buf, UINT32 byte_count) const;
		virtual UINT32 GetLength() const { return m_length; }

	protected:
		virtual ~FsTextData();

	private:
		FsTextData(uint8_t *data, uint32_t length);

		uint8_t *m_data;
		uint32_t m_length;
};
