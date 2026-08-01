#ifndef LEGACY_H_
#define LEGACY_H_

#include <string>

class LegacyRadio {
    public:
        std::string TransmitAnalog(const std::string& data) {
            return "Analog data: " + data;
        }
};

#endif