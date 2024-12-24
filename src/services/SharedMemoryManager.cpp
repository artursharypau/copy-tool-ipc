#include "SharedMemoryManager.h"

#include <memory>
#include <stdexcept>

using namespace boost::interprocess;

SharedMemoryManager::SharedMemoryManager(LogService& log_service, std::string memory_name, std::size_t memory_size)
    : _memory(nullptr),
      _log_service(log_service),
      _memory_name(memory_name),
      _memory_size(memory_size),
      _release(true)
{
}

SharedMemoryManager::SharedMemoryManager(SharedMemoryManager&& other)
    : _memory(std::move(other._memory)),
      _log_service(other._log_service),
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

        _log_service.info("Shared memory with name: " + _memory_name + " released");
    }
    else
    {
        _log_service.info("Shared memory with name: " + _memory_name + " was not released due to release suppressing");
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
    _log_service = other._log_service;
    _memory_name = std::move(other._memory_name);
    _memory_size = other._memory_size;
    _release = other._release;

    other._memory = nullptr;
    other._memory_size = 0;

    return *this;
}

void SharedMemoryManager::create()
{
    if (_memory)
    {
        throw std::runtime_error("Shared memory with name: " + _memory_name + " is already created");
    }

    try
    {
        shared_memory_object::remove(_memory_name.c_str());
        _memory = std::make_unique<managed_shared_memory>(managed_shared_memory(create_only, _memory_name.c_str(), _memory_size));

        _log_service.info("Shared memory with name: " + _memory_name + " created");
    }
    catch (const interprocess_exception& ex)
    {
        throw std::runtime_error("Unable to create shared memory with name: " + _memory_name + ". Reason: " + ex.what());
    }
}

void SharedMemoryManager::open()
{
    if (_memory)
    {
        throw std::runtime_error("Shared memory with name: " + _memory_name + " is already open");
    }

    try
    {
        _memory = std::make_unique<managed_shared_memory>(managed_shared_memory(open_only, _memory_name.c_str()));

        _log_service.info("Shared memory with name: " + _memory_name + " opened");
    }
    catch (const interprocess_exception& ex)
    {
        throw std::runtime_error("Unable to open shared memory with name: " + _memory_name + ". Reason: " + ex.what());
    }
}
