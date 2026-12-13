#pragma once
#include <string>
#include <memory>
#include "autoservice/Car.h"

namespace autoservice {

    // Factory
    class CarFactory {
    public:
        static std::unique_ptr<Car> createCar(const std::string& type,
            const std::string& v,
            const std::string& b,
            const std::string& m,
            int y,
            int mill) {
            if (type == "passenger") {
                return std::make_unique<PassengerCar>(v, b, m, y, mill, 5);
            }
            else if (type == "truck") {
                return std::make_unique<Truck>(v, b, m, y, mill, 10.0);
            }
            throw std::runtime_error("Unknown car type");
        }
    };

} 