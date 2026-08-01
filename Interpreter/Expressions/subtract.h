#ifndef SUBTRACT_H_
#define SUBTRACT_H_

#include "expression.h"
#include <memory>

class SubtractExpression : public Expression {
    private:
        std::unique_ptr<Expression> left_;
        std::unique_ptr<Expression> right_;

    public:
        SubtractExpression(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right) {
            left_ = std::move(left);
            right_ = std::move(right);
        }

        int Interpret() const {
            return (left_ -> Interpret()) - (right_ -> Interpret());
        }
};

#endif