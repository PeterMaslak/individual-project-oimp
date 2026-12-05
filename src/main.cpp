#include "catalog/TariffCatalog.hpp"
#include "storage/TariffFileStorage.hpp"
#include "ui/ConsoleMenu.hpp"
#include <iostream>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    using namespace mobile;

    const std::string dataFile = "data/tariffs.txt";
    TariffCatalog catalog(10);

    std::string errorMessage;
    if (!TariffFileStorage::loadFromFile(dataFile, catalog, errorMessage)) {
        std::cout << "Заметка при старте: " << errorMessage << "\n";
    }

    ConsoleMenu menu(catalog, dataFile);
    menu.run();

    return 0;
}
