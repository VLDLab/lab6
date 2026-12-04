#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

#include "pharmacy.h"

#include <iostream>
#include <memory>

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif


    PharmacyWarehouse warehouse;

    warehouse.add(std::make_unique<PrescriptionDrug>(
        "RX-001", "Амоксицилін", "Фармацевт", "2027-05-31",
        StorageLocation{ "Зона A", "12" }, "амоксицилін", "500 мг"));

    warehouse.add(std::make_unique<HygieneProduct>(
        "H-001", "Антисептик", "МедЗасіб", "2026-12-31",
        StorageLocation{ "Зона B", "4" }, "обробка шкіри", 100));

    std::cout << "Товари на аптечному складі:\n";
    warehouse.printAll();

    std::cout << "\nКартки через спільну функцію:\n";
    printCard(warehouse.at(0));
    printCard(warehouse.at(1));

    std::cout << "\nПеревантаження describe:\n";
    const PrescriptionDrug sample{
        "RX-999", "Приклад", "Виробник", "2028-01-01",
        StorageLocation{"Зона C", "3"}, "речовина", "20 мг" };

    sample.describe();
    sample.describe(60);

    std::cout << "\nПеревірка зрізання:\n";
    byValue(warehouse.at(0));
    byReference(warehouse.at(0));

    std::cout << "\nТоварів із терміном придатності до 2026-12-31: "
        << warehouse.expiringBy("2026-12-31").size() << '\n';

    return 0;
}