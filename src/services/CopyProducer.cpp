#include "CopyProducer.h"

#include <cstdio>
#include <fstream>
#include <iostream>

using namespace boost::interprocess;

CopyProducer::CopyProducer(SharedMemoryManager& memory_manager)
    : _memory_manager(memory_manager), _sync_data(nullptr), _buffer_pool(nullptr)
{
}

CopyProducer::~CopyProducer()
{
    if (_sync_data->is_produced)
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
        std::cout << "Unable to initialize producer" << std::endl;

        return;
    }

    std::ifstream file(src, std::ios::binary);
    if (!file)
    {
        std::cout << "Unable to open file: " << src << std::endl;

        return;
    }

    internal_produce(src, file);
}

void CopyProducer::internal_produce(const std::string& src, std::ifstream& file)
{
    while (true)
    {
        wait_for_capacity();

        Buffer& buffer = _buffer_pool->acquire_for_produce();
        file.read(buffer.content.data(), buffer.capacity);
        buffer.size = file.gcount();

        if (buffer.size == 0)
        {
            break;
        }

        {
            scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
            _buffer_pool->release_after_produce();
        }

        _sync_data->condition_var.notify_one();
    }

    {
        scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
        _sync_data->is_produced = true;
    }

    _sync_data->condition_var.notify_one();
}

bool CopyProducer::init()
{
    bool result = false;

    if (_memory_manager.create())
    {
        _sync_data = _memory_manager.construct<SharedSyncData>("CopyToolIpc_SharedData");
        _buffer_pool = _memory_manager.construct<BufferPool>("CopyToolIpc_BufferPool", 32, 1024, _memory_manager.get_segment_manager());

        result = _sync_data && _buffer_pool;
    }

    return result;
}

void CopyProducer::wait_for_capacity()
{
    scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
    _sync_data->condition_var.wait(lock, [this]
                                   { return !_buffer_pool->is_full(); });
}
