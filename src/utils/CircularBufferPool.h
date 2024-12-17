#ifndef CIRCULAR_BUFFER_POOL_H
#define CIRCULAR_BUFFER_POOL_H

#include "Buffer.h"

typedef boost::interprocess::allocator<Buffer, boost::interprocess::managed_shared_memory::segment_manager> PoolAllocator;

class CircularBufferPool
{
public:
    CircularBufferPool(std::size_t pool_capacity, std::size_t buffer_capacity, boost::interprocess::managed_shared_memory& shm_obj);

    void release_after_produce();
    void release_after_consume();

    Buffer& acquire_for_produce()
    {
        return _pool[_write_index];
    }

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
