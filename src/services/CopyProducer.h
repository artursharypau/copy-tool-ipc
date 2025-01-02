#ifndef COPY_PRODUCER_H
#define COPY_PRODUCER_H

#include <string>

#include "../models/SharedSyncData.h"
#include "../utils/BufferPool.h"
#include "../utils/Logger.h"
#include "SharedMemoryManager.h"

class CopyProducer
{
public:
    explicit CopyProducer(SharedMemoryManager& memory_manager, Logger& logger);
    ~CopyProducer();

    void produce(const std::string& src);

private:
    bool init();
    void run_cancellation_handler();
    void internal_produce(const std::string& src, std::ifstream& file);
    void wait_for_capacity();
    bool produce_buffer(std::ifstream& file);
    void mark_as_produced();

    SharedMemoryManager& _memory_manager;
    Logger& _logger;
    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
    bool _should_cancel;
};

#endif