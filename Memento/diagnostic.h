#ifndef DIAGNOSTIC_H_
#define DIAGNOSTIC_H_

#include "core.h"
#include "memento.h"

#include <memory>
#include <string>
#include <vector>

class DiagnosticSystem {
    private:
        std::vector<std::unique_ptr<CoreMemento>> history;

    public:
        void Backup(Core& core) {
            history.push_back(core.Save());
        }

        void Undo(Core& core) {
            if (!history.empty()) {
                core.Restore(history.back().get());
                history.pop_back();
            }
        }
};

#endif