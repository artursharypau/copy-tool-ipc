#include "CopyConsumer.h"

#include <fstream>

using namespace boost::interprocess;

CopyConsumer::CopyConsumer(SharedMemoryManager& memory_manager)
    : _memory_manager(memory_manager), _sync_data(nullptr), _buffer_pool(nullptr)
{
}

void CopyConsumer::consume(const std::string& dest)
{
    init();
    std::ofstream file(dest, std::ios::binary);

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

void CopyConsumer::init()
{
    _memory_manager.open();

    _sync_data = _memory_manager.find<SharedSyncData>("CopyToolIpc_SharedData");
    _buffer_pool = _memory_manager.find<BufferPool>("CopyToolIpc_BufferPool");

    _memory_manager.release();
}

void CopyConsumer::wait_for_filling()
{
    scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
    _sync_data->condition_var.wait(lock, [this]
                                   { return !_buffer_pool->is_empty() || _sync_data->is_produced; });
}
