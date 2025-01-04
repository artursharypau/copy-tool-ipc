#include "SharedMemoryManager.h"

#include <cstddef>
#include <memory>
#include <stdexcept>

#include "../utils/Logger.h"

using namespace boost::interprocess;

SharedMemoryManager::SharedMemoryManager(std::string memory_name, std::size_t memory_size)
    : _memory(nullptr),
      _memory_name(memory_name),
      _memory_size(memory_size),
      _counter(nullptr),
      _is_memory_open(nullptr)
{
}

SharedMemoryManager::SharedMemoryManager(SharedMemoryManager&& other)
    : _memory(std::move(other._memory)),
      _memory_name(std::move(other._memory_name)),
      _memory_size(other._memory_size),
      _counter(other._counter)
{
    other._memory = nullptr;
    other._memory_size = 0;
    other._counter = nullptr;
    other._is_memory_open = nullptr;
}

SharedMemoryManager::~SharedMemoryManager()
{
    if (_memory && _counter)
    {
        if (*_counter == 1)
        {
            shared_memory_object::remove(_memory_name.c_str());

            Logger::info("Shared memory with name: " + _memory_name + " released");
        }
        else
        {
            --(*_counter);

            Logger::info("Shared memory with name: " + _memory_name + " was not released. Memory counter: " + std::to_string(*_counter));
        }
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
    _counter = other._counter;
    _is_memory_open = other._is_memory_open;

    other._memory = nullptr;
    other._memory_size = 0;
    other._counter = nullptr;
    other._is_memory_open = nullptr;

    return *this;
}

/**
 * @brief Creates a shared memory segment.
 *
 * This method creates a shared memory segment with the specified name and size.
 *
 * @throws std::runtime_error If the shared memory segment is already initialized or if there is an error during creation.
 *
 * The method performs the following steps:
 * 1. Removes any existing shared memory segment with the same name.
 * 2. Creates a new shared memory segment.
 * 3. Constructs a counter and a flag to indicate if the memory is open in readonly mode.
 */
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
        _counter = construct<unsigned int>(_counter_name, 1);
        _is_memory_open = construct<bool>(_is_memory_open_name, false);

        Logger::info("Shared memory with name: " + _memory_name + " created");
    }
    catch (const interprocess_exception& ex)
    {
        throw std::runtime_error("Unable to create shared memory with name: " + _memory_name + ". Reason: " + ex.what());
    }
}

/**
 * @brief Opens a shared memory segment.
 *
 * This method opens a shared memory segment with the specified name.
 *
 * @throws std::runtime_error If the shared memory segment is already initialized, if the shared memory segment is already open by another process, or if there is an error during opening.
 *
 * The method performs the following steps:
 * 1. Opens the shared memory segment.
 * 2. Finds the counter and the flag to indicate if the memory is open in readonly mode.
 * 3. Increments the counter and sets the flag to true.
 */
void SharedMemoryManager::open()
{
    if (_memory)
    {
        throw std::runtime_error("Shared memory with name: " + _memory_name + " is already open");
    }

    try
    {
        _memory = std::make_unique<managed_shared_memory>(managed_shared_memory(open_only, _memory_name.c_str()));
        _counter = find<unsigned int>(_counter_name);
        _is_memory_open = find<bool>(_is_memory_open_name);

        if (*_is_memory_open)
        {
            _memory = nullptr;
            _counter = nullptr;
            _is_memory_open = nullptr;

            throw std::runtime_error("Shared memory: " + _memory_name + " is already open by another process");
        }

        ++(*_counter);
        *_is_memory_open = true;

        Logger::info("Shared memory with name: " + _memory_name + " opened");
    }
    catch (const interprocess_exception& ex)
    {
        throw std::runtime_error("Unable to open shared memory with name: " + _memory_name + ". Reason: " + ex.what());
    }
}
