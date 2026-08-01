#include "legacy_radio.h"
#include "modern_comm.h"
#include "radio_adapter.h"

#include <string>
#include <memory>
#include <iostream>

int main() {
    std::unique_ptr<ModernCommInterface> sys = std::make_unique<RadioAdapter>();
    std::cout << sys -> SendTransmission("kskdkd");

    return 0;
}