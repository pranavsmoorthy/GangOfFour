#ifndef SPACE_H_
#define SPACE_H_

#include <string>

class BaseSuit {
    public:
        virtual ~BaseSuit() = 0;
        virtual std::string GetDescription() const = 0;
        virtual int GetArmorRating() const = 0;
};

BaseSuit::~BaseSuit() = default;

#endif