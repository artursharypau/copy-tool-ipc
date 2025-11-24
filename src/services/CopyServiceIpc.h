#ifndef COPY_SERVICE_IPC_H
#define COPY_SERVICE_IPC_H

#include <string>

#include "CopyConsumer.h"
#include "CopyProducer.h"
#include "SharedMemoryManager.h"

class CopyServiceIpc
{
public:
    explicit CopyServiceIpc(const std::string& shared_memory_name) noexcept;

    void copy(const std::string& source, const std::string& destination);
    void produce(const std::string& source);
    void consume(const std::string& destination);
    CopyProducer create_producer();
    CopyConsumer create_consumer();

private:
    static constexpr char _shared_sync_data_name[] = "COPY_TOOL_IPC_SHARED_SYNC_DATA";
    static constexpr char _buffer_pool_name[] = "COPY_TOOL_IPC_BUFFER_POOL";

    SharedMemoryManager _memory_manager;
};

#endif
