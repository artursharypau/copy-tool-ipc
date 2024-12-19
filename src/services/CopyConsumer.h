#ifndef COPY_CONSUMER_H
#define COPY_CONSUMER_H

#include <string>

#include "../models/SharedSyncData.h"
#include "../utils/BufferPool.h"
#include "SharedMemoryManager.h"

class CopyConsumer
{
public:
    explicit CopyConsumer(SharedMemoryManager& memory_manager);
    ~CopyConsumer();

    void consume(const std::string& src);

private:
    bool init();
    void internal_consume(const std::string& src, std::ofstream& file);
    void wait_for_filling();

    SharedMemoryManager& _memory_manager;
    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
};

#endif