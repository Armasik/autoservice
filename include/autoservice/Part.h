#pragma once
#include <string>
#include <iostream>

namespace autoservice {
    // Spare part
    class Part {
    private:
        std::string nam;
        double pr;
        int quan;

    public:
        Part(std::string n, double p, int q) {
            nam = n;
            pr = p;
            quan = q;
        }

        std::string getName() const { return nam; }
        double getPrice() const { return pr; }
        int getQuantity() const { return quan; }

        double getTotalCost() const {
            return pr * quan;
        }
        void print() const {
            std::cout << "Part: " << nam << " x" << quan << " (Total: " << getTotalCost() << ")\n";
        }
    };

}