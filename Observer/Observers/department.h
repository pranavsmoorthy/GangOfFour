#ifndef DEPT_H_
#define DEPT_H_

#include <string>

class ShipDepartment {
    protected:
        std::string status_ = "";

    public:
        virtual ~ShipDepartment() = 0;
        virtual void Update(int threat_level) = 0;

        std::string GetStatus() {
            return status_;
        }
};

ShipDepartment::~ShipDepartment() = default;

#endif