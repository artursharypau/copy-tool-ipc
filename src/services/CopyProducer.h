#ifndef COPY_PRODUCER_H
#define COPY_PRODUCER_H

#include <string>

#include "../models/SharedSyncData.h"
#include "../utils/BufferPool.h"
#include "LogService.h"
#include "SharedMemoryManager.h"

class CopyProducer
{
public:
    explicit CopyProducer(SharedMemoryManager& memory_manager, LogService& log_service);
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
    LogService& _log_service;
    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
    bool _should_cancel;
};

#endif