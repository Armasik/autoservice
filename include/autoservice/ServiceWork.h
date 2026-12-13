#pragma once
#include <string>
#include <iostream>

namespace autoservice {

    // Base class
    class ServiceWork {
    protected:
        std::string nam;
        double basePr;
    public:
        ServiceWork(std::string n, double p) {
            nam = n;
            basePr = p;
        }
        virtual ~ServiceWork() {}

        // Cost
        virtual double calculateCost() const = 0;

        virtual void print() const {
            std::cout << "Work: " << nam << " (cost: " << calculateCost() << ")\n";
        }
    };
    class MaintenanceWork : public ServiceWork {
    public:
        MaintenanceWork(std::string n, double p) : ServiceWork(n, p) {}

        double calculateCost() const override {
            return basePr; 
        }

        void print() const override {
            std::cout << "[Maintenance] " << nam << " - Price: " << calculateCost() << "\n";
        }
    };

    // Repair work
    class RepairWork : public ServiceWork {
    public:
        RepairWork(std::string n, double p) : ServiceWork(n, p) {}

        double calculateCost() const override {
            return basePr * 1.5; // Repairs cost more
        }

        void print() const override {
            std::cout << "[Repair] " << nam << " - Price: " << calculateCost() << "\n";
        }
    };

}