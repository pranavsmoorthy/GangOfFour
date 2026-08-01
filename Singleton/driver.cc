#include "core.h"

#include <iostream>
#include <memory>

int main() {
    AstroNavCore::GetInstance() -> GetDestination();
    return 0;
}