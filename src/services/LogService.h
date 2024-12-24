#ifndef LOG_SERVICE_H
#define LOG_SERVICE_H

#include <iostream>
#include <string>

class LogService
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
