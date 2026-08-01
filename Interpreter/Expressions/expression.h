#ifndef EXPRESSION_H_
#define EXPRESSION_H_

class Expression {
    public:
        virtual ~Expression() = 0;
        virtual int Interpret() const = 0;
};

Expression::~Expression() = default;

#endif