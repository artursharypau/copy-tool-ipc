#include "CopyProducer.h"

#include <fstream>

using namespace boost::interprocess;

CopyProducer::CopyProducer(SharedMemoryManager& memory_manager)
    : _memory_manager(memory_manager), _sync_data(nullptr), _buffer_pool(nullptr)
{
}

void CopyProducer::produce(const std::string& src)
{
    init();
    std::ifstream file(src, std::ios::binary);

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

void CopyProducer::init()
{
    _memory_manager.create();

    _sync_data = _memory_manager.construct<SharedSyncData>("CopyToolIpc_SharedData");
    _buffer_pool = _memory_manager.construct<BufferPool>("CopyToolIpc_BufferPool", 32, 1024, _memory_manager.get_segment_manager());

    _memory_manager.supress_release();
}

void CopyProducer::wait_for_capacity()
{
    scoped_lock<interprocess_mutex> lock(_sync_data->mutex);
    _sync_data->condition_var.wait(lock, [this]
                                   { return !_buffer_pool->is_full(); });
}
