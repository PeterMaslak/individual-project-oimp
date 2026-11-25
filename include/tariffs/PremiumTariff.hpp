#pragma once

#include "tariffs/Tariff.hpp"
#include <ostream>
#include <stdexcept>

namespace mobile {

/**
 *  Премиум-тариф с расширенным пакетом услуг и роумингом.
 */
class PremiumTariff final : public Tariff {
public:
    PremiumTariff(std::string name,
                  double monthlyFee,
                  int minutes,
                  int gigabytes,
                  bool roamingIncluded,
                  int prioritySupportSpeedMbps)
        : Tariff(std::move(name), monthlyFee, minutes, gigabytes),
          roamingIncluded_(roamingIncluded),
          prioritySupportSpeedMbps_(prioritySupportSpeedMbps) {
        if (prioritySupportSpeedMbps_ <= 0) {
            throw std::invalid_argument("Priority speed must be positive");
        }
    }

    bool hasRoamingIncluded() const noexcept { return roamingIncluded_; }
    int getPrioritySupportSpeedMbps() const noexcept { return prioritySupportSpeedMbps_; }

    TariffCategory getCategory() const noexcept override {
        return TariffCategory::Premium;
    }

    double calculateTotalCost(int activeUsers = 1) const override {
        if (activeUsers < 1) {
            throw std::invalid_argument("Active users count must be at least 1");
        }
        const double discount = (activeUsers >= 3) ? 0.95 : 1.0;
        return getMonthlyFee() * static_cast<double>(activeUsers) * discount;
    }

    void printDetails(std::ostream& os) const override {
        os << "[" << toString(getCategory()) << "] " << getName()
           << " | Fee: " << getMonthlyFee()
           << " | Min: " << getMinutes()
           << " | GB: " << getGigabytes()
           << " | Roaming: " << (roamingIncluded_ ? "yes" : "no")
           << " | Speed: " << prioritySupportSpeedMbps_ << " Mbps";
    }

private:
    bool roamingIncluded_;
    int prioritySupportSpeedMbps_;
};

} 
