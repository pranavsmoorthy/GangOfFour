#ifndef MODERN_H_
#define MODERN_H_

#include <string>

class ModernCommInterface {
    public:
        virtual ~ModernCommInterface() = 0;
        virtual std::string SendTransmission(const std::string& message) = 0;
};

ModernCommInterface::~ModernCommInterface() = default;

#endif