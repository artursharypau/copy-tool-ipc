#include "CopyServiceIpc.h"

#include "CopyConsumer.h"
#include "CopyProducer.h"

using namespace boost::interprocess;

CopyServiceIpc::CopyServiceIpc(CmdArgsParser& parser, Logger& logger)
    : _memory_manager(logger, parser.get_shared_memory_name(), 4096 * 4096),
      _parser(parser),
      _logger(logger),
      _release(true)
{
}

CopyServiceIpc::~CopyServiceIpc()
{
    if (_release)
    {
        _memory_manager.release();
    }
    else
    {
        _memory_manager.supress_release();
    }
}

void CopyServiceIpc::copy()
{
    if (!_parser.get_source().empty())
    {
        _logger.info("Start as producer");
        produce();
    }
    else if (!_parser.get_destination().empty())
    {
        _logger.info("Start as consumer");
        consume();
    }
    else
    {
        _logger.error("No source or destination provided");
    }
}

void CopyServiceIpc::produce()
{
    try
    {
        CopyProducer producer = create_producer();
        producer.produce(_parser.get_source());

        _release = false;
        _logger.info("Production completed successfully");
    }
    catch (std::runtime_error& ex)
    {
        _release = true;
        _logger.error("Production completed unsuccessfully. " + std::string(ex.what()));
    }
}

CopyProducer CopyServiceIpc::create_producer()
{
    _memory_manager.create();

    SharedSyncData* sync_data = _memory_manager.construct<SharedSyncData>("CopyToolIpc_SharedSyncData");
    BufferPool* buffer_pool = _memory_manager.construct<BufferPool>("CopyToolIpc_BufferPool", 32, 1024, _memory_manager.get_segment_manager());

    return CopyProducer(sync_data, buffer_pool);
}

void CopyServiceIpc::consume()
{
    try
    {
        CopyConsumer consumer = create_consumer();
        consumer.consume(_parser.get_destination());

        _release = true;
        _logger.info("Consumption completed successfully");
    }
    catch (std::runtime_error& ex)
    {
        _release = false;
        _logger.info("Consumption completed unsuccessfully. " + std::string(ex.what()));
    }
}

CopyConsumer CopyServiceIpc::create_consumer()
{
    _memory_manager.open();

    SharedSyncData* sync_data = _memory_manager.find<SharedSyncData>("CopyToolIpc_SharedSyncData");
    BufferPool* buffer_pool = _memory_manager.find<BufferPool>("CopyToolIpc_BufferPool");

    return CopyConsumer(sync_data, buffer_pool);
}
