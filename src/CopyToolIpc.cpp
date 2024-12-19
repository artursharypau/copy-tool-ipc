#include "services/CopyServiceIpc.h"
#include "utils/CmdArgsParser.h"

int main(int argc, char* argv[])
{
    CmdArgsParser parser(argc, argv);
    CopyServiceIpc service(parser);
    service.copy();

    return 0;
}
