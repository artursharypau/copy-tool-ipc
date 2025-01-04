#include "BufferPool.h"

#include <stdexcept>

BufferPool::BufferPool(std::size_t pool_capacity, std::size_t buffer_capacity, boost::interprocess::managed_shared_memory::segment_manager* manager)
    : _pool_capacity(pool_capacity),
      _pool_size(0),
      _pool(manager),
      _write_index(0),
      _read_index(0)
{
    _pool.reserve(pool_capacity);

    for (std::size_t i = 0; i < pool_capacity; ++i)
    {
        _pool.emplace_back(buffer_capacity, manager);
    }
}

/**
 * @brief Update the write index to the next position.
 *
 * This method updates the write index to the next position in the buffer pool, wrapping around to the beginning if necessary.
 * If the buffer pool is full, it also updates the read index to make room for the new buffer.
 * The pool size is incremented, but it will not exceed the pool capacity.
 */
void BufferPool::release_after_produce()
{
    if (is_full())
    {
        _read_index = (_read_index + 1) % _pool_capacity;
    }

    _write_index = (_write_index + 1) % _pool_capacity;
    _pool_size = std::min(_pool_size + 1, _pool_capacity);
}

/**
 * @brief Update the read index to the next position.
 *
 * This method updates the read index to the next position in the buffer pool, wrapping around to the beginning if necessary.
 * The pool size is decremented, but it will not go below zero.
 */
void BufferPool::release_after_consume()
{
    if (is_empty())
    {
        throw std::out_of_range("Buffer is empty");
    }

    _read_index = (_read_index + 1) % _pool_capacity;
    --_pool_size;
}
