#include "CopyServiceIpc.h"

#include "../utils/Logger.h"
#include "CopyConsumer.h"
#include "CopyProducer.h"

using namespace boost::interprocess;

CopyServiceIpc::CopyServiceIpc(const std::string& shared_memory_name)
    : _memory_manager(shared_memory_name, 4096 * 4096),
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

void CopyServiceIpc::copy(const std::string& source, const std::string& destination)
{
    if (!source.empty())
    {
        Logger::info("Start as producer");
        produce(source);
    }
    else if (!destination.empty())
    {
        Logger::info("Start as consumer");
        consume(destination);
    }
    else
    {
        Logger::error("No source or destination provided");
    }
}

void CopyServiceIpc::produce(const std::string& source)
{
    try
    {
        CopyProducer producer = create_producer();
        producer.produce(source);

        _release = false;
        Logger::info("Production completed successfully");
    }
    catch (std::runtime_error& ex)
    {
        _release = true;
        Logger::error("Production completed unsuccessfully. " + std::string(ex.what()));
    }
}

void CopyServiceIpc::consume(const std::string& destination)
{
    try
    {
        CopyConsumer consumer = create_consumer();
        consumer.consume(destination);

        _release = true;
        Logger::info("Consumption completed successfully");
    }
    catch (std::runtime_error& ex)
    {
        _release = false;
        Logger::info("Consumption completed unsuccessfully. " + std::string(ex.what()));
    }
}

CopyProducer CopyServiceIpc::create_producer()
{
    _memory_manager.create();

    SharedSyncData* sync_data = _memory_manager.construct<SharedSyncData>("CopyToolIpc_SharedSyncData");
    BufferPool* buffer_pool = _memory_manager.construct<BufferPool>("CopyToolIpc_BufferPool", 32, 1024, _memory_manager.get_segment_manager());

    return CopyProducer(sync_data, buffer_pool);
}

CopyConsumer CopyServiceIpc::create_consumer()
{
    _memory_manager.open();

    SharedSyncData* sync_data = _memory_manager.find<SharedSyncData>("CopyToolIpc_SharedSyncData");
    BufferPool* buffer_pool = _memory_manager.find<BufferPool>("CopyToolIpc_BufferPool");

    return CopyConsumer(sync_data, buffer_pool);
}
