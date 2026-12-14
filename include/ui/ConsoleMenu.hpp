#pragma once

#include "catalog/TariffCatalog.hpp"
#include <string>

namespace mobile {


    class ConsoleMenu {
    public:
        explicit ConsoleMenu(TariffCatalog& catalog, const std::string& textFilePath,
            const std::string& binaryFilePath = "data/tariffs.bin");

        void run();

    private:
        TariffCatalog& catalog_;
        std::string textFilePath_;
        std::string binaryFilePath_;

        void printMainMenu() const;

        
        void runCatalogManagementMenu();
        void runSearchAndAnalyticsMenu();
        void runFileOperationsMenu();

        
        void handleAddTariff();
        void handleRemoveTariff();
        void handleCalculateTariffCost() const;
        void handleSortTariffs();
        void handleSearchTariffs() const;
        void handlePrintCategoryStats() const;
        void handleSaveToFile(bool binary) const;
        void handleLoadFromFile(bool binary);

        static int readInt(const std::string& prompt, int minVal, int maxVal);
        static double readDouble(const std::string& prompt, double minVal);
        static std::string readNonEmptyLine(const std::string& prompt);
    };

} 