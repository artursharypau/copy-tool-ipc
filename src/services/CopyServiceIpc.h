#ifndef COPY_SERVICE_IPC_H
#define COPY_SERVICE_IPC_H

#include "../utils/SharedMemorySnapshot.h"

class CopyServiceIpc
{
public:
    explicit CopyServiceIpc(SharedMemorySnapshot& memory_snapshot);

    void copy(const std::string& src, const std::string& dest);

private:
    void produce(const std::string& src);
    void consume(const std::string& dest);

    inline void wait_for_capacity();
    inline void wait_for_filling();

    SharedData* _sharedData;
    BufferPool* _buffer_pool;
};

#endif
