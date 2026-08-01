#ifndef NUMBER_H_
#define NUMBER_H_

#include "expression.h"

class NumberExpression : public Expression {
    private:
        int value_;

    public:
        NumberExpression(int v) {
            value_ = v;
        }

        int Interpret() const {
            return value_;
        }
};

#endif