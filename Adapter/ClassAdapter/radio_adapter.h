#ifndef ADAPTER_H_
#define ADAPTER_H_

#include "legacy_radio.h"
#include "modern_comm.h"

#include <string>

class RadioAdapter : public ModernCommInterface, private LegacyRadio {
    public:
        std::string SendTransmission(const std::string& message) override {
            return "Adapted from Analog to Modern === " + TransmitAnalog(message);
        }
};

#endif