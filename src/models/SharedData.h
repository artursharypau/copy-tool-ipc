#include <boost/interprocess/sync/interprocess_condition.hpp>
#include <boost/interprocess/sync/interprocess_mutex.hpp>

class SharedData
{
public:
    SharedData() : is_produced(false), is_consumed(false)
    {
    }

    boost::interprocess::interprocess_mutex mutex;
    boost::interprocess::interprocess_condition condition_var;
    bool is_produced;
    bool is_consumed;
};