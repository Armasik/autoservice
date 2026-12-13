#pragma once
#include <iostream>
#include <vector>
#include <memory>
#include "autoservice/Car.h"
#include "autoservice/ServiceWork.h"
#include "autoservice/Part.h"

namespace autoservice {

    // Class for service order
    class Order {
    private:
        std::unique_ptr<Car> car;
        std::vector<std::unique_ptr<ServiceWork>> work;
        std::vector<Part> par;
    public:
        Order(std::unique_ptr<Car> c) {
            car = std::move(c);
        }
        void addWork(std::unique_ptr<ServiceWork> w) {
            work.push_back(std::move(w));
        }
        void addPart(Part p) {
            par.push_back(p);
        }
        // total cast
        double calculateTotal() const {
            double total = 0;
            for (const auto& w : work) {
                total += w->calculateCost() * car->getServiceCoefficient();
            }
            for (const auto& p : par) {
                total += p.getTotalCost();
            }
            return total;
        }
        void print() const {
            std::cout << "\nService Order\n";
            car->print();
            std::cout << "Works done:\n";
            for (const auto& w : work) {
                w->print();
            }
            std::cout << "Parts used:\n";
            for (const auto& p : par) {
                p.print();
            }

            std::cout << "TOTAL COST: " << calculateTotal() << " RUB\n\n";
        }
    };

}