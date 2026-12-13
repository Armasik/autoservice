#pragma once
#include <string>
#include <iostream>
#include <stdexcept>

namespace autoservice {

    class Car {
    protected:
        std::string vin;
        std::string br;
        std::string mod;
        int ye;
        int mileag;

    public:
        Car(std::string v, std::string b, std::string m, int y, int mill) {
            vin = v;
            br = b;
            mod = m;
            ye = y;
            setMileage(mill);
        }

        virtual ~Car() {}

        std::string getVin() const { return vin; }
        std::string getBrand() const { return br; }
        std::string getModel() const { return mod; }
        int getYear() const { return ye; }
        int getMileage() const { return mileag; }

        void setMileage(int mill) {
            if (mill < 0) {
                throw std::invalid_argument("Mileage cannot be negative");
            }
            mileag = mill;
        }

        virtual std::string getType() const = 0;
        virtual double getServiceCoefficient() const = 0;
        virtual void print() const {
            std::cout << "[" << getType() << "] " << br << " " << mod
                << " (" << ye << "), VIN: " << vin
                << ", mileage: " << mileag << " km";
        }
    };

    class PassengerCar : public Car {
    private:
        int seats;

    public:
        PassengerCar(std::string v, std::string b, std::string m, int y, int mill, int s)
            : Car(v, b, m, y, mill) {
            seats = s;
        }

        std::string getType() const override { return "Passenger"; }
        double getServiceCoefficient() const override { return 1.0; }

        void print() const override {
            Car::print();
            std::cout << ", seats: " << seats << "\n";
        }
    };

    class Truck : public Car {
    private:
        double capacityTons;

    public:
        Truck(std::string v, std::string b, std::string m, int y, int mill, double cap)
            : Car(v, b, m, y, mill) {
            capacityTons = cap;
        }

        std::string getType() const override { return "Truck"; }
        double getServiceCoefficient() const override { return 1.5; }

        void print() const override {
            Car::print();
            std::cout << ", capacity: " << capacityTons << " t\n";
        }
    };

}