#ifndef COPY_PRODUCER_H
#define COPY_PRODUCER_H

#include <string>

#include "../models/SharedSyncData.h"
#include "../utils/BufferPool.h"
#include "../utils/Logger.h"

class CopyProducer
{
public:
    CopyProducer(Logger& logger, SharedSyncData* sync_data, BufferPool* buffer_pool);

    void produce(const std::string& src);
    bool is_successful() const
    {
        return !_is_cancelled && _sync_data->is_produced;
    }

private:
    void run_cancellation_handler();
    void internal_produce(const std::string& src, std::ifstream& file);
    void wait_for_capacity();
    bool produce_buffer(std::ifstream& file);
    void mark_as_produced();

    Logger& _logger;
    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
    bool _is_cancelled;
};

#endif