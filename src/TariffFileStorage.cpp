#include "storage/TariffFileStorage.hpp"
#include "logging/Logger.hpp"
#include "tariffs/BasicTariff.hpp"
#include "tariffs/FamilyTariff.hpp"
#include "tariffs/PremiumTariff.hpp"
#include <fstream>
#include <sstream>

namespace mobile {

    namespace {

        constexpr unsigned int kBinaryMagic = 0x4D4F4254; 

        bool splitLine(const std::string& line, std::string parts[], int maxParts, int& outCount) {
            outCount = 0;
            std::string current;
            for (char ch : line) {
                if (ch == ';') {
                    if (outCount >= maxParts) {
                        return false;
                    }
                    parts[outCount++] = current;
                    current.clear();
                }
                else {
                    current += ch;
                }
            }
            if (outCount >= maxParts) {
                return false;
            }
            parts[outCount++] = current;
            return true;
        }

        void writeStringBinary(std::ofstream& out, const std::string& str) {
            unsigned int len = static_cast<unsigned int>(str.size());
            out.write(reinterpret_cast<const char*>(&len), sizeof(len));
            if (len > 0) {
                out.write(str.data(), len);
            }
        }

        bool readStringBinary(std::ifstream& in, std::string& str) {
            unsigned int len = 0;
            if (!in.read(reinterpret_cast<char*>(&len), sizeof(len)) || len > 10000) {
                return false;
            }
            str.resize(len);
            if (len > 0 && !in.read(&str[0], len)) {
                return false;
            }
            return true;
        }

    } 

    bool TariffFileStorage::saveToFile(const std::string& filePath, const TariffCatalog& catalog, std::string& errorMessage) {
        std::ofstream out(filePath);
        if (!out.is_open()) {
            errorMessage = "Не удалось открыть текстовый файл для записи: " + filePath;
            Logger::error(errorMessage);
            return false;
        }

        const TariffList<const Tariff*> list = catalog.getAllTariffs();
        for (TariffList<const Tariff*>::ConstIterator it = list.begin(); it != list.end(); ++it) {
            const Tariff* tariff = *it;
            if (tariff == nullptr) {
                continue;
            }

            if (tariff->getCategory() == TariffCategory::Basic) {
                const auto* basic = static_cast<const BasicTariff*>(tariff);
                out << "Basic;"
                    << basic->getName() << ";"
                    << basic->getMonthlyFee() << ";"
                    << basic->getMinutes() << ";"
                    << basic->getGigabytes() << ";"
                    << basic->getExtraMinuteCost() << "\n";
            }
            else if (tariff->getCategory() == TariffCategory::Premium) {
                const auto* premium = static_cast<const PremiumTariff*>(tariff);
                out << "Premium;"
                    << premium->getName() << ";"
                    << premium->getMonthlyFee() << ";"
                    << premium->getMinutes() << ";"
                    << premium->getGigabytes() << ";"
                    << (premium->hasRoamingIncluded() ? 1 : 0) << ";"
                    << premium->getPrioritySupportSpeedMbps() << "\n";
            }
            else if (tariff->getCategory() == TariffCategory::Family) {
                const auto* family = static_cast<const FamilyTariff*>(tariff);
                out << "Family;"
                    << family->getName() << ";"
                    << family->getMonthlyFee() << ";"
                    << family->getMinutes() << ";"
                    << family->getGigabytes() << ";"
                    << family->getMaxMembers() << ";"
                    << family->getExtraMemberFee() << "\n";
            }
        }

        if (!out.good()) {
            errorMessage = "Ошибка при записи в текстовый файл.";
            Logger::error(errorMessage);
            return false;
        }

        errorMessage.clear();
        Logger::info("Каталог сохранён в текстовый файл: " + filePath);
        return true;
    }

