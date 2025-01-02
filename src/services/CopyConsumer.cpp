#include "CopyConsumer.h"

#include <chrono>
#include <fstream>
#include <iostream>

using namespace boost::interprocess;

CopyConsumer::CopyConsumer(Logger& logger, SharedSyncData* sync_data, BufferPool* buffer_pool)
    : _logger(logger), _sync_data(sync_data), _buffer_pool(buffer_pool)
{
}

void CopyConsumer::consume(const std::string& dest)
{
    std::ofstream file(dest, std::ios::binary);
    if (!file)
    {
        _logger.error("Unable to open file: " + dest);

        return;
    }

    internal_consume(dest, file);
}

void CopyConsumer::internal_consume(const std::string& src, std::ofstream& file)
{
    while (true)
    {
        if (!wait_for_filling())
        {
            _is_cancelled = true;
            _logger.info("Consumer is cancelled due to timeout");

            break;
        }

        if (should_stop_consuming())
        {
            break;
        }

        if (!consume_buffer(file))
        {
            break;
        }
    }
}

bool CopyConsumer::wait_for_filling()
{
    scoped_lock<interprocess_mutex> lock(_sync_data->mutex);

    return _sync_data->condition_var.wait_for(lock, std::chrono::milliseconds(5000), [this]
                                              { return !_buffer_pool->is_empty() || _sync_data->is_produced; });
}

bool CopyConsumer::should_stop_consuming() const
{
    return _sync_data->is_produced && _buffer_pool->is_empty();
}

bool CopyConsumer::consume_buffer(std::ofstream& file)
{
    Buffer& buffer = _buffer_pool->acquire_for_consume();
    file.write(buffer.content.data(), buffer.size);

    if (file.fail())
    {
        _logger.error("Error while writing to file");

        return false;
    }

    {
        scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
        _buffer_pool->release_after_consume();
    }

    _sync_data->condition_var.notify_one();

    return true;
}
