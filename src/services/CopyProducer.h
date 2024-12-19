#ifndef COPY_PRODUCER_H
#define COPY_PRODUCER_H

#include <string>

#include "../models/SharedSyncData.h"
#include "../utils/BufferPool.h"
#include "SharedMemoryManager.h"

class CopyProducer
{
public:
    explicit CopyProducer(SharedMemoryManager& memory_manager);

    void produce(const std::string& src);

private:
    void init();
    void wait_for_capacity();

    SharedMemoryManager& _memory_manager;
    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
};

#endif