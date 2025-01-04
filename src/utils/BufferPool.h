#ifndef BUFFER_POOL_H
#define BUFFER_POOL_H

#include "Buffer.h"

typedef boost::interprocess::allocator<Buffer, boost::interprocess::managed_shared_memory::segment_manager> PoolAllocator;

class BufferPool
{
public:
    BufferPool(std::size_t pool_capacity, std::size_t buffer_capacity, boost::interprocess::managed_shared_memory::segment_manager* manager);

    void release_after_produce();
    void release_after_consume();

    /**
     * @brief Acquires a buffer from the pool for producing data.
     *
     * @return Buffer& Reference to the buffer available for producing data.
     */
    Buffer& acquire_for_produce()
    {
        return _pool[_write_index];
    }

    /**
     * @brief Acquires a buffer from the pool for consuming data.
     *
     * @return Buffer& Reference to the buffer available for consuming data.
     */
    Buffer& acquire_for_consume()
    {
        return _pool[_read_index];
    }

    bool is_empty() const
    {
        return _pool_size == 0;
    }

    bool is_full() const
    {
        return _pool_size == _pool_capacity;
    }

private:
    std::size_t _pool_capacity;
    std::size_t _pool_size;
    boost::interprocess::vector<Buffer, PoolAllocator> _pool;
    std::size_t _write_index;
    std::size_t _read_index;
};

#endif
