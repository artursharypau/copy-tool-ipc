#ifndef LOGGER_H
#define LOGGER_H

#include <iostream>
#include <string>

class Logger
{
public:
    void info(const std::string& message)
    {
        std::cout << "[INFO]: " << message << std::endl;
    }

    void error(const std::string& message)
    {
        std::cout << "[ERROR]: " << message << std::endl;
    }
};

#endif
