#ifndef SHARED_MEMORY_SNAPSHOT_H
#define SHARED_MEMORY_SNAPSHOT_H

#include <boost/interprocess/managed_shared_memory.hpp>
#include <cstddef>
#include <memory>
#include <string>

class SharedMemoryManager
{
public:
    SharedMemoryManager(std::string memory_name, std::size_t memory_size);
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

    /**
     * @brief Constructs an object of type T in the shared memory.
     *
     * This method constructs an object of type T in the shared memory segment managed by this SharedMemoryManager.
     * The object is constructed with the provided name and arguments.
     *
     * @tparam T The type of the object to construct.
     * @tparam Args The types of the arguments to pass to the constructor of T.
     * @param name The name of the object to construct in the shared memory.
     * @param args The arguments to pass to the constructor of T.
     * @return T* A pointer to the constructed object.
     * @throws std::runtime_error If the shared memory is not initialized.
     */
    template <class T, class... Args>
    T* construct(const char* name, Args&&... args)
    {
        if (_memory)
        {
            return _memory->construct<T>(name)(std::forward<Args>(args)...);
        }

        throw std::runtime_error("Shared memory is not initialized. Cannot construct object: " + std::string(name));
    }

    /**
     * @brief Finds an object of type T in the shared memory.
     *
     * This method finds an object of type T in the shared memory segment managed by this SharedMemoryManager.
     * The object is found with the provided name.
     *
     * @tparam T The type of the object to find.
     * @param name The name of the object to find in the shared memory.
     * @return T* A pointer to the found object.
     * @throws std::runtime_error If the shared memory is not initialized.
     */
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
    static constexpr char _counter_name[] = "COPY_TOOL_IPC_SHARED_MEMORY_COUNTER";
    static constexpr char _is_memory_open_name[] = "COPY_TOOL_IPC_IS_SHARED_MEMORY_OPEN";

    std::unique_ptr<boost::interprocess::managed_shared_memory> _memory;
    std::string _memory_name;
    std::size_t _memory_size;
    unsigned int* _counter;
    bool* _is_memory_open;
};

#endif
