#include "ui/ConsoleMenu.hpp"
#include "logging/Logger.hpp"
#include "storage/TariffFileStorage.hpp"
#include "tariffs/BasicTariff.hpp"
#include "tariffs/FamilyTariff.hpp"
#include "tariffs/PremiumTariff.hpp"
#include <iostream>
#include <limits>

namespace mobile {

    ConsoleMenu::ConsoleMenu(TariffCatalog& catalog, const std::string& textFilePath,
        const std::string& binaryFilePath)
        : catalog_(catalog), textFilePath_(textFilePath), binaryFilePath_(binaryFilePath) {
    }

    void ConsoleMenu::run() {
        Logger::info("Запуск интерактивного двухуровневого меню");
        bool running = true;
        while (running) {
            printMainMenu();
            int choice = readInt("Выберите раздел меню: ", 0, 3);
            switch (choice) {
            case 1:
                runCatalogManagementMenu();
                break;
            case 2:
                runSearchAndAnalyticsMenu();
                break;
            case 3:
                runFileOperationsMenu();
                break;
            case 0:
                running = false;
                Logger::info("Завершение работы приложения пользователем");
                std::cout << "Выход из программы.\n";
                break;
            }
        }
    }

    void ConsoleMenu::printMainMenu() const {
        std::cout << "\n=== МОБИЛЬНЫЙ ОПЕРАТОР (" << catalog_.getCount()
            << "/" << catalog_.getMaxTariffs() << ") ===\n"
            << "1. Управление тарифами (просмотр, добавление, удаление, расчёт)\n"
            << "2. Поиск, сортировка и аналитика\n"
            << "3. Работа с файлами (текстовый и бинарный форматы)\n"
            << "0. Выход\n";
    }

    void ConsoleMenu::runCatalogManagementMenu() {
        bool inSubmenu = true;
        while (inSubmenu) {
            std::cout << "\n--- [1] Управление тарифами ---\n"
                << "1. Показать все тарифы\n"
                << "2. Добавить новый тариф\n"
                << "3. Удалить тариф по номеру\n"
                << "4. Рассчитать стоимость тарифа для абонентов\n"
                << "0. Назад в главное меню\n";

            int choice = readInt("Выберите действие: ", 0, 4);
            switch (choice) {
            case 1:
                catalog_.printAll(std::cout);
                break;
            case 2:
                handleAddTariff();
                break;
            case 3:
                handleRemoveTariff();
                break;
            case 4:
                handleCalculateTariffCost();
                break;
            case 0:
                inSubmenu = false;
                break;
            }
        }
    }

    void ConsoleMenu::runSearchAndAnalyticsMenu() {
        bool inSubmenu = true;
        while (inSubmenu) {
            std::cout << "\n--- [2] Поиск, сортировка и аналитика ---\n"
                << "1. Отсортировать тарифы по абонентской плате\n"
                << "2. Найти тарифы по критериям\n"
                << "3. Статистика тарифов по категориям\n"
                << "0. Назад в главное меню\n";

            int choice = readInt("Выберите действие: ", 0, 3);
            switch (choice) {
            case 1:
                handleSortTariffs();
                break;
            case 2:
                handleSearchTariffs();
                break;
            case 3:
                handlePrintCategoryStats();
                break;
            case 0:
                inSubmenu = false;
                break;
            }
        }
    }

    void ConsoleMenu::runFileOperationsMenu() {
        bool inSubmenu = true;
        while (inSubmenu) {
            std::cout << "\n--- [3] Работа с файлами ---\n"
                << "1. Сохранить в текстовый файл (" << textFilePath_ << ")\n"
                << "2. Загрузить из текстового файла (" << textFilePath_ << ")\n"
                << "3. Сохранить в бинарный файл (" << binaryFilePath_ << ")\n"
                << "4. Загрузить из бинарного файла (" << binaryFilePath_ << ")\n"
                << "0. Назад в главное меню\n";

            int choice = readInt("Выберите действие: ", 0, 4);
            switch (choice) {
            case 1:
                handleSaveToFile(false);
                break;
            case 2:
                handleLoadFromFile(false);
                break;
            case 3:
                handleSaveToFile(true);
                break;
            case 4:
                handleLoadFromFile(true);
                break;
            case 0:
                inSubmenu = false;
                break;
            }
        }
    }

