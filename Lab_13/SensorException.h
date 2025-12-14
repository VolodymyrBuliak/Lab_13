#ifndef SENSOREXCEPTION_H
#define SENSOREXCEPTION_H

#include <exception>
#include <string>

class SensorException : public std::exception {
private:
    std::string message;
public:
    SensorException(const std::string& msg) : message(msg) {}

    const char* what() const noexcept override {
        return message.c_str();
    }
};

#endif