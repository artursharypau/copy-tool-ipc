#ifndef COPY_SERVICE_IPC_H
#define COPY_SERVICE_IPC_H

#include "../utils/CmdArgsParser.h"
#include "LogService.h"

class CopyServiceIpc
{
public:
    CopyServiceIpc(CmdArgsParser& parser, LogService& log_service);

    void copy();

private:
    CmdArgsParser& _parser;
    LogService& _log_service;
};

#endif
