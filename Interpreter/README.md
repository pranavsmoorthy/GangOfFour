# Problem Statement: Alien Vault Frequency Interpreter

## Background
AstroFleet linguists have uncovered an ancient, sealed alien vault on a deserted moon. The vault's lock doesn't use physical keys or digital passwords; instead, it requires a precise energy frequency to open. 

The instructions for calculating this frequency are carved into the vault door using a nested symbolic language. The language consists of basic numbers and two fundamental operations: combining (addition) and reducing (subtraction). To open the door, the ship's computer must parse and evaluate these nested expressions. Your task is to build a system to evaluate this alien grammar using the **Interpreter** design pattern.

## Objective
Design a system that represents a grammar as a set of objects (an Abstract Syntax Tree) and uses an `interpret` method to evaluate the expressions recursively.

## Requirements

### 1. The Abstract Expression
Design an interface or abstract base class named `Expression`. It must have:
* A pure virtual function `int interpret() const`
* A virtual destructor.

### 2. The Terminal Expression
Design a concrete class named `NumberExpression` that inherits from `Expression`.
* It must have a constructor that accepts an `int value`.
* Its `interpret()` method must simply return this integer value.

### 3. The Non-Terminal Expressions
Create two concrete classes that inherit from `Expression`. Because they represent operations on other expressions, they must hold pointers to their left and right operands.

* **`AddExpression`**:
  * Must have a constructor that takes ownership of two unique pointers: `AddExpression(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)`.
  * Its `interpret()` method must call `interpret()` on both the left and right operands, add the results together, and return the sum.
* **`SubtractExpression`**:
  * Must have a constructor that takes ownership of two unique pointers: `SubtractExpression(std::unique_ptr<Expression> left, std::unique_ptr<Expression> right)`.
  * Its `interpret()` method must call `interpret()` on both the left and right operands, subtract the right result from the left result, and return the difference.

*(Note: Ensure you use modern C++ features and standard `<memory>` inclusions).*

---

## Test Cases

Once you have implemented your classes, use the following `main.cpp` to verify your solution. If your implementation is correct, this program will compile and run without triggering any assertions. 

```cpp
#include <iostream>
#include <cassert>
#include <memory>

// Include your header files here

void runTests() {
    // We need to evaluate the alien code equivalent to: (15 + 10) - 7
    
    // 1. Create the terminal expressions (leaves of the tree)
    auto fifteen = std::make_unique<NumberExpression>(15);
    auto ten = std::make_unique<NumberExpression>(10);
    auto seven = std::make_unique<NumberExpression>(7);
    
    // 2. Create the non-terminal expressions, building the Abstract Syntax Tree (AST)
    // First, evaluate (15 + 10)
    auto addExpr = std::make_unique<AddExpression>(std::move(fifteen), std::move(ten));
    
    // Then, subtract 7 from the result
    auto rootExpr = std::make_unique<SubtractExpression>(std::move(addExpr), std::move(seven));
    
    // 3. Interpret the entire tree from the root
    int finalFrequency = rootExpr->interpret();
    
    // 4. Verify the result ((15 + 10) - 7 = 18)
    assert(finalFrequency == 18);
    
    std::cout << "All test cases passed successfully! You have implemented the Interpreter Pattern." << std::endl;
}

int main() {
    runTests();
    return 0;
}
```