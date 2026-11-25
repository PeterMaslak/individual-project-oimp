#pragma once

#include "tariffs/Tariff.hpp"
#include <ostream>
#include <stdexcept>

namespace mobile {

/**
 *  Семейный тариф с общим пулом услуг на несколько номеров.
 */
class FamilyTariff final : public Tariff {
public:
    FamilyTariff(std::string name,
                 double monthlyFee,
                 int minutes,
                 int gigabytes,
                 int maxMembers,
                 double extraMemberFee)
        : Tariff(std::move(name), monthlyFee, minutes, gigabytes),
          maxMembers_(maxMembers),
          extraMemberFee_(extraMemberFee) {
        if (maxMembers_ < 2) {
            throw std::invalid_argument("Family tariff must allow at least 2 members");
        }
        if (!(extraMemberFee_ >= 0.0) || extraMemberFee_ > 1e6) {
            throw std::invalid_argument("Extra member fee must be non-negative");
        }
    }

    int getMaxMembers() const noexcept { return maxMembers_; }
    double getExtraMemberFee() const noexcept { return extraMemberFee_; }

    TariffCategory getCategory() const noexcept override {
        return TariffCategory::Family;
    }

    double calculateTotalCost(int activeUsers = 1) const override {
        if (activeUsers < 1 || activeUsers > maxMembers_) {
            throw std::out_of_range("Active users count is outside family limit");
        }
        const int extraLines = activeUsers - 1;
        return getMonthlyFee() + static_cast<double>(extraLines) * extraMemberFee_;
    }

    void printDetails(std::ostream& os) const override {
        os << "[" << toString(getCategory()) << "] " << getName()
           << " | Fee: " << getMonthlyFee()
           << " | Min: " << getMinutes()
           << " | GB: " << getGigabytes()
           << " | Max members: " << maxMembers_
           << " | Extra member fee: " << extraMemberFee_;
    }

private:
    int maxMembers_;
    double extraMemberFee_;
};

} 
