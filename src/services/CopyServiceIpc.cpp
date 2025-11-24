#include "CopyServiceIpc.h"

#include "../utils/Logger.h"
#include "CopyConsumer.h"
#include "CopyProducer.h"

using namespace boost::interprocess;

CopyServiceIpc::CopyServiceIpc(const std::string& shared_memory_name) noexcept
    : _memory_manager(shared_memory_name)
{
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

        Logger::info("Production completed successfully");
    }
    catch (std::runtime_error& ex)
    {
        Logger::error("Production completed unsuccessfully. " + std::string(ex.what()));
    }
}

void CopyServiceIpc::consume(const std::string& destination)
{
    try
    {
        CopyConsumer consumer = create_consumer();
        consumer.consume(destination);

        Logger::info("Consumption completed successfully");
    }
    catch (std::runtime_error& ex)
    {
        Logger::info("Consumption completed unsuccessfully. " + std::string(ex.what()));
    }
}

/**
 * @brief Creates a CopyProducer instance.
 *
 * This method creates a shared memory via the memory manager, constructs shared synchronization data
 * and a buffer pool, and returns a CopyProducer instance.
 *
 * @return CopyProducer instance.
 */
CopyProducer CopyServiceIpc::create_producer()
{
    _memory_manager.create(4096 * 4096);

    SharedSyncData* sync_data = _memory_manager.construct<SharedSyncData>(_shared_sync_data_name);
    BufferPool* buffer_pool = _memory_manager.construct<BufferPool>(_buffer_pool_name, 32, 1024, _memory_manager.get_segment_manager());

    return CopyProducer(sync_data, buffer_pool);
}

/**
 * @brief Creates a CopyConsumer instance.
 *
 * This method opens a shared memory via the memory manager, retrieves shared synchronization data
 * and a buffer pool. If a consumer has already been created by another process, it throws
 * a runtime error. Otherwise, it returns a new CopyConsumer instance.
 *
 * @return CopyConsumer instance.
 *
 * @throws std::runtime_error If a consumer is already created by another process.
 */
CopyConsumer CopyServiceIpc::create_consumer()
{
    _memory_manager.open();

    SharedSyncData* sync_data = _memory_manager.find<SharedSyncData>(_shared_sync_data_name);
    if (!sync_data)
    {
        throw std::runtime_error("Shared sync data does not exist");
    }

    if (sync_data->is_consumer_created)
    {
        throw std::runtime_error("Consumer is already created by another process");
    }

    BufferPool* buffer_pool = _memory_manager.find<BufferPool>(_buffer_pool_name);
    if (!buffer_pool)
    {
        throw std::runtime_error("Buffer pool does not exist");
    }

    return CopyConsumer(sync_data, buffer_pool);
}
