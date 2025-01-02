#ifndef COPY_SERVICE_IPC_H
#define COPY_SERVICE_IPC_H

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
    CopyProducer create_producer();
    void consume();
    CopyConsumer create_consumer();

private:
    SharedMemoryManager _memory_manager;
    CmdArgsParser& _parser;
    Logger& _logger;
    bool _release;
};

#endif
