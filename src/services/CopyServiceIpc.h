#ifndef COPY_SERVICE_IPC_H
#define COPY_SERVICE_IPC_H

#include "../utils/CmdArgsParser.h"

class CopyServiceIpc
{
public:
    explicit CopyServiceIpc(CmdArgsParser& parser);

    void copy();

private:
    CmdArgsParser& _parser;
};

#endif
