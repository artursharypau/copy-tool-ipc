#include "SharedMemorySnapshot.h"

using namespace boost::interprocess;

SharedMemorySnapshot::SharedMemorySnapshot(bool create, const std::string& shared_memory_name)
    : _shared_memory_name(shared_memory_name), _shared_data(nullptr), _buffer_pool(nullptr)
{
    // _shared_memory = create
    //                      ? managed_shared_memory(open_or_create, shared_memory_name.c_str(), 1024 * 1024)
    //                      : managed_shared_memory(open_read_only, shared_memory_name.c_str());
    _shared_memory = managed_shared_memory(open_or_create, shared_memory_name.c_str(), 1024 * 1024);
    _shared_data = _shared_memory.find_or_construct<SharedData>("CopyToolIpc_SharedData")();
    _buffer_pool = _shared_memory.find_or_construct<BufferPool>("CopyToolIpc_BufferPool")(32, 1024, _shared_memory);
}

SharedMemorySnapshot::~SharedMemorySnapshot()
{
    if (_shared_data->is_consumed)
    {
        boost::interprocess::shared_memory_object::remove(_shared_memory_name.c_str());
    }
}
