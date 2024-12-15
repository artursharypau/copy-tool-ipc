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
    }
}
