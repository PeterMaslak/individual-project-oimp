#include "ui/ConsoleMenu.hpp"
#include "storage/TariffFileStorage.hpp"
#include "tariffs/BasicTariff.hpp"
#include "tariffs/FamilyTariff.hpp"
#include "tariffs/PremiumTariff.hpp"
#include <iostream>
#include <limits>
#include <string>

namespace mobile {

namespace {

// Очистка потока ввода после некорректного числа
void clearInputStream() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Безопасное чтение целого числа
int readInt(const std::string& prompt) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputStream();
            return value;
        }
        std::cout << "Введите корректное целое число.\n";
        clearInputStream();
    }
}

// Безопасное чтение дробного числа
double readDouble(const std::string& prompt) {
    double value = 0.0;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value) {
            clearInputStream();
            return value;
        }
        std::cout << "Введите корректное число.\n";
        clearInputStream();
    }
}

// Чтение строки без пустого ввода
std::string readLineNonEmpty(const std::string& prompt) {
    std::string text;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, text);
        if (!text.empty()) {
            return text;
        }
        std::cout << "Строка не должна быть пустой.\n";
    }
}

} // namespace

ConsoleMenu::ConsoleMenu(TariffCatalog& catalog, const std::string& dataFilePath)
    : catalog_(catalog), dataFilePath_(dataFilePath) {
}

void ConsoleMenu::run() {
    int choice = -1;
    while (choice != 0) {
        printMenu();
        choice = readInt("Выберите пункт: ");

        switch (choice) {
        case 1:
            std::cout << "\n--- Список тарифов ---\n";
            catalog_.printAll(std::cout);
            break;
        case 2:
            handleAddTariff();
            break;
        case 3:
            handleSortTariffs();
            break;
        case 4:
            handleSearchTariffs();
            break;
        case 5:
            handleSaveToFile();
            break;
        case 6:
            handleLoadFromFile();
            break;
        case 0:
            std::cout << "Выход из программы.\n";
            break;
        default:
            std::cout << "Неизвестный пункт меню.\n";
            break;
        }
    }
}

void ConsoleMenu::printMenu() const {
    std::cout << "\n=== Меню тарифов (" << catalog_.getCount() << "/" << catalog_.getMaxTariffs() << ") ===\n"
              << "1. Показать все тарифы\n"
              << "2. Добавить тариф\n"
              << "3. Отсортировать по абонентской плате\n"
              << "4. Найти тарифы по параметрам\n"
              << "5. Сохранить каталог в файл\n"
              << "6. Загрузить каталог из файла\n"
              << "0. Выход\n";
}

void ConsoleMenu::handleAddTariff() {
    if (catalog_.isFull()) {
        std::cout << "Каталог заполнен (лимит: " << catalog_.getMaxTariffs() << ").\n";
        return;
    }

    std::cout << "\nТип тарифа:\n"
              << "1. Базовый (Basic)\n"
              << "2. Премиум (Premium)\n"
              << "3. Семейный (Family)\n";
    int type = readInt("Выберите тип: ");

    std::string name = readLineNonEmpty("Название тарифа: ");
    double fee = readDouble("Абонентская плата: ");
    int minutes = readInt("Минуты: ");
    int gigabytes = readInt("Гигабайты: ");

    Tariff* tariff = nullptr;
    if (type == 1) {
        double extraRate = readDouble("Стоимость минуты сверх пакета: ");
        tariff = new BasicTariff(name, fee, minutes, gigabytes, extraRate);
    } else if (type == 2) {
        int unlimFlag = readInt("Безлимит на соцсети (1 - да, 0 - нет): ");
        int roaming = readInt("Минуты в роуминге: ");
        tariff = new PremiumTariff(name, fee, minutes, gigabytes, unlimFlag != 0, roaming);
    } else if (type == 3) {
        int maxMembers = readInt("Максимум участников: ");
        double extraMemberFee = readDouble("Доплата за участника: ");
        tariff = new FamilyTariff(name, fee, minutes, gigabytes, maxMembers, extraMemberFee);
    } else {
        std::cout << "Неверный тип тарифа.\n";
        return;
    }

    if (catalog_.addTariff(tariff)) {
        std::cout << "Тариф добавлен.\n";
    } else {
        delete tariff;
        std::cout << "Не удалось добавить тариф.\n";
    }
}

void ConsoleMenu::handleSortTariffs() {
    std::cout << "\n1. По возрастанию цены\n2. По убыванию цены\n";
    int dir = readInt("Выберите порядок: ");
    if (dir == 1) {
        catalog_.sortByMonthlyFee(true);
        std::cout << "Отсортировано по возрастанию.\n";
    } else if (dir == 2) {
        catalog_.sortByMonthlyFee(false);
        std::cout << "Отсортировано по убыванию.\n";
    } else {
        std::cout << "Неверный выбор.\n";
    }
}

void ConsoleMenu::handleSearchTariffs() const {
    TariffSearchCriteria criteria;

    std::cout << "\nФильтр по категории:\n"
              << "0. Любая\n1. Basic\n2. Premium\n3. Family\n";
    int catChoice = readInt("Выберите категорию: ");
    if (catChoice == 1) {
        criteria.filterByCategory = true;
        criteria.category = TariffCategory::Basic;
    } else if (catChoice == 2) {
        criteria.filterByCategory = true;
        criteria.category = TariffCategory::Premium;
    } else if (catChoice == 3) {
        criteria.filterByCategory = true;
        criteria.category = TariffCategory::Family;
    }

    std::cout << "Подстрока в названии (Enter - пропустить): ";
    std::getline(std::cin, criteria.nameSubstring);

    int maxFeeFlag = readInt("Ограничить макс. абонплату? (1 - да, 0 - нет): ");
    if (maxFeeFlag == 1) {
        criteria.hasMaxMonthlyFee = true;
        criteria.maxMonthlyFee = readDouble("Максимальная абонплата: ");
    }

    criteria.minMinutes = readInt("Минимум минут (0 если не важно): ");
    criteria.minGigabytes = readInt("Минимум гигабайт (0 если не важно): ");

    TariffList<const Tariff*> found = catalog_.search(criteria);
    std::cout << "\nНайдено тарифов: " << found.getSize() << "\n";
    for (TariffList<const Tariff*>::ConstIterator it = found.begin(); it != found.end(); ++it) {
        if (*it != nullptr) {
            (*it)->printDetails(std::cout);
            std::cout << "\n";
        }
    }
}

void ConsoleMenu::handleSaveToFile() const {
    std::string errorMessage;
    if (TariffFileStorage::saveToFile(dataFilePath_, catalog_, errorMessage)) {
        std::cout << "Сохранено в файл: " << dataFilePath_ << "\n";
    } else {
        std::cout << "Ошибка сохранения: " << errorMessage << "\n";
    }
}

void ConsoleMenu::handleLoadFromFile() {
    std::string errorMessage;
    if (TariffFileStorage::loadFromFile(dataFilePath_, catalog_, errorMessage)) {
        std::cout << "Загружено из файла: " << dataFilePath_ << "\n";
    } else {
        std::cout << "Ошибка загрузки: " << errorMessage << "\n";
    }
}

} // namespace mobile
