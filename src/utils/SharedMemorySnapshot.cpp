#include "SharedMemorySnapshot.h"

using namespace boost::interprocess;

SharedMemorySnapshot::SharedMemorySnapshot(bool create, const std::string& shared_memory_name)
    : _shared_memory_name(shared_memory_name), _shared_data(nullptr), _buffer_pool(nullptr)
{
    if (create)
    {
        boost::interprocess::shared_memory_object::remove(_shared_memory_name.c_str());

        _shared_memory = managed_shared_memory(open_or_create, shared_memory_name.c_str(), 1024 * 1024);
        _shared_data = _shared_memory.construct<SharedData>("CopyToolIpc_SharedData")();
        _buffer_pool = _shared_memory.construct<BufferPool>("CopyToolIpc_BufferPool")(32, 1024, _shared_memory);
    }
    else
    {
        _shared_memory = managed_shared_memory(open_only, shared_memory_name.c_str());
        _shared_data = _shared_memory.find<SharedData>("CopyToolIpc_SharedData").first;
        _buffer_pool = _shared_memory.find<BufferPool>("CopyToolIpc_BufferPool").first;
    }
}

SharedMemorySnapshot::~SharedMemorySnapshot()
{
    if (_shared_data->is_consumed)
    {
        boost::interprocess::shared_memory_object::remove(_shared_memory_name.c_str());
    }
}
