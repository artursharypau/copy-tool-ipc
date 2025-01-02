#include "CopyServiceIpc.h"

#include <optional>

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
        produce();
    }
    else if (!_parser.get_destination().empty())
    {
        consume();
    }
    else
    {
        _logger.error("No source or destination provided");
    }
}

void CopyServiceIpc::produce()
{
    _logger.info("Start as producer");

    std::optional<CopyProducer> producer = create_producer();
    if (!producer.has_value())
    {
        return;
    }

    producer.value().produce(_parser.get_source());

    if (producer.value().is_successful())
    {
        _release = false;
        _logger.info("Production completed successfully");
    }
    else
    {
        _logger.info("Production completed unsuccessfully");
    }
}

std::optional<CopyProducer> CopyServiceIpc::create_producer()
{
    try
    {
        _memory_manager.create();

        SharedSyncData* sync_data = _memory_manager.construct<SharedSyncData>("CopyToolIpc_SharedSyncData");
        BufferPool* buffer_pool = _memory_manager.construct<BufferPool>("CopyToolIpc_BufferPool", 32, 1024, _memory_manager.get_segment_manager());

        return CopyProducer(_logger, sync_data, buffer_pool);
    }
    catch (std::runtime_error& ex)
    {
        _logger.error("Unable to create producer. " + std::string(ex.what()));

        return std::nullopt;
    }
}

void CopyServiceIpc::consume()
{
    _logger.info("Start as consumer");

    std::optional<CopyConsumer> consumer = create_consumer();
    if (!consumer.has_value())
    {
        return;
    }

    consumer.value().consume(_parser.get_destination());

    if (consumer.value().is_successful())
    {
        _release = true;
        _logger.info("Consumption completed successfully");
    }
    else
    {
        _logger.info("Consumption completed unsuccessfully");
    }
}

std::optional<CopyConsumer> CopyServiceIpc::create_consumer()
{
    try
    {
        _memory_manager.open();

        SharedSyncData* sync_data = _memory_manager.find<SharedSyncData>("CopyToolIpc_SharedSyncData");
        BufferPool* buffer_pool = _memory_manager.find<BufferPool>("CopyToolIpc_BufferPool");

        return CopyConsumer(_logger, sync_data, buffer_pool);
    }
    catch (std::runtime_error& ex)
    {
        _logger.error("Unable to create consumer. " + std::string(ex.what()));

        return std::nullopt;
    }
}