    bool TariffFileStorage::loadFromFile(const std::string& filePath, TariffCatalog& catalog, std::string& errorMessage) {
        std::ifstream in(filePath);
        if (!in.is_open()) {
            errorMessage = "Не удалось открыть текстовый файл для чтения: " + filePath;
            Logger::error(errorMessage);
            return false;
        }

        catalog.clear();

        std::string line;
        int lineNumber = 0;
        while (std::getline(in, line)) {
            ++lineNumber;
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.empty()) {
                continue;
            }

            std::string parts[8];
            int count = 0;
            if (!splitLine(line, parts, 8, count) || count < 6) {
                errorMessage = "Неверный формат строки " + std::to_string(lineNumber);
                Logger::error(errorMessage);
                return false;
            }

            const std::string& type = parts[0];
            const std::string& name = parts[1];
            double fee = 0.0;
            int minutes = 0;
            int gigabytes = 0;

            std::stringstream ssBase(parts[2] + " " + parts[3] + " " + parts[4]);
            if (!(ssBase >> fee >> minutes >> gigabytes)) {
                errorMessage = "Ошибка чтения базовых чисел в строке " + std::to_string(lineNumber);
                Logger::error(errorMessage);
                return false;
            }

            try {
                Tariff* created = nullptr;
                if (type == "Basic" && count == 6) {
                    double extraRate = 0.0;
                    std::stringstream ssExtra(parts[5]);
                    if (!(ssExtra >> extraRate)) {
                        errorMessage = "Ошибка параметра Basic в строке " + std::to_string(lineNumber);
                        return false;
                    }
                    created = new BasicTariff(name, fee, minutes, gigabytes, extraRate);
                }
                else if (type == "Premium" && count == 7) {
                    int roamingFlag = 0;
                    int prioritySpeed = 0;
                    std::stringstream ssExtra(parts[5] + " " + parts[6]);
                    if (!(ssExtra >> roamingFlag >> prioritySpeed)) {
                        errorMessage = "Ошибка параметра Premium в строке " + std::to_string(lineNumber);
                        return false;
                    }
                    created = new PremiumTariff(name, fee, minutes, gigabytes, roamingFlag != 0, prioritySpeed);
                }
                else if (type == "Family" && count == 7) {
                    int maxMembers = 0;
                    double extraMemberFee = 0.0;
                    std::stringstream ssExtra(parts[5] + " " + parts[6]);
                    if (!(ssExtra >> maxMembers >> extraMemberFee)) {
                        errorMessage = "Ошибка параметра Family в строке " + std::to_string(lineNumber);
                        return false;
                    }
                    created = new FamilyTariff(name, fee, minutes, gigabytes, maxMembers, extraMemberFee);
                }
                else {
                    errorMessage = "Неизвестный тип тарифа в строке " + std::to_string(lineNumber);
                    Logger::error(errorMessage);
                    return false;
                }

                if (!catalog.addTariff(created)) {
                    delete created;
                    errorMessage = "Превышен лимит тарифов при загрузке файла.";
                    Logger::error(errorMessage);
                    return false;
                }
            }
            catch (const std::exception& ex) {
                errorMessage = "Ошибка валидации в строке " + std::to_string(lineNumber) + ": " + ex.what();
                Logger::error(errorMessage);
                return false;
            }
        }

