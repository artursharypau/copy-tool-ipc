#ifndef SHARED_MEMORY_SNAPSHOT_H
#define SHARED_MEMORY_SNAPSHOT_H

#include <boost/interprocess/managed_shared_memory.hpp>

#include "../models/SharedData.h"
#include "BufferPool.h"

class SharedMemorySnapshot
{
public:
    SharedMemorySnapshot(bool create, const std::string& shared_memory_name);
    ~SharedMemorySnapshot();

    SharedData* get_shared_data()
    {
        return _shared_data;
    }

    BufferPool* get_buffer_pool()
    {
        return _buffer_pool;
    }

private:
    boost::interprocess::managed_shared_memory _shared_memory;
    const std::string& _shared_memory_name;
    SharedData* _shared_data;
    BufferPool* _buffer_pool;
};

#endif
