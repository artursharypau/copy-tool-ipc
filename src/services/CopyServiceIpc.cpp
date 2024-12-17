#include "CopyServiceIpc.h"

#include <boost/interprocess/managed_shared_memory.hpp>
#include <fstream>
#include <thread>

using namespace boost::interprocess;

CopyServiceIpc::CopyServiceIpc(CircularBufferPool buffer_pool)
    : _buffer_pool(buffer_pool), _finished(false)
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
        Buffer& buffer = _buffer_pool.acquire_for_produce();
        file.read(buffer.content.data(), buffer.capacity);
        buffer.size = file.gcount();

        if (buffer.size == 0)
        {
            break;
        }

        _buffer_pool.release_after_produce();
    }

    _finished = true;
}

void CopyServiceIpc::consume(const std::string& dest)
{
    std::ofstream file(dest, std::ios::binary);

    while (true)
    {
        while (!_finished)
        {
        }

        if (_finished && _buffer_pool.is_empty())
        {
            break;
        }

        Buffer& buffer = _buffer_pool.acquire_for_consume();
        file.write(buffer.content.data(), buffer.size);

        _buffer_pool.release_after_consume();
    }
}
