#ifndef COPY_CONSUMER_H
#define COPY_CONSUMER_H

#include <string>

#include "../models/SharedSyncData.h"
#include "../utils/BufferPool.h"
#include "../utils/Logger.h"

class CopyConsumer
{
public:
    CopyConsumer(Logger& logger, SharedSyncData* sync_data, BufferPool* buffer_pool);

    void consume(const std::string& src);
    bool is_successful() const
    {
        return !_is_cancelled;
    }

private:
    void internal_consume(const std::string& src, std::ofstream& file);
    bool wait_for_filling();
    bool should_stop_consuming() const;
    bool consume_buffer(std::ofstream& file);

    Logger& _logger;
    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
    bool _is_cancelled;
};

#endif