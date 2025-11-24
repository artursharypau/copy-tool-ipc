#ifndef CMD_ARG_PARSER_H
#define CMD_ARG_PARSER_H

#include <array>
#include <string>

class CmdArgsParser
{
public:
    CmdArgsParser(int argc, char* argv[]);

    const std::string& get_source() const noexcept
    {
        return source;
    }

    const std::string& get_destination() const noexcept
    {
        return destination;
    }

    const std::string& get_shared_memory_name() const noexcept
    {
        return shared_memory_name;
    }

private:
    constexpr static const char delimiter = '=';

    const std::array<std::string, 3> source_tokens = {"source=", "src=", "s="};
    const std::array<std::string, 3> destination_tokens = {"destination=", "dest=", "d="};
    const std::array<std::string, 4> shared_memory_name_tokens = {"shared_memory_name=", "shared-memory-name=", "sharedMemoryName=", "smn="};

    std::string source;
    std::string destination;
    std::string shared_memory_name;

    /**
     * @brief Extracts a substring from the given argument based on the provided tokens.
     *
     * This method searches for any of the specified tokens within the given argument.
     * If a token is found, it extracts the substring that follows the delimiter.
     *
     * @tparam Size The size of the tokens array.
     * @param arg The argument string to search within.
     * @param tokens An array of tokens to search for within the argument.
     * @return A substring that follows the delimiter if a token is found, otherwise an empty string.
     */
    template <std::size_t Size>
    std::string get(const std::string_view arg, const std::array<std::string, Size> tokens) const
    {
        std::string output;

        for (size_t i = 0; i < tokens.size(); i++)
        {
            if (arg.find(tokens[i]) != std::string::npos)
            {
                const std::size_t delimiter_pos = arg.find(delimiter);

                output = arg.substr(delimiter_pos + 1);

                break;
            }
        }

        return output;
    }
};

#endif
