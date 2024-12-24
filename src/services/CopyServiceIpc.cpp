#include "CopyServiceIpc.h"

#include "CopyConsumer.h"
#include "CopyProducer.h"

using namespace boost::interprocess;

CopyServiceIpc::CopyServiceIpc(CmdArgsParser& parser, LogService& log_service)
    : _parser(parser), _log_service(log_service)
{
}

void CopyServiceIpc::copy()
{
    SharedMemoryManager memory_manager(_log_service, _parser.get_shared_memory_name(), 4096 * 4096);

    if (!_parser.get_source().empty())
    {
        _log_service.info("Start as producer");

        CopyProducer producer(memory_manager, _log_service);
        producer.produce(_parser.get_source());
    }
    else if (!_parser.get_destination().empty())
    {
        _log_service.info("Start as consumer");

        CopyConsumer consumer(memory_manager, _log_service);
        consumer.consume(_parser.get_destination());
    }
}
