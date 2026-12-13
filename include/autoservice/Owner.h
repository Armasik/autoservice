#pragma once
#include <string>
#include <iostream>

namespace autoservice {

    // Class for owner
    class Owner {
    private:
        std::string fullN;
        std::string phon;

    public:
        Owner(std::string n, std::string ph) {
            fullN = n;
            phon = ph;
        }
        std::string getFullName() const { return fullN; }
        std::string getPhone() const { return phon; }

        void print() const {
            std::cout << fullN << " (phone: " << phon << ")\n";
        }
    };

}