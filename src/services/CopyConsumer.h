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

private:
    void mark_as_created();
    void internal_consume(const std::string& src, std::ofstream& file);
    void wait_for_filling();
    bool should_stop_consuming() const;
    bool consume_buffer(std::ofstream& file);

    Logger& _logger;
    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
};

#endif