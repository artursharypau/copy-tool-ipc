#ifndef BUFFER_H
#define BUFFER_H

#include <boost/interprocess/allocators/allocator.hpp>
#include <boost/interprocess/containers/vector.hpp>
#include <boost/interprocess/managed_shared_memory.hpp>

typedef boost::interprocess::allocator<char, boost::interprocess::managed_shared_memory::segment_manager> BufferAllocator;

class Buffer
{
public:
    Buffer(std::size_t capacity, boost::interprocess::managed_shared_memory::segment_manager* manager)
        : _content(manager), _size(0)
    {
        if (capacity == 0)
        {
            throw std::invalid_argument("Buffer capacity must be greater than zero.");
        }

        _content.resize(capacity);
    }

    std::size_t get_size() const noexcept
    {
        return _size;
    }

    void set_size(std::size_t new_size) noexcept
    {
        _size = new_size;
    }

    std::size_t get_capacity() const noexcept
    {
        return _content.capacity();
    }

    char* get_data() noexcept
    {
        return _content.data();
    }

private:
    boost::interprocess::vector<char, BufferAllocator> _content;
    std::size_t _size;
};

#endif
