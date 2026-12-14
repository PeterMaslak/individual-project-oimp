#include "catalog/TariffCatalog.hpp"
#include "logging/Logger.hpp"
#include "storage/TariffFileStorage.hpp"
#include "ui/ConsoleMenu.hpp"
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

    struct AppOptions {
        std::string filePath = "data/tariffs.txt";
        bool binaryFormat = false;
        bool listOnly = false;
        bool showHelp = false;
        mobile::LogLevel logLevel = mobile::LogLevel::Info;
        std::string logFilePath;
    };

    void printUsage() {
        std::cout << "Использование: MobileOperator [опции]\n"
            << "Опции:\n"
            << "  --help                   Показать справку по аргументам командной строки\n"
            << "  --file <путь>            Путь к файлу каталога (по умолчанию data/tariffs.txt)\n"
            << "  --format <text|bin>      Формат файла: текстовый (text) или бинарный (bin)\n"
            << "  --list                   Вывести загруженные тарифы и завершить работу без меню\n"
            << "  --log-level <уровень>    Уровень логирования: DEBUG, INFO, WARNING, ERROR\n"
            << "  --log-file <путь>        Путь к файлу журнала событий\n";
    }

    bool parseArgs(int argc, char* argv[], AppOptions& options, std::string& error) {
        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--help" || arg == "-h") {
                options.showHelp = true;
                return true;
            }
            else if (arg == "--list") {
                options.listOnly = true;
            }
            else if (arg == "--file") {
                if (i + 1 >= argc) {
                    error = "Аргумент --file требует указания пути к файлу.";
                    return false;
                }
                options.filePath = argv[++i];
            }
            else if (arg == "--format") {
                if (i + 1 >= argc) {
                    error = "Аргумент --format требует значения text или bin.";
                    return false;
                }
                std::string fmt = argv[++i];
                if (fmt == "bin" || fmt == "binary") {
                    options.binaryFormat = true;
                }
                else if (fmt == "text" || fmt == "txt") {
                    options.binaryFormat = false;
                }
                else {
                    error = "Неизвестный формат файла: " + fmt + " (допустимо text или bin).";
                    return false;
                }
            }
            else if (arg == "--log-level") {
                if (i + 1 >= argc) {
                    error = "Аргумент --log-level требует уровня (DEBUG, INFO, WARNING, ERROR).";
                    return false;
                }
                std::string lvl = argv[++i];
                if (lvl != "DEBUG" && lvl != "debug" &&
                    lvl != "INFO" && lvl != "info" &&
                    lvl != "WARNING" && lvl != "warning" &&
                    lvl != "ERROR" && lvl != "error") {
                    error = "Некорректный уровень логирования: " + lvl;
                    return false;
                }
                options.logLevel = mobile::Logger::parseLevel(lvl);
            }
            else if (arg == "--log-file") {
                if (i + 1 >= argc) {
                    error = "Аргумент --log-file требует пути к файлу лога.";
                    return false;
                }
                options.logFilePath = argv[++i];
            }
            else {
                error = "Неизвестный аргумент командной строки: " + arg;
                return false;
            }
        }
        return true;
    }

} 

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    AppOptions options;
    std::string argError;
    if (!parseArgs(argc, argv, options, argError)) {
        std::cerr << "Ошибка аргументов: " << argError << "\n";
        printUsage();
        return 1;
    }

    if (options.showHelp) {
        printUsage();
        return 0;
    }

    mobile::Logger::init(options.logLevel, options.logFilePath);
    mobile::Logger::info("Запуск приложения MobileOperator");

    mobile::TariffCatalog catalog(20);

    std::string loadError;
    bool loaded = options.binaryFormat
        ? mobile::TariffFileStorage::loadFromBinaryFile(options.filePath, catalog, loadError)
        : mobile::TariffFileStorage::loadFromFile(options.filePath, catalog, loadError);

    if (!loaded) {
        mobile::Logger::warn("Стартовый файл не загружен: " + loadError);
        std::cout << "Заметка при старте: " << loadError << "\n";
    }

    if (options.listOnly) {
        catalog.printAll(std::cout);
        return loaded ? 0 : 1;
    }

    const std::string textPath = options.binaryFormat ? "data/tariffs.txt" : options.filePath;
    const std::string binPath = options.binaryFormat ? options.filePath : "data/tariffs.bin";

    mobile::ConsoleMenu menu(catalog, textPath, binPath);
    menu.run();

    return 0;
}