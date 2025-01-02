#ifndef COPY_SERVICE_IPC_H
#define COPY_SERVICE_IPC_H

#include <optional>

#include "../utils/CmdArgsParser.h"
#include "../utils/Logger.h"
#include "CopyConsumer.h"
#include "CopyProducer.h"
#include "SharedMemoryManager.h"

class CopyServiceIpc
{
public:
    CopyServiceIpc(CmdArgsParser& parser, Logger& logger);
    ~CopyServiceIpc();

    void copy();
    void produce();
    std::optional<CopyProducer> create_producer();
    void consume();
    std::optional<CopyConsumer> create_consumer();

private:
    SharedMemoryManager _memory_manager;
    CmdArgsParser& _parser;
    Logger& _logger;
    bool _release;
};

#endif
