#pragma once

#include <ostream>
#include <stdexcept>
#include <string>

namespace mobile {

enum class TariffCategory {
    Basic,
    Premium,
    Family
};

inline std::string toString(TariffCategory category) {
    switch (category) {
        case TariffCategory::Basic:
            return "Basic";
        case TariffCategory::Premium:
            return "Premium";
        case TariffCategory::Family:
            return "Family";
    }
    return "Unknown";
}
class Tariff {
public:
    Tariff(std::string name, double monthlyFee, int minutes, int gigabytes)
        : name_(std::move(name)),
          monthlyFee_(monthlyFee),
          minutes_(minutes),
          gigabytes_(gigabytes) {
        validate();
    }

    virtual ~Tariff() = default;

    const std::string& getName() const noexcept { return name_; }
    double getMonthlyFee() const noexcept { return monthlyFee_; }
    int getMinutes() const noexcept { return minutes_; }
    int getGigabytes() const noexcept { return gigabytes_; }
    void setMonthlyFee(double fee) {
        if (!(fee >= 0.0) || fee > 1e9) {
            throw std::invalid_argument("Monthly fee must be a valid non-negative number");
        }
        monthlyFee_ = fee;
    }
    virtual TariffCategory getCategory() const noexcept = 0;
    virtual double calculateTotalCost(int activeUsers = 1) const = 0;
    virtual void printDetails(std::ostream& os) const = 0;

private:
    std::string name_;
    double monthlyFee_;
    int minutes_;
    int gigabytes_;

    void validate() const {
        if (name_.empty()) {
            throw std::invalid_argument("Tariff name cannot be empty");
        }
        if (!(monthlyFee_ >= 0.0) || monthlyFee_ > 1e9) {
            throw std::invalid_argument("Monthly fee must be non-negative");
        }
        if (minutes_ < 0) {
            throw std::invalid_argument("Minutes cannot be negative");
        }
        if (gigabytes_ < 0) {
            throw std::invalid_argument("Gigabytes cannot be negative");
        }
    }
};

}
