#pragma once

#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class StorageLocation {
public:
    StorageLocation(std::string zone, std::string shelf)
        : zone_{ std::move(zone) },
        shelf_{ std::move(shelf) } {
    }

    const std::string& zone() const noexcept {
        return zone_;
    }

    const std::string& shelf() const noexcept {
        return shelf_;
    }

    std::string toString() const {
        return zone_ + ", полиця " + shelf_;
    }

private:
    std::string zone_;
    std::string shelf_;
};

class StockItem {
public:
    StockItem(std::string code,
        std::string name,
        std::string manufacturer,
        std::string expiryDate,
        StorageLocation location)
        : code_{ std::move(code) },
        name_{ std::move(name) },
        manufacturer_{ std::move(manufacturer) },
        expiryDate_{ std::move(expiryDate) },
        location_{ std::move(location) } {
    }

    virtual ~StockItem() = default;

    const std::string& code() const noexcept {
        return code_;
    }

    const std::string& name() const noexcept {
        return name_;
    }

    const std::string& manufacturer() const noexcept {
        return manufacturer_;
    }

    const std::string& expiryDate() const noexcept {
        return expiryDate_;
    }

    const StorageLocation& location() const noexcept {
        return location_;
    }

    virtual std::string kind() const {
        return "Товарна позиція";
    }

    virtual std::string details() const {
        return {};
    }

    virtual bool requiresPrescription() const noexcept {
        return false;
    }

    virtual void describe() const {
        std::cout << kind()
            << ": " << name_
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
    PrescriptionDrug(std::string code,
        std::string name,
        std::string manufacturer,
        std::string expiryDate,
        StorageLocation location,
        std::string activeSubstance,
        std::string dosage)
        : StockItem{
              std::move(code),
              std::move(name),
              std::move(manufacturer),
              std::move(expiryDate),
              std::move(location) },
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

    inline static int destroyedCount = 0;

private:
    std::string activeSubstance_;
    std::string dosage_;
};

class HygieneProduct final : public StockItem {
public:
    HygieneProduct(std::string code,
        std::string name,
        std::string manufacturer,
        std::string expiryDate,
        StorageLocation location,
        std::string purpose,
        int volumeMl)
        : StockItem{
              std::move(code),
              std::move(name),
              std::move(manufacturer),
              std::move(expiryDate),
              std::move(location) },
              purpose_{ std::move(purpose) },
              volumeMl_{ volumeMl } {
    }

    ~HygieneProduct() override {
        ++destroyedCount;
    }

    using StockItem::describe;

    std::string kind() const override {
        return "Безрецептурний засіб гігієни";
    }

    std::string details() const override {
        return "призначення: " + purpose_
            + ", об'єм: " + std::to_string(volumeMl_) + " мл";
    }

    inline static int destroyedCount = 0;

private:
    std::string purpose_;
    int volumeMl_;
};

inline void printCard(const StockItem& item) {
    item.describe();
}

inline void byValue(StockItem item) {
    std::cout << "Після зрізання: "
        << item.kind() << ", "
        << item.name() << '\n';
}

inline void byReference(const StockItem& item) {
    std::cout << "Через посилання на базу: "
        << item.kind() << ", "
        << item.name() << '\n';
}

class PharmacyWarehouse {
public:
    void add(std::unique_ptr<StockItem> item) {
        if (!item) {
            throw std::invalid_argument(
                "Не можна додати порожній товар"
            );
        }

        items_.push_back(std::move(item));
    }

    std::size_t size() const noexcept {
        return items_.size();
    }

    const StockItem& at(std::size_t index) const {
        if (index >= items_.size()) {
            throw std::out_of_range(
                "Індекс поза межами складу"
            );
        }

        return *items_[index];
    }

    std::vector<const StockItem*> expiringBy(
        const std::string& date
    ) const {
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