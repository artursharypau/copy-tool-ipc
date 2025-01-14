#ifndef BUFFER_H
#define BUFFER_H

#include <boost/interprocess/allocators/allocator.hpp>
#include <boost/interprocess/containers/vector.hpp>
#include <boost/interprocess/managed_shared_memory.hpp>

typedef boost::interprocess::allocator<char, boost::interprocess::managed_shared_memory::segment_manager> BufferAllocator;

class Buffer
{
public:
    std::size_t size;
    std::size_t capacity;
    boost::interprocess::vector<char, BufferAllocator> content;

    Buffer(std::size_t buffer_capacity, boost::interprocess::managed_shared_memory::segment_manager* manager)
        : size(0), capacity(buffer_capacity), content(manager)
    {
        if (capacity == 0)
        {
            throw std::invalid_argument("Buffer capacity must be greater than zero.");
        }

        content.resize(capacity);
    }
};

#endif
