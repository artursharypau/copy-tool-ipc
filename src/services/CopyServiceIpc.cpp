#include "CopyServiceIpc.h"

#include <fstream>
#include <thread>

using namespace boost::interprocess;

CopyServiceIpc::CopyServiceIpc(SharedMemorySnapshot& memory_snapshot)
    : _sharedData(memory_snapshot.get_shared_data()),
      _buffer_pool(memory_snapshot.get_buffer_pool())
{
}

void CopyServiceIpc::copy(const std::string& src, const std::string& dest)
{
    std::thread producer(&CopyServiceIpc::produce, this, std::cref(src));
    std::thread consumer(&CopyServiceIpc::consume, this, std::cref(dest));

    producer.join();
    consumer.join();
}

void CopyServiceIpc::produce(const std::string& src)
{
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
            scoped_lock<interprocess_mutex> lock(_sharedData->mutex);
            _buffer_pool->release_after_produce();
        }

        _sharedData->condition_var.notify_one();
    }

    {
        scoped_lock<interprocess_mutex> lock(_sharedData->mutex);
        _sharedData->is_produced = true;
    }

    _sharedData->condition_var.notify_one();
}

void CopyServiceIpc::consume(const std::string& dest)
{
    std::ofstream file(dest, std::ios::binary);

    while (true)
    {
        wait_for_filling();

        if (_sharedData->is_produced && _buffer_pool->is_empty())
        {
            break;
        }

        Buffer& buffer = _buffer_pool->acquire_for_consume();
        file.write(buffer.content.data(), buffer.size);

        {
            scoped_lock<interprocess_mutex> lock(_sharedData->mutex);
            _buffer_pool->release_after_consume();
        }

        _sharedData->condition_var.notify_one();
    }

    _sharedData->is_consumed = true;
}

inline void CopyServiceIpc::wait_for_capacity()
{
    scoped_lock<interprocess_mutex> lock(_sharedData->mutex);
    _sharedData->condition_var.wait(lock, [this]
                                    { return !_buffer_pool->is_full(); });
}

inline void CopyServiceIpc::wait_for_filling()
{
    scoped_lock<interprocess_mutex> lock(_sharedData->mutex);
    _sharedData->condition_var.wait(lock, [this]
                                    { return !_buffer_pool->is_empty() || _sharedData->is_produced; });
}
