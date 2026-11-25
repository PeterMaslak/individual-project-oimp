#pragma once

#include "tariffs/Tariff.hpp"
#include <ostream>
#include <stdexcept>

namespace mobile {

/**
 *  Базовый тариф для экономного использования.
 *
 * Дополнительно хранит стоимость минуты сверх пакета.
 */
class BasicTariff final : public Tariff {
public:
    BasicTariff(std::string name,
                double monthlyFee,
                int minutes,
                int gigabytes,
                double extraMinuteCost)
        : Tariff(std::move(name), monthlyFee, minutes, gigabytes),
          extraMinuteCost_(extraMinuteCost) {
        if (!(extraMinuteCost_ >= 0.0) || extraMinuteCost_ > 1e6) {
            throw std::invalid_argument("Extra minute cost must be non-negative");
        }
    }

    double getExtraMinuteCost() const noexcept { return extraMinuteCost_; }

    TariffCategory getCategory() const noexcept override {
        return TariffCategory::Basic;
    }

    double calculateTotalCost(int activeUsers = 1) const override {
        if (activeUsers < 1) {
            throw std::invalid_argument("Active users count must be at least 1");
        }
        return getMonthlyFee() * static_cast<double>(activeUsers);
    }

    void printDetails(std::ostream& os) const override {
        os << "[" << toString(getCategory()) << "] " << getName()
           << " | Fee: " << getMonthlyFee()
           << " | Min: " << getMinutes()
           << " | GB: " << getGigabytes()
           << " | Extra min: " << extraMinuteCost_;
    }

private:
    double extraMinuteCost_;
};

} 
