#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class StorageLocation {
public:
    StorageLocation(std::string zone, std::string shelf)
        : zone_{ std::move(zone) }, shelf_{ std::move(shelf) } {
    }

    const std::string& zone() const noexcept { return zone_; }
    const std::string& shelf() const noexcept { return shelf_; }

    std::string toString() const {
        return zone_ + ", полиця " + shelf_;
    }

private:
    std::string zone_;
    std::string shelf_;
};

class StockItem {
public:
    StockItem(std::string code, std::string name, std::string manufacturer,
        std::string expiryDate, StorageLocation location)
        : code_{ std::move(code) },
        name_{ std::move(name) },
        manufacturer_{ std::move(manufacturer) },
        expiryDate_{ std::move(expiryDate) },
        location_{ std::move(location) } {
    }

    virtual ~StockItem() = default;

    const std::string& code() const noexcept { return code_; }
    const std::string& name() const noexcept { return name_; }
    const std::string& manufacturer() const noexcept { return manufacturer_; }
    const std::string& expiryDate() const noexcept { return expiryDate_; }
    const StorageLocation& location() const noexcept { return location_; }

    virtual std::string kind() const {
        return "Товарна позиція";
    }

    virtual std::string details() const {
        return "";
    }

    virtual bool requiresPrescription() const noexcept {
        return false;
    }

    virtual void describe() const {
        std::cout << kind() << ": " << name_
            << ", код " << code_
            << ", виробник: " << manufacturer_
            << ", придатний до: " << expiryDate_
            << ", місце: " << location_.toString();

        const std::string extra = details();
        if (!extra.empty()) {
            std::cout << ", " << extra;
        }
        std::cout << '\n';
    }

    void describe(int width) const {
        std::cout << "Картка шириною " << width << ": ";
        describe();
    }

private:
    std::string code_;
    std::string name_;
    std::string manufacturer_;
    std::string expiryDate_;
    StorageLocation location_;
};

class PrescriptionDrug final : public StockItem {
public:
    PrescriptionDrug(std::string code, std::string name,
        std::string manufacturer, std::string expiryDate,
        StorageLocation location, std::string activeSubstance,
        std::string dosage)
        : StockItem{ std::move(code), std::move(name), std::move(manufacturer),
                    std::move(expiryDate), std::move(location) },
        activeSubstance_{ std::move(activeSubstance) },
        dosage_{ std::move(dosage) } {
    }

    ~PrescriptionDrug() override {
        ++destroyedCount;
    }

    using StockItem::describe;

    std::string kind() const override {
        return "Рецептурний препарат";
    }

    std::string details() const override {
        return "діюча речовина: " + activeSubstance_
            + ", дозування: " + dosage_;
    }

    bool requiresPrescription() const noexcept override {
        return true;
    }

    static inline int destroyedCount = 0;

private:
    std::string activeSubstance_;
    std::string dosage_;
};

class HygieneProduct final : public StockItem {
public:
    HygieneProduct(std::string code, std::string name,
        std::string manufacturer, std::string expiryDate,
        StorageLocation location, std::string purpose,
        int volumeMl)
        : StockItem{ std::move(code), std::move(name), std::move(manufacturer),
                    std::move(expiryDate), std::move(location) },
        purpose_{ std::move(purpose) },
        volumeMl_{ volumeMl } {
    }

    using StockItem::describe;

    std::string kind() const override {
        return "Безрецептурний засіб гігієни";
    }

    std::string details() const override {
        return "призначення: " + purpose_
            + ", об'єм: " + std::to_string(volumeMl_) + " мл";
    }

private:
    std::string purpose_;
    int volumeMl_;
};

void printCard(const StockItem& item) {
    item.describe();
}

void byValue(StockItem item) {
    std::cout << "Після зрізання: " << item.kind()
        << ", " << item.name() << '\n';
}

void byReference(const StockItem& item) {
    std::cout << "Через посилання на базу: " << item.kind()
        << ", " << item.name() << '\n';
}

class PharmacyWarehouse {
public:
    void add(std::unique_ptr<StockItem> item) {
        if (!item) {
            throw std::invalid_argument("Не можна додати порожній товар");
        }
        items_.push_back(std::move(item));
    }

    std::size_t size() const noexcept {
        return items_.size();
    }

    const StockItem& at(std::size_t index) const {
        if (index >= items_.size()) {
            throw std::out_of_range("Індекс поза межами складу");
        }
        return *items_[index];
    }

    std::vector<const StockItem*> expiringBy(const std::string& date) const {
        std::vector<const StockItem*> result;

        for (const auto& item : items_) {
            if (item->expiryDate() <= date) {
                result.push_back(item.get());
            }
        }
        return result;
    }

