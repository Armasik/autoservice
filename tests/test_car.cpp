#include <gtest/gtest.h>
#include <memory>

#include "autoservice/CarFactory.h"
#include "autoservice/ServiceWork.h"
#include "autoservice/Part.h"
#include "autoservice/Order.h"
#include "autoservice/Owner.h"
#include "autoservice/Database.h"

using namespace autoservice;

TEST(CarFactoryTest, CreatesDifferentCarTypesCorrectly) {
    auto passenger = CarFactory::createCar("passenger", "VIN111", "Toyota", "Camry", 2020, 50000);
    ASSERT_NE(passenger, nullptr);
    EXPECT_EQ(passenger->getVin(), "VIN111");
    EXPECT_DOUBLE_EQ(passenger->getServiceCoefficient(), 1.0);

    auto truck = CarFactory::createCar("truck", "VIN222", "Volvo", "FH16", 2021, 150000);
    ASSERT_NE(truck, nullptr);
    EXPECT_DOUBLE_EQ(truck->getServiceCoefficient(), 1.5);

    EXPECT_THROW(
        CarFactory::createCar("spaceship", "VIN000", "SpaceX", "Starship", 2024, 0),
        std::runtime_error
    );
}

TEST(ServiceWorkTest, PolymorphicCostCalculation) {
    std::unique_ptr<ServiceWork> maintenance = std::make_unique<MaintenanceWork>("Oil change", 2000.0);
    std::unique_ptr<ServiceWork> repair = std::make_unique<RepairWork>("Engine repair", 2000.0);

    EXPECT_DOUBLE_EQ(maintenance->calculateCost(), 2000.0);
    EXPECT_DOUBLE_EQ(repair->calculateCost(), 3000.0);
}

TEST(OrderTest, CalculatesTotalCostWithWorksAndParts) {
    auto truck = CarFactory::createCar("truck", "VIN999", "Volvo", "FH16", 2021, 150000);
    Order order(std::move(truck));

    order.addWork(std::make_unique<MaintenanceWork>("Oil change", 2000.0));
    order.addWork(std::make_unique<RepairWork>("Brake replacement", 5000.0));

    order.addPart(Part("Oil filter", 500.0, 1));
    order.addPart(Part("Brake pads", 3000.0, 2));

    EXPECT_DOUBLE_EQ(order.calculateTotal(), 20750.0);
}

TEST(OwnerTest, StoresAndReturnsCorrectData) {
    Owner owner("Ivan Ivanov", "+79991234567");
    EXPECT_EQ(owner.getFullName(), "Ivan Ivanov");
    EXPECT_EQ(owner.getPhone(), "+79991234567");
}

TEST(DatabaseTest, SingletonReturnsSameInstanceAndAddsCar) {
    Database* db1 = Database::getInstance();
    Database* db2 = Database::getInstance();

    ASSERT_NE(db1, nullptr);
    EXPECT_EQ(db1, db2);

    EXPECT_NO_THROW(db1->addCar("TEST_VIN_123", "Lada", "Vesta", 2022, 15000));
}
