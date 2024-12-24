#include "SharedMemoryManager.h"

#include <iostream>
#include <memory>

using namespace boost::interprocess;

SharedMemoryManager::SharedMemoryManager(std::string memory_name, std::size_t memory_size)
    : _memory(nullptr), _memory_name(memory_name), _memory_size(memory_size), _release(true)
{
}

SharedMemoryManager::SharedMemoryManager(SharedMemoryManager&& other)
    : _memory(std::move(other._memory)),
      _memory_name(std::move(other._memory_name)),
      _memory_size(other._memory_size),
      _release(other._release)
{
    other._memory = nullptr;
    other._memory_size = 0;
}

SharedMemoryManager::~SharedMemoryManager()
{
    if (_memory && _release)
    {
        shared_memory_object::remove(_memory_name.c_str());

        std::cout << "Shared memory with name: " << _memory_name << " released" << std::endl;
    }
    else
    {
        std::cout << "Shared memory with name: " << _memory_name << " was not released due to release suppressing" << std::endl;
    }
}

SharedMemoryManager& SharedMemoryManager::operator=(SharedMemoryManager&& other)
{
    if (this == &other)
    {
        return *this;
    }

    if (_memory)
    {
        shared_memory_object::remove(_memory_name.c_str());
    }

    _memory = std::move(other._memory);
    _memory_name = std::move(other._memory_name);
    _memory_size = other._memory_size;
    _release = other._release;

    other._memory = nullptr;
    other._memory_size = 0;

    return *this;
}

bool SharedMemoryManager::create()
{
    bool result = false;

    try
    {
        shared_memory_object::remove(_memory_name.c_str());
        _memory = std::make_unique<managed_shared_memory>(managed_shared_memory(create_only, _memory_name.c_str(), _memory_size));
        result = true;

        std::cout << "Shared memory with name: " << _memory_name << " created" << std::endl;
    }
    catch (const interprocess_exception& ex)
    {
        std::cout << "Unable to create shared memory with name: " << _memory_name << ". " << ex.what() << std::endl;
    }

    return result;
}

bool SharedMemoryManager::open()
{
    bool result = false;

    try
    {
        _memory = std::make_unique<managed_shared_memory>(managed_shared_memory(open_only, _memory_name.c_str()));
        result = true;

        std::cout << "Shared memory with name: " << _memory_name << " opened" << std::endl;
    }
    catch (const interprocess_exception& ex)
    {
        std::cout << "Unable to open shared memory with name: " << _memory_name << ". " << ex.what() << std::endl;
    }

    return result;
}
