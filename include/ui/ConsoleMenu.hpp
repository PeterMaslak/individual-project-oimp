#pragma once

#include "catalog/TariffCatalog.hpp"
#include <string>

namespace mobile {

class ConsoleMenu {
public:
    explicit ConsoleMenu(TariffCatalog& catalog, const std::string& dataFilePath);

    void run();

private:
    TariffCatalog& catalog_;
    std::string dataFilePath_;

    void printMenu() const;
    void handleAddTariff();
    void handleSortTariffs();
    void handleSearchTariffs() const;
    void handleSaveToFile() const;
    void handleLoadFromFile();
};

} // namespace mobile
