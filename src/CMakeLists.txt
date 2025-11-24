add_executable(
    CopyToolIpc
    CopyToolIpc.cpp
    utils/CmdArgsParser.cpp
    utils/BufferPool.cpp
    services/SharedMemoryManager.cpp
    services/CopyProducer.cpp
    services/CopyConsumer.cpp
    services/CopyServiceIpc.cpp
)

target_link_libraries(CopyToolIpc PRIVATE Boost::interprocess)
