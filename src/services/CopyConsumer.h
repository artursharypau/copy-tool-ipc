#ifndef COPY_CONSUMER_H
#define COPY_CONSUMER_H

#include <string>

#include "../models/SharedSyncData.h"
#include "../utils/BufferPool.h"
#include "../utils/Logger.h"
#include "SharedMemoryManager.h"

class CopyConsumer
{
public:
    explicit CopyConsumer(SharedMemoryManager& memory_manager, Logger& logger);
    ~CopyConsumer();

    void consume(const std::string& src);

private:
    bool init();
    void mark_as_created();
    void internal_consume(const std::string& src, std::ofstream& file);
    void wait_for_filling();
    bool should_stop_consuming() const;
    void consume_buffer(std::ofstream& file);

    SharedMemoryManager& _memory_manager;
    Logger& _logger;
    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
};

#endif