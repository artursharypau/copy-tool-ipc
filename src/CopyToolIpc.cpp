#include "services/CopyServiceIpc.h"
#include "utils/CmdArgsParser.h"

using namespace boost::interprocess;

int main(int argc, char* argv[])
{
    CmdArgsParser parser(argc, argv);

    boost::interprocess::shared_memory_object::remove("MySharedMemory");

    managed_shared_memory managed_shm(create_only, "MySharedMemory", 1024 * 1024);
    CircularBufferPool* buffer_pool = managed_shm.construct<CircularBufferPool>("BufferPool")(10, 256, managed_shm);

    CopyServiceIpc service(*buffer_pool);
    service.copy(parser.get_source(), parser.get_destination());

    return 0;
}
