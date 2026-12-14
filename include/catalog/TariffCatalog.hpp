#pragma once

#include "containers/TariffList.hpp"
#include "tariffs/Tariff.hpp"
#include <map>
#include <ostream>
#include <string>
#include <vector>

namespace mobile {

    struct TariffSearchCriteria {
        bool filterByCategory = false;
        TariffCategory category = TariffCategory::Basic;

        std::string nameSubstring;

        bool hasMaxMonthlyFee = false;
        double maxMonthlyFee = 0.0;

        int minMinutes = 0;
        int minGigabytes = 0;
    };

    class TariffCatalog {
    public:
        explicit TariffCatalog(int maxTariffs = 50);
        ~TariffCatalog();

        TariffCatalog(const TariffCatalog&) = delete;
        TariffCatalog& operator=(const TariffCatalog&) = delete;

        int getCount() const;
        int getMaxTariffs() const;
        bool isFull() const;

        bool addTariff(Tariff* tariff);
        bool removeTariffByIndex(int index);
        const Tariff* getTariffAt(int index) const;
        void clear();

        void sortByMonthlyFee(bool ascending = true);
        TariffList<const Tariff*> search(const TariffSearchCriteria& criteria) const;
        std::vector<const Tariff*> filterWithStl(const TariffSearchCriteria& criteria) const;
        std::map<TariffCategory, int> getCategoryStatistics() const;
        TariffList<const Tariff*> getAllTariffs() const;
        void printAll(std::ostream& os) const;

    private:
        int maxTariffs_;
        TariffList<Tariff*> tariffs_;

        static bool matchesCriteria(const Tariff& tariff, const TariffSearchCriteria& criteria);
    };

} 