#ifndef SHARED_MEMORY_SNAPSHOT_H
#define SHARED_MEMORY_SNAPSHOT_H

#include <boost/interprocess/managed_shared_memory.hpp>
#include <cstddef>
#include <memory>

#include "LogService.h"

class SharedMemoryManager
{
public:
    SharedMemoryManager(LogService& log_service, std::string memory_name, std::size_t memory_size);
    SharedMemoryManager(SharedMemoryManager&&);
    ~SharedMemoryManager();

    SharedMemoryManager& operator=(SharedMemoryManager&&);

    SharedMemoryManager(const SharedMemoryManager&) = delete;
    SharedMemoryManager& operator=(const SharedMemoryManager&) = delete;

    void create();
    void open();

    boost::interprocess::managed_shared_memory::segment_manager* get_segment_manager()
    {
        return _memory ? _memory->get_segment_manager() : nullptr;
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
        if (_memory)
        {
            return _memory->construct<T>(name)(std::forward<Args>(args)...);
        }

        throw std::runtime_error("Shared memory is not initialized. Cannot construct object: " + std::string(name));
    }

    template <class T>
    T* find(const char* name)
    {
        if (_memory)
        {
            return _memory->find<T>(name).first;
        }

        throw std::runtime_error("Shared memory is not initialized. Cannot find object: " + std::string(name));
    }

private:
    std::unique_ptr<boost::interprocess::managed_shared_memory> _memory;
    LogService& _log_service;
    std::string _memory_name;
    std::size_t _memory_size;
    bool _release;
};

#endif
