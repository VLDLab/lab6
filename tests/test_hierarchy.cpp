#include "pharmacy.h"

#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
    int checksPassed = 0;

    void check(bool condition, const char* message) {
        if (!condition) {
            throw std::runtime_error(std::string{ "FAIL: " } + message);
        }
        ++checksPassed;
    }

    // Функція приймає посилання на базу.
    std::string kindThroughBase(const StockItem& item) {
        return item.kind();
    }

    // Перехоплює текст, який друкує describe().
    std::string describeToString(const StockItem& item, bool wide = false) {
        std::ostringstream buffer;
        auto* oldBuffer = std::cout.rdbuf(buffer.rdbuf());

        if (wide) {
            item.describe(60);
        }
        else {
            item.describe();
        }

        std::cout.rdbuf(oldBuffer);
        return buffer.str();
    }
}

int main() {
    try {
        PrescriptionDrug drug{
            "RX-1",
            "Амоксицилін",
            "Фармацевт",
            "2027-05-31",
            StorageLocation{"Зона A", "12"},
            "амоксицилін",
            "500 мг"
        };

        HygieneProduct hygiene{
            "H-1",
            "Антисептик",
            "МедЗасіб",
            "2026-12-31",
            StorageLocation{"Зона B", "4"},
            "обробка шкіри",
            100
        };

        // 1. Похідний об'єкт приймається функцією з параметром-базою.
        check(
            kindThroughBase(drug) == "Рецептурний препарат",
            "передавання похідного об'єкта через посилання на базу"
        );

        // 2. Геттери бази повертають значення з конструктора похідного класу.
        check(
            drug.code() == "RX-1"
            && drug.name() == "Амоксицилін"
            && drug.manufacturer() == "Фармацевт"
            && drug.expiryDate() == "2027-05-31",
            "геттери базового класу"
        );

        // 3. Похідні класи мають різну поведінку щодо рецепта.
        check(
            drug.requiresPrescription()
            && !hygiene.requiresPrescription(),
            "ознака рецептурного та безрецептурного товару"
        );

        PharmacyWarehouse warehouse;

        warehouse.add(std::make_unique<PrescriptionDrug>(
            "RX-1",
            "Амоксицилін",
            "Фармацевт",
            "2027-05-31",
            StorageLocation{ "Зона A", "12" },
            "амоксицилін",
            "500 мг"
        ));

        warehouse.add(std::make_unique<HygieneProduct>(
            "H-1",
            "Антисептик",
            "МедЗасіб",
            "2026-12-31",
            StorageLocation{ "Зона B", "4" },
            "обробка шкіри",
            100
        ));

        // 4. Колекція зберігає різні типи у порядку додавання.
        check(
            warehouse.size() == 2
            && warehouse.at(0).kind() == "Рецептурний препарат"
            && warehouse.at(1).kind()
            == "Безрецептурний засіб гігієни",
            "різні динамічні типи та порядок у колекції"
        );

        // 5. Вибірка за терміном придатності знаходить обидва типи.
        const auto expiringItems = warehouse.expiringBy("2027-12-31");

        check(
            expiringItems.size() == 2
            && expiringItems[0]->kind() == "Рецептурний препарат"
            && expiringItems[1]->kind()
            == "Безрецептурний засіб гігієни",
            "вибірка за терміном придатності для обох типів"
        );

        // 6. Перевіряємо звичайне перевантаження describe().
        const auto regularDescription = describeToString(drug);

        check(
            regularDescription.find("Рецептурний препарат")
            != std::string::npos,
            "звичайне перевантаження describe()"
        );

        // 7. Перевіряємо перевантаження describe(int).
        const auto wideDescription = describeToString(drug, true);

        check(
            wideDescription.find("Картка шириною 60")
            != std::string::npos,
            "перевантаження describe(int) доступне через using"
        );

        // 8. Віртуальний деструктор викликає деструктор похідного класу
        // при видаленні об'єкта через вказівник на базу.
        const int drugsBeforeSingleDelete =
            PrescriptionDrug::destroyedCount;

        std::unique_ptr<StockItem> owned =
            std::make_unique<PrescriptionDrug>(
                "RX-2",
                "Тестовий препарат",
                "Виробник",
                "2028-01-01",
                StorageLocation{ "Зона C", "1" },
                "речовина",
                "10 мг"
            );

        owned.reset();

        check(
            PrescriptionDrug::destroyedCount
            == drugsBeforeSingleDelete + 1,
            "віртуальний деструктор при видаленні через базу"
        );

        // 9. Знищення каталогу має знищити всі товари, які він зберігає.
        const int drugsBeforeCatalogDelete =
            PrescriptionDrug::destroyedCount;
        const int hygieneBeforeCatalogDelete =
            HygieneProduct::destroyedCount;

        {
            PharmacyWarehouse temporaryWarehouse;

            temporaryWarehouse.add(std::make_unique<PrescriptionDrug>(
                "RX-3",
                "Препарат для тесту каталогу",
                "Виробник",
                "2028-02-01",
                StorageLocation{ "Зона D", "1" },
                "речовина",
                "20 мг"
            ));

            temporaryWarehouse.add(std::make_unique<HygieneProduct>(
                "H-2",
                "Засіб для тесту каталогу",
                "Виробник",
                "2028-02-01",
                StorageLocation{ "Зона D", "2" },
                "гігієна",
                50
            ));
        }

        check(
            PrescriptionDrug::destroyedCount
            == drugsBeforeCatalogDelete + 1
            && HygieneProduct::destroyedCount
            == hygieneBeforeCatalogDelete + 1,
            "знищення каталогу звільняє всі товари"
        );

        // 10. Товарна позиція містить місце зберігання через композицію.
        check(
            drug.location().zone() == "Зона A"
            && drug.location().shelf() == "12",
            "композиція з місцем зберігання"
        );

        // 11. Колекція відхиляє порожній unique_ptr.
        bool nullRejected = false;

        try {
            warehouse.add(nullptr);
        }
        catch (const std::invalid_argument&) {
            nullRejected = true;
        }

        check(nullRejected, "відхилення порожнього вказівника");

        std::cout << "Успішно пройдено перевірок: "
            << checksPassed << '\n';

        return 0;
    }
    catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}