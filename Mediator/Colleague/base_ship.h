#ifndef BASE_SHIP_H_
#define BASE_SHIP_H_

#include "../Mediators/tower.h"
#include <string>

class BaseShip {
    protected:
        ControlTower* tower_;
        std::string last_message_;
    
    public:
        BaseShip(ControlTower* t) {
            tower_ = t;
        }
        
        virtual ~BaseShip() = 0;

        std::string GetLastMessage() {
            return last_message_;
        }

        void Send(const std::string& event) {
            tower_ -> Notify(this, event);
        }

        virtual void Receive(const std::string& message) {
            last_message_ = message;
        }
};

BaseShip::~BaseShip() {
    delete tower_;
}

#endif