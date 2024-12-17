file(GLOB_RECURSE COPY_TOOl_IPC_SRC "*.cpp")
add_executable(CopyToolIpc ${COPY_TOOl_IPC_SRC})

target_link_libraries(
    CopyToolIpc
    PRIVATE Boost::interprocess
)
