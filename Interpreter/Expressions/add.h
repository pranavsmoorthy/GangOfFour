#ifndef ADD_H_
#define ADD_H_

#include "expression.h"
#include <memory>

class AddExpression : public Expression {
    private:
        std::unique_ptr<Expression> left_;
        std::unique_ptr<Expression> right_;

    public:
        AddExpression(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right) {
            left_ = std::move(left);
            right_ = std::move(right);
        }

        int Interpret() const {
            return (left_ -> Interpret()) + (right_ -> Interpret());
        }
};

#endif