        errorMessage.clear();
        Logger::info("Загружено тарифов из текстового файла: " + std::to_string(catalog.getCount()));
        return true;
    }

    bool TariffFileStorage::saveToBinaryFile(const std::string& filePath, const TariffCatalog& catalog, std::string& errorMessage) {
        std::ofstream out(filePath, std::ios::binary);
        if (!out.is_open()) {
            errorMessage = "Не удалось открыть бинарный файл для записи: " + filePath;
            Logger::error(errorMessage);
            return false;
        }

        const TariffList<const Tariff*> list = catalog.getAllTariffs();
        unsigned int count = static_cast<unsigned int>(list.getSize());

        out.write(reinterpret_cast<const char*>(&kBinaryMagic), sizeof(kBinaryMagic));
        out.write(reinterpret_cast<const char*>(&count), sizeof(count));

        for (TariffList<const Tariff*>::ConstIterator it = list.begin(); it != list.end(); ++it) {
            const Tariff* tariff = *it;
            unsigned char typeTag = static_cast<unsigned char>(tariff->getCategory());
            double fee = tariff->getMonthlyFee();
            int minutes = tariff->getMinutes();
            int gigabytes = tariff->getGigabytes();

            out.write(reinterpret_cast<const char*>(&typeTag), sizeof(typeTag));
            writeStringBinary(out, tariff->getName());
            out.write(reinterpret_cast<const char*>(&fee), sizeof(fee));
            out.write(reinterpret_cast<const char*>(&minutes), sizeof(minutes));
            out.write(reinterpret_cast<const char*>(&gigabytes), sizeof(gigabytes));

            if (tariff->getCategory() == TariffCategory::Basic) {
                const auto* basic = static_cast<const BasicTariff*>(tariff);
                double extraCost = basic->getExtraMinuteCost();
                out.write(reinterpret_cast<const char*>(&extraCost), sizeof(extraCost));
            }
            else if (tariff->getCategory() == TariffCategory::Premium) {
                const auto* premium = static_cast<const PremiumTariff*>(tariff);
                unsigned char roaming = premium->hasRoamingIncluded() ? 1 : 0;
                int speed = premium->getPrioritySupportSpeedMbps();
                out.write(reinterpret_cast<const char*>(&roaming), sizeof(roaming));
                out.write(reinterpret_cast<const char*>(&speed), sizeof(speed));
            }
            else if (tariff->getCategory() == TariffCategory::Family) {
                const auto* family = static_cast<const FamilyTariff*>(tariff);
                int maxMembers = family->getMaxMembers();
                double extraMemberFee = family->getExtraMemberFee();
                out.write(reinterpret_cast<const char*>(&maxMembers), sizeof(maxMembers));
                out.write(reinterpret_cast<const char*>(&extraMemberFee), sizeof(extraMemberFee));
            }
        }

        if (!out.good()) {
            errorMessage = "Ошибка записи в бинарный файл.";
            Logger::error(errorMessage);
            return false;
        }

        errorMessage.clear();
        Logger::info("Каталог сохранён в бинарный файл: " + filePath);
        return true;
    }

    bool TariffFileStorage::loadFromBinaryFile(const std::string& filePath, TariffCatalog& catalog, std::string& errorMessage) {
        std::ifstream in(filePath, std::ios::binary);
        if (!in.is_open()) {
            errorMessage = "Не удалось открыть бинарный файл для чтения: " + filePath;
            Logger::error(errorMessage);
            return false;
        }

        unsigned int magic = 0;
        unsigned int count = 0;
        if (!in.read(reinterpret_cast<char*>(&magic), sizeof(magic)) || magic != kBinaryMagic) {
            errorMessage = "Неверная сигнатура бинарного файла.";
            Logger::error(errorMessage);
            return false;
        }
        if (!in.read(reinterpret_cast<char*>(&count), sizeof(count))) {
            errorMessage = "Не удалось прочитать количество записей в бинарном файле.";
            Logger::error(errorMessage);
            return false;
        }

        catalog.clear();

        for (unsigned int i = 0; i < count; ++i) {
            unsigned char typeTag = 0;
            std::string name;
            double fee = 0.0;
            int minutes = 0;
            int gigabytes = 0;

            if (!in.read(reinterpret_cast<char*>(&typeTag), sizeof(typeTag)) ||
                !readStringBinary(in, name) ||
                !in.read(reinterpret_cast<char*>(&fee), sizeof(fee)) ||
                !in.read(reinterpret_cast<char*>(&minutes), sizeof(minutes)) ||
                !in.read(reinterpret_cast<char*>(&gigabytes), sizeof(gigabytes))) {
                errorMessage = "Бинарный файл повреждён на записи " + std::to_string(i + 1);
                Logger::error(errorMessage);
                return false;
            }

            try {
                Tariff* created = nullptr;
                auto category = static_cast<TariffCategory>(typeTag);
                if (category == TariffCategory::Basic) {
                    double extraCost = 0.0;
                    if (!in.read(reinterpret_cast<char*>(&extraCost), sizeof(extraCost))) {
                        errorMessage = "Ошибка чтения полей Basic в бинарном файле.";
                        return false;
                    }
                    created = new BasicTariff(name, fee, minutes, gigabytes, extraCost);
                }
                else if (category == TariffCategory::Premium) {
                    unsigned char roaming = 0;
                    int speed = 0;
                    if (!in.read(reinterpret_cast<char*>(&roaming), sizeof(roaming)) ||
                        !in.read(reinterpret_cast<char*>(&speed), sizeof(speed))) {
                        errorMessage = "Ошибка чтения полей Premium в бинарном файле.";
                        return false;
                    }
                    created = new PremiumTariff(name, fee, minutes, gigabytes, roaming != 0, speed);
                }
                else if (category == TariffCategory::Family) {
                    int maxMembers = 0;
                    double extraMemberFee = 0.0;
                    if (!in.read(reinterpret_cast<char*>(&maxMembers), sizeof(maxMembers)) ||
                        !in.read(reinterpret_cast<char*>(&extraMemberFee), sizeof(extraMemberFee))) {
                        errorMessage = "Ошибка чтения полей Family в бинарном файле.";
                        return false;
                    }
                    created = new FamilyTariff(name, fee, minutes, gigabytes, maxMembers, extraMemberFee);
                }
                else {
                    errorMessage = "Неизвестный тег категории в бинарном файле.";
                    return false;
                }

                if (!catalog.addTariff(created)) {
                    delete created;
                    errorMessage = "Превышен лимит тарифов при чтении бинарного файла.";
                    return false;
                }
            }
            catch (const std::exception& ex) {
                errorMessage = std::string("Ошибка создания объекта из бинарного файла: ") + ex.what();
                Logger::error(errorMessage);
                return false;
            }
        }

        errorMessage.clear();
        Logger::info("Загружено тарифов из бинарного файла: " + std::to_string(catalog.getCount()));
        return true;
    }

} 