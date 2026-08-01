#ifndef STANDARD_H_
#define STANDARD_H_

#include "base.h"
#include <string>

class StandardSuit : public BaseSuit {
    public:
        std::string GetDescription() const override {
            return "Standard Suit";
        }

        int GetArmorRating() const override {
            return 10;
        }
};

#endif