#include "CopyServiceIpc.h"

#include "CopyConsumer.h"
#include "CopyProducer.h"

using namespace boost::interprocess;

CopyServiceIpc::CopyServiceIpc(CmdArgsParser& parser)
    : _parser(parser)
{
}

void CopyServiceIpc::copy()
{
    SharedMemoryManager memory_manager(_parser.get_shared_memory_name(), 4096 * 4096);

    if (!_parser.get_source().empty())
    {
        CopyProducer producer(memory_manager);
        producer.produce(_parser.get_source());
    }
    else if (!_parser.get_destination().empty())
    {
        CopyConsumer consumer(memory_manager);
        consumer.consume(_parser.get_destination());
    }
}
