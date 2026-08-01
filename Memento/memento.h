#ifndef MEMENTO_H_
#define MEMENTO_H_

#include <string>

class Core;

class CoreMemento {
    private:
        friend class Core;

        int power_level_;
        int temperature_;

    public:
        CoreMemento(int p, int t) {
            power_level_ = p;
            temperature_ = t;
        }
};

#endif