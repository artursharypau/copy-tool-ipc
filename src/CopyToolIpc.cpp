#include "services/CopyServiceIpc.h"
#include "utils/CmdArgsParser.h"
#include "utils/SharedMemorySnapshot.h"

using namespace boost::interprocess;

int main(int argc, char* argv[])
{
    CmdArgsParser parser(argc, argv);
    SharedMemorySnapshot memory_snapshot(!parser.get_source().empty(), parser.get_shared_memory_name());

    CopyServiceIpc service(memory_snapshot);
    service.copy(parser.get_source(), parser.get_destination());

    return 0;
}
