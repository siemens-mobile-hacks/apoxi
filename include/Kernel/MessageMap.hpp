/*  ------------------------------------------------------------------------
    Copyright (C) COMNEON Software GmbH&  Co. OHG. All rights reserved.
    ------------------------------------------------------------------------
    This document contains proprietary information belonging to COMNEON.
    Passing on and copying of this document, use and communication of its
    contents is not permitted without prior written authorisation.
    ------------------------------------------------------------------------ */

#if !defined(Apoxi_MessageMap_hpp)
#define Apoxi_MessageMap_hpp

#include <Kernel/System.hpp>
#include <Kernel/MsgTypes.hpp>
#include <Kernel/Application.hpp>

template<class T> struct MessageMap {
    MsgId msg_id;
    BOOLEAN (T::*func)(const Message &msg);
};

class AbstractMessageMapContainer {
    public:
        virtual void Register() const = 0;
        virtual void Unregister() const = 0;
        virtual BOOLEAN Execute(const Message &msg) const = 0;
};

template<class T> class MessageMapContainer : public AbstractMessageMapContainer {
    public:
#if APOXI_HAS_MESSAGE_MAP_CONTEXT
        MessageMapContainer(T *dispatcher = 0, const MessageMap<T> *msg_map = 0, ExecutionContext *context = 0) :
            m_dispatcher(dispatcher), m_context(context), m_msg_map(msg_map) { }

        virtual void Init(T *dispatcher, const MessageMap<T> *msg_map, ExecutionContext *context = 0) {
            m_dispatcher = dispatcher;
            m_context = context;
            m_msg_map = msg_map;
        }
#else
        MessageMapContainer(T *dispatcher = 0, const MessageMap<T> *msg_map = 0) :
            m_dispatcher(dispatcher), m_msg_map(msg_map) { }

        virtual void Init(T *dispatcher, const MessageMap<T> *msg_map) {
            m_dispatcher = dispatcher;
            m_msg_map = msg_map;
        }
#endif
        
        virtual void Register() const
        {
            ASSERT_ALWAYS(m_dispatcher != 0 && m_msg_map != 0);

            INT i = 0;
#if APOXI_HAS_MESSAGE_MAP_CONTEXT
            if (m_context == 0)
                m_context = &ExecutionContext::GetCurrentContext();
            ExecutionContext* app = m_context;
#else
            Application* app = System::GetActiveApplication();
#endif

            while (m_msg_map[i].msg_id != NoMessage::ID) {
                ASSERT_DEBUG(m_msg_map[i].func != 0);
                app->RegisterMessage(m_msg_map[i].msg_id);
                i++;
            }
        }

        virtual void Unregister() const
        {
            ASSERT_ALWAYS(m_dispatcher != 0 && m_msg_map != 0);

            INT i = 0;
#if APOXI_HAS_MESSAGE_MAP_CONTEXT
            if (m_context == 0)
                m_context = &ExecutionContext::GetCurrentContext();
            ExecutionContext* app = m_context;
#else
            Application* app = System::GetActiveApplication();
#endif

            while (m_msg_map[i].msg_id != NoMessage::ID) {
                ASSERT_DEBUG(m_msg_map[i].func != 0);
                app->UnregisterMessage(m_msg_map[i].msg_id);
                i++;
            }
        }
    
        virtual BOOLEAN Execute(const Message& msg) const
        {
            ASSERT_ALWAYS(m_dispatcher != 0 && m_msg_map != 0);

            INT i = 0;
            while (m_msg_map[i].msg_id != NoMessage::ID) {
                ASSERT_DEBUG(m_msg_map[i].func != 0);
                if (m_msg_map[i].msg_id == msg.Id())
                    return (m_dispatcher->*(m_msg_map[i].func))(msg);
                i++;
            }

            return FALSE;
        }

    private:
        T *m_dispatcher;
#if APOXI_HAS_MESSAGE_MAP_CONTEXT
        mutable ExecutionContext* m_context;
#endif
        const MessageMap<T>* m_msg_map;
};

#endif  // Apoxi_MessageMap_hpp


