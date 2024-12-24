#ifndef SHARED_SYNC_DATA_H
#define SHARED_SYNC_DATA_H

#include <boost/interprocess/sync/interprocess_condition.hpp>
#include <boost/interprocess/sync/interprocess_mutex.hpp>

class SharedSyncData
{
public:
    SharedSyncData() : is_produced(false), is_consumer_created(false)
    {
    }

    boost::interprocess::interprocess_mutex mutex;
    boost::interprocess::interprocess_condition condition_var;
    bool is_produced;
    bool is_consumer_created;
};

#endif
