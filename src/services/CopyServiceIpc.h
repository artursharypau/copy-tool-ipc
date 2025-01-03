#ifndef COPY_SERVICE_IPC_H
#define COPY_SERVICE_IPC_H

#include <string>

#include "CopyConsumer.h"
#include "CopyProducer.h"
#include "SharedMemoryManager.h"

class CopyServiceIpc
{
public:
    explicit CopyServiceIpc(const std::string& shared_memory_name);
    ~CopyServiceIpc();

    void copy(const std::string& source, const std::string& destination);
    void produce(const std::string& source);
    void consume(const std::string& destination);
    CopyProducer create_producer();
    CopyConsumer create_consumer();

private:
    SharedMemoryManager _memory_manager;
    bool _release;
};

#endif
