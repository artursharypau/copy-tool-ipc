#ifndef COPY_CONSUMER_H
#define COPY_CONSUMER_H

#include <string>

#include "../models/SharedSyncData.h"
#include "../utils/BufferPool.h"
#include "LogService.h"
#include "SharedMemoryManager.h"

class CopyConsumer
{
public:
    explicit CopyConsumer(SharedMemoryManager& memory_manager, LogService& log_service);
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
    LogService& _log_service;
    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
};

#endif