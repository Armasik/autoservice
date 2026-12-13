#include <iostream>
#include "autoservice/CarFactory.h"
#include "autoservice/Owner.h"
#include "autoservice/ServiceWork.h"
#include "autoservice/Part.h"
#include "autoservice/Order.h"
#include "autoservice/Database.h"

using namespace autoservice;

int main() {
    std::cout << "Autoservice System\n\n";

    // DB
    Database* db = Database::getInstance();

    try {
        auto myCar = CarFactory::createCar("truck", "VIN999", "Volvo", "FH16", 2021, 150000);

        // Save to DB
        db->addCar(myCar->getVin(), myCar->getBrand(), myCar->getModel(), myCar->getYear(), myCar->getMileage());

        Order myOrder(std::move(myCar));
        myOrder.addWork(std::make_unique<MaintenanceWork>("Oil change", 2000.0));
        myOrder.addWork(std::make_unique<RepairWork>("Brake replacement", 5000.0));
        myOrder.addPart(Part("Oil filter", 500.0, 1));
        myOrder.addPart(Part("Brake pads", 3000.0, 2));
        myOrder.print();

    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    return 0;
}