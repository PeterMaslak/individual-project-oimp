#include "catalog/TariffCatalog.hpp"
#include "logging/Logger.hpp"
#include <algorithm>
#include <iterator>
#include <stdexcept>

namespace mobile {

    TariffCatalog::TariffCatalog(int maxTariffs) : maxTariffs_(maxTariffs) {
        if (maxTariffs_ <= 0) {
            throw std::invalid_argument("Max tariffs must be positive");
        }
    }

    TariffCatalog::~TariffCatalog() {
        clear();
    }

    int TariffCatalog::getCount() const {
        return tariffs_.getSize();
    }

    int TariffCatalog::getMaxTariffs() const {
        return maxTariffs_;
    }

    bool TariffCatalog::isFull() const {
        return tariffs_.getSize() >= maxTariffs_;
    }

    bool TariffCatalog::addTariff(Tariff* tariff) {
        if (tariff == nullptr) {
            Logger::warn("Попытка добавить nullptr в каталог тарифов");
            return false;
        }
        if (isFull()) {
            Logger::warn("Каталог тарифов заполнен, добавление отклонено");
            return false;
        }
        tariffs_.pushBack(tariff);
        Logger::info("Добавлен тариф: " + tariff->getName());
        return true;
    }

    bool TariffCatalog::removeTariffByIndex(int index) {
        if (index < 0 || index >= tariffs_.getSize()) {
            Logger::warn("Некорректный индекс при удалении тарифа: " + std::to_string(index));
            return false;
        }
        Tariff* target = tariffs_.at(index);
        std::string removedName = target->getName();
        delete target;
        tariffs_.removeAt(index);
        Logger::info("Удален тариф: " + removedName);
        return true;
    }

    const Tariff* TariffCatalog::getTariffAt(int index) const {
        if (index < 0 || index >= tariffs_.getSize()) {
            return nullptr;
        }
        return tariffs_.at(index);
    }

    void TariffCatalog::clear() {
        for (TariffList<Tariff*>::Iterator it = tariffs_.begin(); it != tariffs_.end(); ++it) {
            delete* it;
        }
        tariffs_.clear();
    }

    void TariffCatalog::sortByMonthlyFee(bool ascending) {
        std::vector<Tariff*> buffer(tariffs_.begin(), tariffs_.end());

        std::sort(buffer.begin(), buffer.end(), [ascending](const Tariff* a, const Tariff* b) {
            if (ascending) {
                return a->getMonthlyFee() < b->getMonthlyFee();
            }
            return a->getMonthlyFee() > b->getMonthlyFee();
            });

        tariffs_.clear();
        for (Tariff* item : buffer) {
            tariffs_.pushBack(item);
        }
        Logger::debug("Каталог отсортирован по абонентской плате");
    }

    std::vector<const Tariff*> TariffCatalog::filterWithStl(const TariffSearchCriteria& criteria) const {
        std::vector<const Tariff*> source(tariffs_.begin(), tariffs_.end());
        std::vector<const Tariff*> result;

        std::copy_if(source.begin(), source.end(), std::back_inserter(result),
            [&criteria](const Tariff* tariff) {
                return tariff != nullptr && matchesCriteria(*tariff, criteria);
            });

        return result;
    }

    TariffList<const Tariff*> TariffCatalog::search(const TariffSearchCriteria& criteria) const {
        std::vector<const Tariff*> matched = filterWithStl(criteria);
        TariffList<const Tariff*> result;
        for (const Tariff* item : matched) {
            result.pushBack(item);
        }
        return result;
    }

    std::map<TariffCategory, int> TariffCatalog::getCategoryStatistics() const {
        std::map<TariffCategory, int> stats;
        std::for_each(tariffs_.begin(), tariffs_.end(), [&stats](const Tariff* tariff) {
            if (tariff != nullptr) {
                ++stats[tariff->getCategory()];
            }
            });
        return stats;
    }

    TariffList<const Tariff*> TariffCatalog::getAllTariffs() const {
        TariffList<const Tariff*> result;
        for (TariffList<Tariff*>::ConstIterator it = tariffs_.begin(); it != tariffs_.end(); ++it) {
            result.pushBack(*it);
        }
        return result;
    }

    void TariffCatalog::printAll(std::ostream& os) const {
        if (tariffs_.isEmpty()) {
            os << "Каталог тарифов пуст.\n";
            return;
        }
        int index = 1;
        for (TariffList<Tariff*>::ConstIterator it = tariffs_.begin(); it != tariffs_.end(); ++it) {
            os << index++ << ". ";
            (*it)->printDetails(os);
            os << "\n";
        }
    }

    bool TariffCatalog::matchesCriteria(const Tariff& tariff, const TariffSearchCriteria& criteria) {
        if (criteria.filterByCategory && tariff.getCategory() != criteria.category) {
            return false;
        }
        if (!criteria.nameSubstring.empty() &&
            tariff.getName().find(criteria.nameSubstring) == std::string::npos) {
            return false;
        }
        if (criteria.hasMaxMonthlyFee && tariff.getMonthlyFee() > criteria.maxMonthlyFee) {
            return false;
        }
        if (tariff.getMinutes() < criteria.minMinutes) {
            return false;
        }
        if (tariff.getGigabytes() < criteria.minGigabytes) {
            return false;
        }
        return true;
    }

} 