    void ConsoleMenu::handleAddTariff() {
        if (catalog_.isFull()) {
            std::cout << "Каталог заполнен. Удалите тариф перед добавлением нового.\n";
            return;
        }

        std::cout << "\nТип тарифа:\n"
            << "1. Basic (Базовый)\n"
            << "2. Premium (Премиум)\n"
            << "3. Family (Семейный)\n";
        int typeChoice = readInt("Выберите тип (1-3): ", 1, 3);

        std::string name = readNonEmptyLine("Название тарифа: ");
        double fee = readDouble("Абонентская плата (руб./мес): ", 0.0);
        int minutes = readInt("Пакет минут: ", 0, 1000000);
        int gigabytes = readInt("Пакет гигабайт: ", 0, 1000000);

        try {
            Tariff* created = nullptr;
            if (typeChoice == 1) {
                double extraCost = readDouble("Стоимость минуты сверх пакета: ", 0.0);
                created = new BasicTariff(name, fee, minutes, gigabytes, extraCost);
            }
            else if (typeChoice == 2) {
                int roamingInt = readInt("Роуминг включён? (1 - да, 0 - нет): ", 0, 1);
                int speed = readInt("Приоритетная скорость (Мбит/с): ", 1, 100000);
                created = new PremiumTariff(name, fee, minutes, gigabytes, roamingInt == 1, speed);
            }
            else {
                int maxMembers = readInt("Максимум участников (от 2): ", 2, 20);
                double extraMemberFee = readDouble("Доплата за дополнительного участника: ", 0.0);
                created = new FamilyTariff(name, fee, minutes, gigabytes, maxMembers, extraMemberFee);
            }

            if (catalog_.addTariff(created)) {
                std::cout << "Тариф успешно добавлен.\n";
            }
            else {
                delete created;
                std::cout << "Не удалось добавить тариф.\n";
            }
        }
        catch (const std::exception& ex) {
            Logger::error(std::string("Ошибка создания тарифа пользователем: ") + ex.what());
            std::cout << "Ошибка: " << ex.what() << "\n";
        }
    }

    void ConsoleMenu::handleRemoveTariff() {
        if (catalog_.getCount() == 0) {
            std::cout << "Каталог пуст, удалять нечего.\n";
            return;
        }
        catalog_.printAll(std::cout);
        int num = readInt("Введите номер тарифа для удаления (0 - отмена): ", 0, catalog_.getCount());
        if (num == 0) {
            return;
        }
        if (catalog_.removeTariffByIndex(num - 1)) {
            std::cout << "Тариф удалён.\n";
        }
        else {
            std::cout << "Не удалось удалить тариф.\n";
        }
    }

    void ConsoleMenu::handleCalculateTariffCost() const {
        if (catalog_.getCount() == 0) {
            std::cout << "Каталог пуст.\n";
            return;
        }
        catalog_.printAll(std::cout);
        int num = readInt("Выберите номер тарифа (0 - отмена): ", 0, catalog_.getCount());
        if (num == 0) {
            return;
        }
        int users = readInt("Количество активных абонентов: ", 1, 20);
        const Tariff* selected = catalog_.getTariffAt(num - 1);
        if (selected != nullptr) {
            try {
                double total = selected->calculateTotalCost(users);
                std::cout << "Итоговая стоимость для " << users << " чел.: " << total << " руб./мес.\n";
            }
            catch (const std::exception& ex) {
                std::cout << "Ошибка расчёта: " << ex.what() << "\n";
            }
        }
    }

    void ConsoleMenu::handleSortTariffs() {
        if (catalog_.getCount() < 2) {
            std::cout << "Недостаточно тарифов для сортировки.\n";
            return;
        }
        int order = readInt("Порядок сортировки (1 - по возрастанию цены, 2 - по убыванию): ", 1, 2);
        catalog_.sortByMonthlyFee(order == 1);
        std::cout << "Каталог отсортирован:\n";
        catalog_.printAll(std::cout);
    }

