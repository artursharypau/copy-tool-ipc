#ifndef COPY_SERVICE_IPC_H
#define COPY_SERVICE_IPC_H

#include "../utils/CmdArgsParser.h"
#include "../utils/Logger.h"

class CopyServiceIpc
{
public:
    CopyServiceIpc(CmdArgsParser& parser, Logger& logger);

    void copy();

private:
    CmdArgsParser& _parser;
    Logger& _logger;
};

#endif
