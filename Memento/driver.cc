#include "core.h"
#include "diagnostic.h"
#include "memento.h"

#include <iostream>
#include <memory>
#include <string>
#include <vector>

int main() {
    Core core;
    DiagnosticSystem diagnostic;

    core.SetParameters(10, 100);
    std::cout << core.GetStatus() << std::endl;

    diagnostic.Backup(core);

    core.SetParameters(50, 500);
    std::cout << core.GetStatus() << std::endl;

    diagnostic.Backup(core);

    core.SetParameters(120, 2000);
    std::cout << core.GetStatus() << std::endl;

    diagnostic.Undo(core);
    std::cout << core.GetStatus() << std::endl;

    diagnostic.Undo(core);
    std::cout << core.GetStatus() << std::endl;

    diagnostic.Undo(core);
    std::cout << core.GetStatus() << std::endl;

    return 0;
}