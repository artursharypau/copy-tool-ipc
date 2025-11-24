#include "SharedMemoryManager.h"

#include <cstddef>
#include <memory>
#include <stdexcept>

#include "../utils/Logger.h"

using namespace boost::interprocess;

SharedMemoryManager::SharedMemoryManager(std::string memory_name) noexcept
    : _memory(nullptr),
      _memory_name(std::move(memory_name)),
      _counter(nullptr)
{
}

SharedMemoryManager::SharedMemoryManager(SharedMemoryManager&& other) noexcept
    : _memory(std::move(other._memory)),
      _memory_name(std::move(other._memory_name)),
      _counter(other._counter)
{
    other._memory = nullptr;
    other._counter = nullptr;
}

SharedMemoryManager::~SharedMemoryManager()
{
    if (!_memory)
    {
        return;
    }

    if (_counter)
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
    else
    {
        shared_memory_object::remove(_memory_name.c_str());

        Logger::warning("As counter does not exist, shared memory with name: " + _memory_name + " released");
    }
}

SharedMemoryManager& SharedMemoryManager::operator=(SharedMemoryManager&& other) noexcept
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
    _counter = other._counter;

    other._memory = nullptr;
    other._counter = nullptr;

    return *this;
}

/**
 * @brief Creates a shared memory segment.
 *
 * This method creates a shared memory segment with the specified name and size.
 * Provides a basic exception guarantee.
 *
 * @throws std::runtime_error If the shared memory segment is already initialized or if there is an error during creation.
 *
 * The method performs the following steps:
 * 1. Removes any existing shared memory segment with the same name.
 * 2. Creates a new shared memory segment.
 * 3. Constructs a counter of shared memory users.
 */
void SharedMemoryManager::create(std::size_t memory_size)
{
    if (_memory)
    {
        throw std::runtime_error("Shared memory with name: " + _memory_name + " is already created");
    }

    try
    {
        shared_memory_object::remove(_memory_name.c_str());

        _memory = std::make_unique<managed_shared_memory>(create_only, _memory_name.c_str(), memory_size);
        _counter = construct<unsigned int>(_counter_name, 1);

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
 * Provides a basic exception guarantee.
 *
 * @throws std::runtime_error If the shared memory segment is already initialized or if there is an error during opening.
 *
 * The method performs the following steps:
 * 1. Opens the shared memory segment.
 * 2. Finds and increments the counter.
 */
void SharedMemoryManager::open()
{
    if (_memory)
    {
        throw std::runtime_error("Shared memory with name: " + _memory_name + " is already open");
    }

    try
    {
        _memory = std::make_unique<managed_shared_memory>(open_only, _memory_name.c_str());
        _counter = find<unsigned int>(_counter_name);

        if (!_counter)
        {
            throw std::runtime_error("Counter does not exist");
        }

        ++(*_counter);

        Logger::info("Shared memory with name: " + _memory_name + " opened");
    }
    catch (const interprocess_exception& ex)
    {
        throw std::runtime_error("Unable to open shared memory with name: " + _memory_name + ". Reason: " + ex.what());
    }
}
