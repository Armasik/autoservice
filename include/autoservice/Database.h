#pragma once
#include <iostream>
#include <string>
extern "C" {
#include "sqlite3.h"
}

namespace autoservice {

    // Singleton
    class Database {
    private:
        sqlite3* db;
        static inline Database* inst = nullptr;

        // Сonstructor
        Database() {
            int exit = sqlite3_open("autoservice.db", &db);
            if (exit != SQLITE_OK) {
                std::cerr << "Error opening DB: " << sqlite3_errmsg(db) << "\n";
            }
            else {
                std::cout << "Database opened successfully!\n";
                createTables();
            }
        }

        void createTables() {
            std::string sql = "CREATE TABLE IF NOT EXISTS cars ("
                "id INTEGER PRIMARY KEY AUTOINCREMENT,"
                "vin TEXT NOT NULL,"
                "brand TEXT NOT NULL,"
                "model TEXT NOT NULL,"
                "year INTEGER,"
                "mileage INTEGER);";
            char* errMsg = nullptr;
            int exit = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
            if (exit != SQLITE_OK) {
                std::cerr << "Error creating table: " << errMsg << "\n";
                sqlite3_free(errMsg);
            }
        }

    public:
        // Delete copy
        Database(const Database&) = delete;
        void operator=(const Database&) = delete;

        static Database* getInstance() {
            if (inst == nullptr) {
                inst = new Database();
            }
            return inst;
        }

        // DB
        void addCar(const std::string& vin, const std::string& brand, const std::string& model, int year, int mileage) {
            std::string sql = "INSERT INTO cars (vin, brand, model, year, mileage) VALUES ('" +
                vin + "', '" + brand + "', '" + model + "', " +
                std::to_string(year) + ", " + std::to_string(mileage) + ");";
            char* errMsg = nullptr;
            int exit = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &errMsg);
            if (exit != SQLITE_OK) {
                std::cerr << "Error inserting car: " << errMsg << "\n";
                sqlite3_free(errMsg);
            }
            else {
                std::cout << "Car saved to DB successfully.\n";
            }
        }

        ~Database() {
            sqlite3_close(db);
        }
    };

}