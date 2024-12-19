#ifndef COPY_CONSUMER_H
#define COPY_CONSUMER_H

#include <string>

#include "../models/SharedSyncData.h"
#include "../utils/BufferPool.h"
#include "SharedMemoryManager.h"

class CopyConsumer
{
public:
    CopyConsumer(SharedMemoryManager& memory_manager);

    void consume(const std::string& src);

private:
    void init();
    void wait_for_filling();

    SharedMemoryManager& _memory_manager;
    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
};

#endif