    void printAll() const {
        for (const auto& item : items_) {
            item->describe();
        }
    }

private:
    std::vector<std::unique_ptr<StockItem>> items_;
};

// Вісім перевірок вимог лабораторної.
void runChecks() {
    int passed = 0;

    const auto check = [&passed](bool condition, const char* message) {
        if (!condition) {
            throw std::runtime_error(std::string{ "Перевірка не пройдена: " } + message);
        }
        ++passed;
        };

    PrescriptionDrug drug{
        "RX-101", "Амоксицилін", "Фармацевт", "2027-05-31",
        StorageLocation{"Зона A", "12"}, "амоксицилін", "500 мг"
    };

    HygieneProduct hygiene{
        "H-202", "Антисептик", "МедЗасіб", "2026-12-31",
        StorageLocation{"Зона B", "4"}, "обробка шкіри", 100
    };

    // Похідний об'єкт доступний через посилання на базу.
    const StockItem& baseRef = drug;
    check(baseRef.kind() == "Рецептурний препарат",
        "поліморфний виклик через базовий клас");

    //Геттери бази повертають дані з конструктора похідного класу.
    check(drug.code() == "RX-101" && drug.name() == "Амоксицилін",
        "геттери товарної позиції");

    // Рецептурний препарат вимагає рецепт.
    check(drug.requiresPrescription(),
        "ознака рецептурного препарату");

    // Засіб гігієни не вимагає рецепт.
    check(!hygiene.requiresPrescription(),
        "ознака безрецептурного засобу");

    PharmacyWarehouse warehouse;
    warehouse.add(std::make_unique<PrescriptionDrug>(
        "RX-101", "Амоксицилін", "Фармацевт", "2027-05-31",
        StorageLocation{ "Зона A", "12" }, "амоксицилін", "500 мг"));
    warehouse.add(std::make_unique<HygieneProduct>(
        "H-202", "Антисептик", "МедЗасіб", "2026-12-31",
        StorageLocation{ "Зона B", "4" }, "обробка шкіри", 100));

    // Колекція зберігає різні типи в порядку додавання.
    check(warehouse.size() == 2
        && warehouse.at(0).kind() == "Рецептурний препарат"
        && warehouse.at(1).kind() == "Безрецептурний засіб гігієни",
        "різні типи та порядок у колекції");

    // Вибірка за терміном придатності працює для обох похідних типів.
    check(warehouse.expiringBy("2026-12-31").size() == 1
        && warehouse.expiringBy("2027-12-31").size() == 2,
        "вибірка за терміном придатності");

    // Віртуальний деструктор дозволяє видалити препарат через базовий тип.
    const int before = PrescriptionDrug::destroyedCount;
    std::unique_ptr<StockItem> owned =
        std::make_unique<PrescriptionDrug>(
            "RX-303", "Тестовий препарат", "Виробник",
            "2028-01-01", StorageLocation{ "Зона C", "1" },
            "речовина", "10 мг");
    owned.reset();
    check(PrescriptionDrug::destroyedCount == before + 1,
        "виклик деструктора похідного класу");

    //Товарна позиція містить місце зберігання через композицію.
    check(drug.location().zone() == "Зона A"
        && drug.location().shelf() == "12",
        "композиція з місцем зберігання");

    std::cout << "Перевірок пройдено: " << passed << '\n';
}

int main() {
    try {
        runChecks();

        PharmacyWarehouse warehouse;
        warehouse.add(std::make_unique<PrescriptionDrug>(
            "RX-001", "Амоксицилін", "Фармацевт", "2027-05-31",
            StorageLocation{ "Зона A", "12" }, "амоксицилін", "500 мг"));
        warehouse.add(std::make_unique<HygieneProduct>(
            "H-001", "Антисептик", "МедЗасіб", "2026-12-31",
            StorageLocation{ "Зона B", "4" }, "обробка шкіри", 100));

        std::cout << "\nТовари на складі:\n";
        warehouse.printAll();

        std::cout << "\nПеревірка зрізання:\n";
        byValue(warehouse.at(0));
        byReference(warehouse.at(0));

        std::cout << "\nПеревантаження describe:\n";
        const PrescriptionDrug sample{
            "RX-999", "Приклад", "Виробник", "2028-01-01",
            StorageLocation{"Зона C", "3"}, "речовина", "20 мг"
        };
        sample.describe();
        sample.describe(60); 

        std::cout << "\nКартки через спільну функцію:\n";
        printCard(warehouse.at(0));
        printCard(warehouse.at(1));
    }
    catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }

    return 0;
}