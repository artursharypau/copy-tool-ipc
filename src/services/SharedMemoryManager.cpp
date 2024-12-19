#include "SharedMemoryManager.h"

#include <memory>

using namespace boost::interprocess;

SharedMemoryManager::SharedMemoryManager(const std::string& memory_name, std::size_t memory_size)
    : _memory(nullptr), _memory_name(memory_name), _memory_size(memory_size), _release(true)
{
}

SharedMemoryManager::~SharedMemoryManager()
{
    if (_memory && _release)
    {
        shared_memory_object::remove(_memory_name.c_str());
    }
}

void SharedMemoryManager::create()
{
    shared_memory_object::remove(_memory_name.c_str());

    _memory = std::make_unique<managed_shared_memory>(managed_shared_memory(create_only, _memory_name.c_str(), _memory_size));
}

void SharedMemoryManager::open()
{
    _memory = std::make_unique<managed_shared_memory>(managed_shared_memory(open_only, _memory_name.c_str()));
}
