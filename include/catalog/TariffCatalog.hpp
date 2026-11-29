#pragma once

#include "containers/TariffList.hpp"
#include "tariffs/Tariff.hpp"
#include <ostream>
#include <string>

namespace mobile {

// Параметры для поиска тарифов в каталоге
struct TariffSearchCriteria {
    bool filterByCategory = false;
    TariffCategory category = TariffCategory::Basic;

    std::string nameSubstring;

    bool hasMaxMonthlyFee = false;
    double maxMonthlyFee = 0.0;

    int minMinutes = 0;
    int minGigabytes = 0;
};

// Каталог тарифов: хранит тарифы в списке, следит за лимитом, сортирует и ищет
class TariffCatalog {
public:
    explicit TariffCatalog(int maxTariffs = 50);
    ~TariffCatalog();

    int getCount() const;
    int getMaxTariffs() const;
    bool isFull() const;

    bool addTariff(Tariff* tariff);
    void clear();

    void sortByMonthlyFee(bool ascending = true);
    TariffList<const Tariff*> search(const TariffSearchCriteria& criteria) const;
    TariffList<const Tariff*> getAllTariffs() const;
    void printAll(std::ostream& os) const;

private:
    int maxTariffs_;
    TariffList<Tariff*> tariffs_;

    static bool matchesCriteria(const Tariff& tariff, const TariffSearchCriteria& criteria);
};

} 
