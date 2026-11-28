#include "catalog/TariffCatalog.hpp"
#include "tariffs/BasicTariff.hpp"
#include "tariffs/FamilyTariff.hpp"
#include "tariffs/PremiumTariff.hpp"
#include <iostream>

int main() {
    using namespace mobile;

    // Создаём каталог с ограничением максимум 5 тарифов
    TariffCatalog catalog(5);

    catalog.addTariff(new PremiumTariff("Unlim Pro", 39.90, 1000, 120, true, 300));
    catalog.addTariff(new BasicTariff("Start Mini", 12.50, 200, 15, 0.15));
    catalog.addTariff(new FamilyTariff("Family Together", 29.00, 600, 80, 4, 7.50));
    catalog.addTariff(new BasicTariff("Economy Talk", 8.00, 300, 5, 0.20));

    std::cout << "Все тарифы:\n";
    catalog.printAll(std::cout);

    std::cout << "\nСортировка по абонплате (по возрастанию):\n";
    catalog.sortByMonthlyFee(true);
    catalog.printAll(std::cout);

    std::cout << "\nПоиск (от 20 ГБ и абонплата до 35):\n";
    TariffSearchCriteria criteria;
    criteria.minGigabytes = 20;
    criteria.hasMaxMonthlyFee = true;
    criteria.maxMonthlyFee = 35.0;

    TariffList<const Tariff*> found = catalog.search(criteria);
    for (TariffList<const Tariff*>::ConstIterator it = found.begin(); it != found.end(); ++it) {
        if (*it != nullptr) {
            (*it)->printDetails(std::cout);
            std::cout << "\n";
        }
    }

    return 0;
}
