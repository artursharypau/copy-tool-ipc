#ifndef SHARED_MEMORY_SNAPSHOT_H
#define SHARED_MEMORY_SNAPSHOT_H

#include <boost/interprocess/managed_shared_memory.hpp>
#include <cstddef>
#include <iostream>
#include <memory>

class SharedMemoryManager
{
public:
    SharedMemoryManager(const std::string& memory_name, std::size_t memory_size);
    ~SharedMemoryManager();

    SharedMemoryManager(const SharedMemoryManager&) = delete;
    SharedMemoryManager(SharedMemoryManager&&) = delete;
    SharedMemoryManager& operator=(const SharedMemoryManager&) = delete;
    SharedMemoryManager& operator=(SharedMemoryManager&&) = delete;

    bool create();
    bool open();

    boost::interprocess::managed_shared_memory::segment_manager* get_segment_manager()
    {
        return _memory->get_segment_manager();
    }

    void release()
    {
        _release = true;
    }

    void supress_release()
    {
        _release = false;
    }

    template <class T, class... Args>
    T* construct(const char* name, Args&&... args)
    {
        if (!_memory)
        {
            std::cout << "Unable to construct object with name: " << name << " as shared memory is not initialized" << std::endl;

            return nullptr;
        }

        return _memory->construct<T>(name)(std::forward<Args>(args)...);
    }

    template <class T>
    T* find(const char* name)
    {
        if (!_memory)
        {
            std::cout << "Unable to find object with name: " << name << " as shared memory is not initialized" << std::endl;

            return nullptr;
        }

        return _memory->find<T>(name).first;
    }

private:
    std::unique_ptr<boost::interprocess::managed_shared_memory> _memory;
    const std::string& _memory_name;
    std::size_t _memory_size;
    bool _release;
};

#endif
