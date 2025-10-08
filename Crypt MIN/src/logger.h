#ifndef LOGGER_H
#define LOGGER_H

class Logger {
public:
    void log(const std::string& message);
    void error(const std::string& message);
};

#endif // LOGGER_H