    void ConsoleMenu::handleSearchTariffs() const {
        TariffSearchCriteria criteria;

        int filterCat = readInt("Фильтровать по категории? (1 - да, 0 - нет): ", 0, 1);
        if (filterCat == 1) {
            criteria.filterByCategory = true;
            int cat = readInt("Категория (1 - Basic, 2 - Premium, 3 - Family): ", 1, 3);
            if (cat == 1) criteria.category = TariffCategory::Basic;
            else if (cat == 2) criteria.category = TariffCategory::Premium;
            else criteria.category = TariffCategory::Family;
        }

        int filterFee = readInt("Ограничить максимальную цену? (1 - да, 0 - нет): ", 0, 1);
        if (filterFee == 1) {
            criteria.hasMaxMonthlyFee = true;
            criteria.maxMonthlyFee = readDouble("Максимальная абонентская плата: ", 0.0);
        }

        criteria.minMinutes = readInt("Минимум минут (0 - без ограничения): ", 0, 1000000);
        criteria.minGigabytes = readInt("Минимум гигабайт (0 - без ограничения): ", 0, 1000000);

        TariffList<const Tariff*> found = catalog_.search(criteria);
        if (found.isEmpty()) {
            std::cout << "Подходящие тарифы не найдены.\n";
            return;
        }

        std::cout << "\nНайденные тарифы (" << found.getSize() << "):\n";
        int idx = 1;
        for (TariffList<const Tariff*>::ConstIterator it = found.begin(); it != found.end(); ++it) {
            std::cout << idx++ << ". ";
            (*it)->printDetails(std::cout);
            std::cout << "\n";
        }
    }

    void ConsoleMenu::handlePrintCategoryStats() const {
        std::map<TariffCategory, int> stats = catalog_.getCategoryStatistics();
        std::cout << "\n--- Статистика по категориям ---\n"
            << "Basic:   " << stats[TariffCategory::Basic] << "\n"
            << "Premium: " << stats[TariffCategory::Premium] << "\n"
            << "Family:  " << stats[TariffCategory::Family] << "\n";
    }

    void ConsoleMenu::handleSaveToFile(bool binary) const {
        std::string error;
        bool ok = binary
            ? TariffFileStorage::saveToBinaryFile(binaryFilePath_, catalog_, error)
            : TariffFileStorage::saveToFile(textFilePath_, catalog_, error);

        if (ok) {
            std::cout << "Каталог успешно сохранён.\n";
        }
        else {
            std::cout << "Ошибка сохранения: " << error << "\n";
        }
    }

    void ConsoleMenu::handleLoadFromFile(bool binary) {
        std::string error;
        bool ok = binary
            ? TariffFileStorage::loadFromBinaryFile(binaryFilePath_, catalog_, error)
            : TariffFileStorage::loadFromFile(textFilePath_, catalog_, error);

        if (ok) {
            std::cout << "Каталог успешно загружен. Тарифов в базе: " << catalog_.getCount() << "\n";
        }
        else {
            std::cout << "Ошибка загрузки: " << error << "\n";
        }
    }

    int ConsoleMenu::readInt(const std::string& prompt, int minVal, int maxVal) {
        while (true) {
            std::cout << prompt;
            int value = 0;
            if (std::cin >> value && value >= minVal && value <= maxVal) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Некорректный ввод. Введите целое число от " << minVal << " до " << maxVal << ".\n";
        }
    }

    double ConsoleMenu::readDouble(const std::string& prompt, double minVal) {
        while (true) {
            std::cout << prompt;
            double value = 0.0;
            if (std::cin >> value && value >= minVal) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                return value;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Некорректный ввод. Введите число не меньше " << minVal << ".\n";
        }
    }

    std::string ConsoleMenu::readNonEmptyLine(const std::string& prompt) {
        while (true) {
            std::cout << prompt;
            std::string line;
            if (std::getline(std::cin, line) && !line.empty()) {
                return line;
            }
            std::cout << "Строка не может быть пустой. Повторите ввод.\n";
        }
    }

} 