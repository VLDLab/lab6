#include <iostream>
#include <string>
#include <utility>

struct StockItem {
    explicit StockItem(std::string code)
        : code{ std::move(code) } {
        std::cout << "StockItem ctor\n";
    }

    virtual ~StockItem() = default;
    std::string code;
};

struct PrescriptionInfo : virtual StockItem {
    PrescriptionInfo()
        : StockItem{ "from prescription" } {
        std::cout << "PrescriptionInfo ctor\n";
    }
};

struct ColdStorageInfo : virtual StockItem {
    ColdStorageInfo()
        : StockItem{ "from cold storage" } {
        std::cout << "ColdStorageInfo ctor\n";
    }
};

struct ColdPrescription final : PrescriptionInfo, ColdStorageInfo {
    ColdPrescription()
        : StockItem{ "RX-COLD-1" } {
        std::cout << "ColdPrescription ctor\n";
    }
};

int main() {
    ColdPrescription item;

    StockItem* commonBase = &item;
    std::cout << "—п≥льний код товару: " << commonBase->code << '\n';

}