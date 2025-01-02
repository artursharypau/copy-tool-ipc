#include "CopyServiceIpc.h"

#include "CopyConsumer.h"
#include "CopyProducer.h"

using namespace boost::interprocess;

CopyServiceIpc::CopyServiceIpc(CmdArgsParser& parser, Logger& logger)
    : _parser(parser), _logger(logger)
{
}

void CopyServiceIpc::copy()
{
    SharedMemoryManager memory_manager(_logger, _parser.get_shared_memory_name(), 4096 * 4096);

    if (!_parser.get_source().empty())
    {
        _logger.info("Start as producer");

        CopyProducer producer(memory_manager, _logger);
        producer.produce(_parser.get_source());
    }
    else if (!_parser.get_destination().empty())
    {
        _logger.info("Start as consumer");

        CopyConsumer consumer(memory_manager, _logger);
        consumer.consume(_parser.get_destination());
    }
}
