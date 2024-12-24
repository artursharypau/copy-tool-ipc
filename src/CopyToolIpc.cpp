#include "services/CopyServiceIpc.h"
#include "services/LogService.h"
#include "utils/CmdArgsParser.h"

int main(int argc, char* argv[])
{
    CmdArgsParser parser(argc, argv);
    LogService log_service;

    CopyServiceIpc service(parser, log_service);
    service.copy();

    return 0;
}
