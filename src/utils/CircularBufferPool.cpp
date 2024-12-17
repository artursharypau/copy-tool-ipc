#include "CircularBufferPool.h"

#include <stdexcept>

CircularBufferPool::CircularBufferPool(std::size_t pool_capacity, std::size_t buffer_capacity, boost::interprocess::managed_shared_memory& shm_obj)
    : _pool_capacity(pool_capacity),
      _pool_size(0),
      _pool(shm_obj.get_segment_manager()),
      _write_index(0),
      _read_index(0)
{
    for (std::size_t i = 0; i < pool_capacity; ++i)
    {
        _pool.emplace_back(buffer_capacity, shm_obj.get_segment_manager());
    }
}

void CircularBufferPool::release_after_produce()
{
    if (is_full())
    {
        _read_index = (_read_index + 1) % _pool_capacity;
    }

    _write_index = (_write_index + 1) % _pool_capacity;
    _pool_size = std::min(_pool_size + 1, _pool_capacity);
}

void CircularBufferPool::release_after_consume()
{
    if (is_empty())
    {
        throw std::out_of_range("buffer is empty");
    }

    _read_index = (_read_index + 1) % _pool_capacity;
    --_pool_size;
}
