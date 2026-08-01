#ifndef TOWER_H_
#define TOWER_H_

#include <string>

class BaseShip {
    public:
        void Send(const std::string& event);
        virtual void Receive(const std::string& message);
};

class CargoFreighter : public BaseShip {};
class StarFighter : public BaseShip {};

class ControlTower {
    private:
        CargoFreighter* freighter_;
        StarFighter* fighter_;

    public:
        ~ControlTower() {
            delete freighter_;
            delete fighter_;
        }

        void SetFreighter(CargoFreighter* f) {
            freighter_ = f;
        }

        void SetFighter(StarFighter* f) {
            fighter_ = f;
        }

        void Notify(class BaseShip* sender, const std::string& event) {
            if (sender == freighter_ && event == "RequestDocking") {
                fighter_ -> Receive("Clear bay 4");
                freighter_ -> Receive("Docking approved");
            } else if (sender == fighter_ && event == "EmergencyLaunch") {
                freighter_ -> Receive("Halt approach, fighter launching");
            }
        }
};

#endif