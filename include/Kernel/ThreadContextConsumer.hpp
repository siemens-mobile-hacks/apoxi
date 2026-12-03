#if !defined(Apoxi_ThreadContextConsumer_hpp)
#define Apoxi_ThreadContextConsumer_hpp

#include <Auxiliary/Linkable.hpp>

class ThreadContextConsumer : public Linkable<ThreadContextConsumer> {
    public:
        ThreadContextConsumer();
        virtual ~ThreadContextConsumer();

    private:
        BOOLEAN m_pending;
};

#endif  // Apoxi_ThreadContextConsumer_hpp
