#pragma once
#include <Afs/Rfs/File.hpp>
#include "PfeNode.h"

class BinData;

class PfeFile : public File {
	public:
		PfeFile(const Pathname &pathname, const PfeNode &node);
		virtual ~PfeFile();

		virtual BOOLEAN Open(OpenMode open_mode);
		virtual BOOLEAN OpenStreaming(OpenMode open_mode) { return Open(open_mode); }
		virtual BOOLEAN IsOpen() const { return m_data != nullptr; }
		virtual BOOLEAN Close();
		virtual BOOLEAN Create(UINT32) { return Fail(AccessDeniedError); }
		virtual BOOLEAN CreateStreaming() { return Fail(AccessDeniedError); }
		virtual BOOLEAN CreateDir();
		virtual BOOLEAN Delete();
		virtual BOOLEAN Rename(const WString &) { return Fail(AccessDeniedError); }
		virtual BOOLEAN SetReadOnly(BOOLEAN) { return Fail(AccessDeniedError); }
		virtual BOOLEAN IsReadOnly() const { return TRUE; }
		virtual BOOLEAN SetHidden(BOOLEAN) { return Fail(AccessDeniedError); }
		virtual BOOLEAN IsHidden() const { return FALSE; }
		virtual BOOLEAN SetArchive(BOOLEAN) { return Fail(AccessDeniedError); }
		virtual BOOLEAN IsArchive() const { return FALSE; }
		virtual BOOLEAN GetSize(UINT32 &size) const;
		virtual BOOLEAN GetCreationDate(Date &) const { return Fail(OperationNotAllowedError); }
		virtual BOOLEAN GetModificationDate(Date &) const { return Fail(OperationNotAllowedError); }
		virtual const WString &GetStorageDeviceId() const { return GetPath().GetStorageDeviceId(); }

	protected:
		virtual BOOLEAN DoRead(void *buffer, UINT32 offset, UINT32 count);
		virtual BOOLEAN DoRead(void *buffer, UINT32 offset, UINT32 max_count, UINT32 &bytes_read);
		virtual BOOLEAN DoWrite(const void *, UINT32, UINT32) { return Fail(AccessDeniedError); }
		virtual BOOLEAN DoReadStreaming(void *buffer, UINT32 count, UINT32 &bytes_read);
		virtual BOOLEAN DoReadStreamingAsync(void *, UINT32, StreamingCallback) { return Fail(OperationNotAllowedError); }
		virtual BOOLEAN DoWriteStreaming(const void *, UINT32) { return Fail(AccessDeniedError); }
		virtual BOOLEAN DoWriteStreamingAsync(const void *, UINT32, StreamingCallback) { return Fail(AccessDeniedError); }
		virtual FileState &MyState() { return m_state; }
		virtual const FileState &MyState() const { return m_state; }

	private:
		BOOLEAN Fail(Error error) const;

		FileState m_state;
		PfeNode m_node;
		BinData *m_data;
		uint32_t m_size;
};
