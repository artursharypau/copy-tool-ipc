#ifndef COPY_SERVICE_IPC_H
#define COPY_SERVICE_IPC_H

#include <boost/interprocess/managed_shared_memory.hpp>
#include <boost/interprocess/sync/interprocess_condition.hpp>
#include <boost/interprocess/sync/interprocess_mutex.hpp>
#include <string>

#include "../utils/CircularBufferPool.h"

class CopyServiceIpc
{
public:
    explicit CopyServiceIpc(CircularBufferPool pool);

    void copy(const std::string& src, const std::string& dest);

private:
    void produce(const std::string& src);
    void consume(const std::string& dest);

    CircularBufferPool _buffer_pool;

    bool _finished;
    boost::interprocess::managed_shared_memory _managed_shm;
    boost::interprocess::interprocess_mutex _mtx;
    boost::interprocess::interprocess_condition _cv;
};

#endif
