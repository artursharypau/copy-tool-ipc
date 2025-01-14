#include "CopyProducer.h"

#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>

using namespace boost::interprocess;

CopyProducer::CopyProducer(SharedSyncData* sync_data, BufferPool* buffer_pool) noexcept
    : _sync_data(sync_data), _buffer_pool(buffer_pool)
{
}

void CopyProducer::produce(const std::string& src)
{
    std::ifstream file(src, std::ios::binary);
    if (!file)
    {
        throw std::runtime_error("Unable to open file: " + src);
    }

    internal_produce(src, file);
    mark_as_produced();
}

void CopyProducer::internal_produce(const std::string& src, std::ifstream& file)
{
    while (true)
    {
        if (!wait_for_capacity())
        {
            throw std::runtime_error("Producer is cancelled due to timeout");
        }

        if (!produce_buffer(src, file))
        {
            break;
        }
    }
}

bool CopyProducer::wait_for_capacity()
{
    scoped_lock<interprocess_mutex> lock(_sync_data->mutex);

    return _sync_data->condition_var.wait_for(lock, std::chrono::milliseconds(30000), [this]
                                              { return !_buffer_pool->is_full(); });
}

bool CopyProducer::produce_buffer(const std::string& src, std::ifstream& file)
{
    Buffer& buffer = _buffer_pool->acquire_for_produce();
    file.read(buffer.get_data(), buffer.get_capacity());
    buffer.set_size(file.gcount());

    if (file.fail() && !file.eof())
    {
        throw std::runtime_error("Error while reading file: " + src);
    }

    if (buffer.get_size() == 0)
    {
        return false;
    }

    {
        scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
        _buffer_pool->release_after_produce();
    }

    _sync_data->condition_var.notify_one();

    return true;
}

void CopyProducer::mark_as_produced()
{
    {
        scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
        _sync_data->is_produced = true;
    }

    _sync_data->condition_var.notify_one();
}
