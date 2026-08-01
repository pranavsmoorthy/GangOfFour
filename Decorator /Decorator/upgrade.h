#ifndef UPGRADE_H_
#define UPGRADE_H_

#include "../Component/base.h"

#include <string>
#include <memory>

class Upgrade : public BaseSuit {
    protected:
        std::unique_ptr<BaseSuit> suit_;

    public:
        Upgrade() {
            suit_ = nullptr;
        }
        
        Upgrade(std::unique_ptr<BaseSuit> suit) {
            suit_ = std::move(suit);
        }

        virtual std::string GetDescription() const override {
            return suit_ -> GetDescription();
        }

        virtual int GetArmorRating() const override {
            return suit_ -> GetArmorRating();
        }
};

#endif