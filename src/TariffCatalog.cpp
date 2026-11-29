#include "catalog/TariffCatalog.hpp"

namespace mobile {

TariffCatalog::TariffCatalog(int maxTariffs)
    : maxTariffs_(maxTariffs > 0 ? maxTariffs : 50), tariffs_() {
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
    // Не добавляем пустой указатель и не превышаем лимит тарифов
    if (tariff == nullptr) {
        return false;
    }
    if (tariffs_.getSize() >= maxTariffs_) {
        return false;
    }
    tariffs_.pushBack(tariff);
    return true;
}

void TariffCatalog::clear() {
    for (TariffList<Tariff*>::Iterator it = tariffs_.begin(); it != tariffs_.end(); ++it) {
        delete *it;
        *it = nullptr;
    }
    tariffs_.clear();
}

void TariffCatalog::sortByMonthlyFee(bool ascending) {
    int count = tariffs_.getSize();
    if (count < 2) {
        return;
    }


    // Сортировка обменом по абонентской плате

    for (int i = 0; i < count; ++i) {
        for (int j = 0; j + 1 < count - i; ++j) {
            Tariff* left = tariffs_.at(j);
            Tariff* right = tariffs_.at(j + 1);
            if (left == nullptr || right == nullptr) {
                continue;
            }

            bool needSwap = ascending
                ? (left->getMonthlyFee() > right->getMonthlyFee())
                : (left->getMonthlyFee() < right->getMonthlyFee());

            if (needSwap) {
                tariffs_.at(j) = right;
                tariffs_.at(j + 1) = left;
            }
        }
    }
}

TariffList<const Tariff*> TariffCatalog::search(const TariffSearchCriteria& criteria) const {
    TariffList<const Tariff*> results;
    for (TariffList<Tariff*>::ConstIterator it = tariffs_.begin(); it != tariffs_.end(); ++it) {
        const Tariff* ptr = *it;
        if (ptr != nullptr && matchesCriteria(*ptr, criteria)) {
            results.pushBack(ptr);
        }
    }
    return results;
}

TariffList<const Tariff*> TariffCatalog::getAllTariffs() const {
    TariffList<const Tariff*> results;
    for (TariffList<Tariff*>::ConstIterator it = tariffs_.begin(); it != tariffs_.end(); ++it) {
        const Tariff* ptr = *it;
        if (ptr != nullptr) {
            results.pushBack(ptr);
        }
    }
    return results;
}


void TariffCatalog::printAll(std::ostream& os) const {
    if (tariffs_.isEmpty()) {
        os << "Каталог пуст.\n";
        return;
    }

    int index = 1;
    for (TariffList<Tariff*>::ConstIterator it = tariffs_.begin(); it != tariffs_.end(); ++it) {
        const Tariff* ptr = *it;
        if (ptr != nullptr) {
            os << index << ". ";
            ptr->printDetails(os);
            os << "\n";
            ++index;
        }
    }
}

bool TariffCatalog::matchesCriteria(const Tariff& tariff, const TariffSearchCriteria& criteria) {
    if (criteria.filterByCategory && tariff.getCategory() != criteria.category) {
        return false;
    }
    if (!criteria.nameSubstring.empty()) {
        if (tariff.getName().find(criteria.nameSubstring) == std::string::npos) {
            return false;
        }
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
