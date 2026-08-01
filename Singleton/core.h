#ifndef CORE_H_
#define CORE_H_

#include <string>
#include <memory>

class AstroNavCore {
    private:
        static std::unique_ptr<AstroNavCore> instance_;
        std::string destination_ = "Earth";

        AstroNavCore() = default;

    public:
        AstroNavCore() = delete;
        AstroNavCore(const AstroNavCore& other) = delete;
        AstroNavCore& operator=(const AstroNavCore& other) = delete;

        static std::unique_ptr<AstroNavCore> GetInstance() {
            if (instance_ == nullptr) {
                instance_ = std::make_unique<AstroNavCore>();
            }

            return std::move(instance_);
        }

        void SetDestination(const std::string& d) {
            destination_ = d;
        }

        std::string GetDestination() {
            return destination_;
        }
};


#endif