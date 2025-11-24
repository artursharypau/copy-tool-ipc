#ifndef COPY_CONSUMER_H
#define COPY_CONSUMER_H

#include <string>

#include "../models/SharedSyncData.h"
#include "../utils/BufferPool.h"

class CopyConsumer
{
public:
    CopyConsumer(SharedSyncData* sync_data, BufferPool* buffer_pool) noexcept;

    void consume(const std::string& src);

private:
    void internal_consume(const std::string& src, std::ofstream& file);
    bool wait_for_filling(boost::interprocess::scoped_lock<boost::interprocess::interprocess_mutex>& lock);
    bool should_stop_consuming() const;
    void consume_buffer(const std::string& src, std::ofstream& file);

    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
};

#endif