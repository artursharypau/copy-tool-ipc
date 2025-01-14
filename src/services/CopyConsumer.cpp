#include "CopyConsumer.h"

#include <chrono>
#include <fstream>
#include <iostream>

using namespace boost::interprocess;

CopyConsumer::CopyConsumer(SharedSyncData* sync_data, BufferPool* buffer_pool) noexcept
    : _sync_data(sync_data), _buffer_pool(buffer_pool)
{
    _sync_data->is_consumer_created = true;
}

void CopyConsumer::consume(const std::string& dest)
{
    std::ofstream file(dest, std::ios::binary);
    if (!file)
    {
        throw std::runtime_error("Unable to open file: " + dest);
    }

    internal_consume(dest, file);
}

void CopyConsumer::internal_consume(const std::string& src, std::ofstream& file)
{
    while (true)
    {
        {
            scoped_lock<interprocess_mutex> lock(_sync_data->mutex);

            if (!wait_for_filling(lock))
            {
                throw std::runtime_error("Consumer is cancelled due to timeout");
            }

            if (should_stop_consuming())
            {
                break;
            }
        }

        consume_buffer(src, file);
    }
}

bool CopyConsumer::wait_for_filling(scoped_lock<interprocess_mutex>& lock)
{
    return _sync_data->condition_var.wait_for(lock, std::chrono::milliseconds(30000), [this]
                                              { return !_buffer_pool->is_empty() || _sync_data->is_produced; });
}

bool CopyConsumer::should_stop_consuming() const
{
    return _sync_data->is_produced && _buffer_pool->is_empty();
}

void CopyConsumer::consume_buffer(const std::string& src, std::ofstream& file)
{
    Buffer& buffer = _buffer_pool->acquire_for_consume();
    file.write(buffer.get_data(), buffer.get_size());

    if (file.fail())
    {
        throw std::runtime_error("Error while writing to file");
    }

    {
        scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
        _buffer_pool->release_after_consume();
    }

    _sync_data->condition_var.notify_one();
}
