#include "CmdArgsParser.h"

CmdArgsParser::CmdArgsParser(int argc, char* argv[])
{
    for (size_t i = 1; i < argc; i++)
    {
        if (source.empty())
        {
            source = get(argv[i], source_tokens);
        }

        if (destination.empty())
        {
            destination = get(argv[i], destination_tokens);
        }

        if (shared_memory_name.empty())
        {
            shared_memory_name = get(argv[i], shared_memory_name_tokens);
        }
    }
}
