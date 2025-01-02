#include "CopyProducer.h"

#include <cstdio>
#include <fstream>
#include <functional>
#include <iostream>
#include <thread>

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

    std::thread cancellation_handler(&CopyProducer::run_cancellation_handler, this);
    std::thread producer(&CopyProducer::internal_produce, this, std::cref(src), std::ref(file));

    cancellation_handler.join();
    producer.join();

    mark_as_produced();
}

void CopyProducer::run_cancellation_handler()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(5000));

    {
        scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
        _is_cancelled = !_sync_data->is_consumer_created;
    }

    _sync_data->condition_var.notify_one();
}

void CopyProducer::internal_produce(const std::string& src, std::ifstream& file)
{
    while (true)
    {
        wait_for_capacity();

        if (_is_cancelled)
        {
            _logger.info("Producer is cancelled due to timeout");
            break;
        }

        if (!produce_buffer(file))
        {
            break;
        }
    }
}

void CopyProducer::wait_for_capacity()
{
    scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
    _sync_data->condition_var.wait(lock, [this]
                                   { return !_buffer_pool->is_full() || _is_cancelled; });
}

bool CopyProducer::produce_buffer(std::ifstream& file)
{
    Buffer& buffer = _buffer_pool->acquire_for_produce();
    file.read(buffer.content.data(), buffer.capacity);
    buffer.size = file.gcount();

    if (file.fail() && file.bad())
    {
        _logger.error("Error while reading file");

        return false;
    }

    if (buffer.size == 0)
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
