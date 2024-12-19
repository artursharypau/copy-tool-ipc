#include "CopyConsumer.h"

#include <fstream>
#include <iostream>

using namespace boost::interprocess;

CopyConsumer::CopyConsumer(SharedMemoryManager& memory_manager)
    : _memory_manager(memory_manager), _sync_data(nullptr), _buffer_pool(nullptr)
{
}

CopyConsumer::~CopyConsumer()
{
    _memory_manager.release();
}

void CopyConsumer::consume(const std::string& dest)
{
    if (!init())
    {
        std::cout << "Unable to initialize consumer" << std::endl;

        return;
    }

    std::ofstream file(dest, std::ios::binary);
    if (!file)
    {
        std::cout << "Unable to open file: " << dest << std::endl;

        return;
    }

    internal_consume(dest, file);
}

bool CopyConsumer::init()
{
    bool result = false;

    if (_memory_manager.open())
    {
        _sync_data = _memory_manager.find<SharedSyncData>("CopyToolIpc_SharedData");
        _buffer_pool = _memory_manager.find<BufferPool>("CopyToolIpc_BufferPool");

        result = _sync_data && _buffer_pool;
    }

    return result;
}

void CopyConsumer::internal_consume(const std::string& src, std::ofstream& file)
{
    while (true)
    {
        wait_for_filling();

        if (_sync_data->is_produced && _buffer_pool->is_empty())
        {
            break;
        }

        Buffer& buffer = _buffer_pool->acquire_for_consume();
        file.write(buffer.content.data(), buffer.size);

        {
            scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
            _buffer_pool->release_after_consume();
        }

        _sync_data->condition_var.notify_one();
    }
}

void CopyConsumer::wait_for_filling()
{
    scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
    _sync_data->condition_var.wait(lock, [this]
                                   { return !_buffer_pool->is_empty() || _sync_data->is_produced; });
}
