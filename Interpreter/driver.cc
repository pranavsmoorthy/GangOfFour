#include "Expressions/expression.h"
#include "Expressions/number.h"
#include "Expressions/add.h"
#include "Expressions/subtract.h"

#include <iostream>
#include <memory>

int main() {
    auto fifteen = std::make_unique<NumberExpression>(15);
    auto ten = std::make_unique<NumberExpression>(10);
    auto seven = std::make_unique<NumberExpression>(7);

    auto addExpr = std::make_unique<AddExpression>(std::move(fifteen), std::move(ten));
    auto rootExpr = std::make_unique<SubtractExpression>(std::move(addExpr), std::move(seven));

    std::cout << rootExpr -> Interpret();
    
    return 0;
}