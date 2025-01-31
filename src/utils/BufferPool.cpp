#include "BufferPool.h"

BufferPool::BufferPool(std::size_t pool_capacity, std::size_t buffer_capacity, boost::interprocess::managed_shared_memory::segment_manager* manager)
    : _pool(manager),
      _capacity(pool_capacity),
      _size(0),
      _write_index(0),
      _read_index(0)
{
    if (_capacity == 0)
    {
        throw std::invalid_argument("Buffer pool capacity must be greater than zero.");
    }

    _pool.reserve(_capacity);

    for (std::size_t i = 0; i < _capacity; ++i)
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
void BufferPool::release_after_produce() noexcept
{
    if (is_full())
    {
        _read_index = (_read_index + 1) % _capacity;
    }
    else
    {
        ++_size;
    }

    _write_index = (_write_index + 1) % _capacity;
}

/**
 * @brief Update the read index to the next position.
 *
 * This method updates the read index to the next position in the buffer pool, wrapping around to the beginning if necessary.
 * The pool size is decremented, but it will not go below zero.
 */
void BufferPool::release_after_consume() noexcept
{
    if (is_empty())
    {
        return;
    }

    _read_index = (_read_index + 1) % _capacity;
    --_size;
}
