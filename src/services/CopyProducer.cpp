#include "CopyProducer.h"

#include <cstdio>
#include <fstream>
#include <functional>
#include <iostream>
#include <thread>

using namespace boost::interprocess;

CopyProducer::CopyProducer(SharedMemoryManager& memory_manager)
    : _memory_manager(memory_manager), _sync_data(nullptr), _buffer_pool(nullptr), _should_cancel(false)
{
}

CopyProducer::~CopyProducer()
{
    if (!_should_cancel && _sync_data && _sync_data->is_produced)
    {
        _memory_manager.supress_release();
    }
    else
    {
        _memory_manager.release();
    }
}

void CopyProducer::produce(const std::string& src)
{
    if (!init())
    {
        return;
    }

    std::ifstream file(src, std::ios::binary);
    if (!file)
    {
        std::cout << "Unable to open file: " << src << std::endl;

        return;
    }

    std::thread cancellation_handler(&CopyProducer::run_cancellation_handler, this);
    std::thread producer(&CopyProducer::internal_produce, this, std::cref(src), std::ref(file));

    cancellation_handler.join();
    producer.join();

    mark_as_produced();
}

bool CopyProducer::init()
{
    if (!_memory_manager.create())
    {
        std::cout << "Unable to initialize producer" << std::endl;

        return false;
    }

    try
    {
        _sync_data = _memory_manager.construct<SharedSyncData>("CopyToolIpc_SharedSyncData");
        _buffer_pool = _memory_manager.construct<BufferPool>("CopyToolIpc_BufferPool", 32, 1024, _memory_manager.get_segment_manager());

        return true;
    }
    catch (std::runtime_error& ex)
    {
        std::cout << "Unable to initialize producer: " << ex.what() << std::endl;
    }

    return false;
}

void CopyProducer::run_cancellation_handler()
{
    std::this_thread::sleep_for(std::chrono::milliseconds(5000));

    {
        scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
        _should_cancel = !_sync_data->is_consumer_created;
    }

    _sync_data->condition_var.notify_one();
}

void CopyProducer::internal_produce(const std::string& src, std::ifstream& file)
{
    while (true)
    {
        wait_for_capacity();

        if (_should_cancel)
        {
            std::cout << "Producer is cancelled due to timeout" << std::endl;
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
                                   { return !_buffer_pool->is_full() || _should_cancel; });
}

bool CopyProducer::produce_buffer(std::ifstream& file)
{
    Buffer& buffer = _buffer_pool->acquire_for_produce();
    file.read(buffer.content.data(), buffer.capacity);
    buffer.size = file.gcount();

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
