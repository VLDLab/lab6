#ifdef _WIN32
#include <windows.h>
#endif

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
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif


    ColdPrescription item;

    StockItem* base = &item;
    std::cout << "Спільний код товару: " << base->code << '\n';

}