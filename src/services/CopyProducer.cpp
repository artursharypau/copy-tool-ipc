#include "CopyProducer.h"

#include <chrono>
#include <cstdio>
#include <fstream>
#include <iostream>

using namespace boost::interprocess;

CopyProducer::CopyProducer(Logger& logger, SharedSyncData* sync_data, BufferPool* buffer_pool)
    : _logger(logger), _sync_data(sync_data), _buffer_pool(buffer_pool), _is_cancelled(false)
{
}

void CopyProducer::produce(const std::string& src)
{
    std::ifstream file(src, std::ios::binary);
    if (!file)
    {
        _logger.error("Unable to open file: " + src);

        return;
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
            _is_cancelled = true;
            _logger.info("Producer is cancelled due to timeout");

            break;
        }

        if (!produce_buffer(file))
        {
            break;
        }
    }
}

bool CopyProducer::wait_for_capacity()
{
    scoped_lock<interprocess_mutex> lock(_sync_data->mutex);

    return _sync_data->condition_var.wait_for(lock, std::chrono::milliseconds(5000), [this]
                                              { return !_buffer_pool->is_full(); });
}

bool CopyProducer::produce_buffer(std::ifstream& file)
{
    Buffer& buffer = _buffer_pool->acquire_for_produce();
    file.read(buffer.content.data(), buffer.capacity);
    buffer.size = file.gcount();

    if (file.eof())
    {
        return false;
    }
    else if (file.fail())
    {
        _logger.error("Error while reading file");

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
