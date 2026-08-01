#ifndef SENSOR_H_
#define SENSOR_H_

#include "Observers/department.h"
#include <unordered_set>

class SensorArray {
    private:
        int current_threat_ = 0;
        std::unordered_set<ShipDepartment*> observers_;

    public:
        ~SensorArray() {
            for (ShipDepartment* s : observers_) {
                delete s;
                s = nullptr;
                observers_.erase(s);
            }
        }

        void Attach(ShipDepartment* dept) {
            observers_.insert(dept);
        }

        void Detach(ShipDepartment* dept) {
            observers_.erase(dept);
        }

        void Notify() {
            for (ShipDepartment* s : observers_) {
                s -> Update(current_threat_);
            }
        }

        void SetThreatLevel(int level) {
            current_threat_ = level;
            Notify();
        }
};

#endif