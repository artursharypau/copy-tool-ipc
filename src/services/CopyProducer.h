#ifndef COPY_PRODUCER_H
#define COPY_PRODUCER_H

#include <string>

#include "../models/SharedSyncData.h"
#include "../utils/BufferPool.h"

class CopyProducer
{
public:
    CopyProducer(SharedSyncData* sync_data, BufferPool* buffer_pool) noexcept;

    void produce(const std::string& src);

private:
    void internal_produce(const std::string& src, std::ifstream& file);
    bool wait_for_capacity();
    bool produce_buffer(const std::string& src, std::ifstream& file);
    void mark_as_produced();

    SharedSyncData* _sync_data;
    BufferPool* _buffer_pool;
};

#endif