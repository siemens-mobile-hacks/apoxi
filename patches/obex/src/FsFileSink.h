#pragma once
#include <Auxiliary/DataSink.hpp>
#include <Afs/Rfs/File.hpp>
#include <Kernel/MsgTypes.hpp>

#if APOXI_NO_RFS_DATA_ADAPTERS
class FsFileSink : public DataSink {
	public:
		FsFileSink(const FilePtr &file, ExecutionContext *context, ContextExecuteMsg::CallbackFn flush, void *flush_arg);
		virtual ~FsFileSink();

		virtual BOOLEAN Open();
		virtual BOOLEAN Close();
		virtual BOOLEAN IsOpen() const;
		virtual UINT32 Write(const void *buf, UINT32 nbytes);
		virtual UINT32 Write(UINT32 offset, const void *buf, UINT32 nbytes);
		virtual BOOLEAN GetSize(UINT32 &size) const;

		bool FlushPending();

	private:
		bool FlushActive();
		void QueueActive();

		FilePtr m_file;
		ExecutionContext *m_context;
		ContextExecuteMsg::CallbackFn m_flush;
		void *m_flush_arg;
		uint32_t m_size;
		uint8_t *m_buffers[2];
		uint8_t *m_active;
		uint32_t m_buffered;
		uint8_t *m_pending;
		uint32_t m_pending_offset;
		bool m_failed;
};
#endif
