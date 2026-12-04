#include <iostream>
#include <string>
#include <utility>

struct StockItem {
    explicit StockItem(std::string itemCode)
        : code{ std::move(itemCode) } {
        std::cout << "StockItem ctor\n";
    }

    virtual ~StockItem() = default;

    std::string code;
};

struct PrescriptionInfo : virtual StockItem {
    PrescriptionInfo()
        : StockItem{ "з PrescriptionInfo" } {
        std::cout << "PrescriptionInfo ctor\n";
    }
};

struct ColdStorageInfo : virtual StockItem {
    ColdStorageInfo()
        : StockItem{ "з ColdStorageInfo" } {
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

    StockItem* base = &item;
    std::cout << "—п≥льний код товару: " << base->code << '\n';

}