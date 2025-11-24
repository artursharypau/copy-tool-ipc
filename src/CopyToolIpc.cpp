#include "services/CopyServiceIpc.h"
#include "utils/CmdArgsParser.h"

int main(int argc, char* argv[])
{
    CmdArgsParser parser(argc, argv);

    CopyServiceIpc service(parser.get_shared_memory_name());
    service.copy(parser.get_source(), parser.get_destination());

    return 0;
}
