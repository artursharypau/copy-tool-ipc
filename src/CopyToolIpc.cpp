#include "services/CopyServiceIpc.h"
#include "utils/CmdArgsParser.h"
#include "utils/Logger.h"

int main(int argc, char* argv[])
{
    CmdArgsParser parser(argc, argv);
    Logger logger;

    CopyServiceIpc service(parser, logger);
    service.copy();

    return 0;
}
