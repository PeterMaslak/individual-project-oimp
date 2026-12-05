#include "storage/TariffFileStorage.hpp"
#include "tariffs/BasicTariff.hpp"
#include "tariffs/FamilyTariff.hpp"
#include "tariffs/PremiumTariff.hpp"
#include <fstream>
#include <sstream>

namespace mobile {

    namespace {

        bool splitLine(const std::string& line, std::string parts[], int maxParts, int& outCount) {
            outCount = 0;
            std::string current;
            for (int i = 0; i < static_cast<int>(line.size()); ++i) {
                char ch = line[i];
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

    }

    bool TariffFileStorage::saveToFile(const std::string& filePath, const TariffCatalog& catalog, std::string& errorMessage) {
        std::ofstream out(filePath);
        if (!out.is_open()) {
            errorMessage = "Не удалось открыть файл для записи: " + filePath;
            return false;
        }

        const TariffList<const Tariff*> list = catalog.getAllTariffs();
        for (TariffList<const Tariff*>::ConstIterator it = list.begin(); it != list.end(); ++it) {
            const Tariff* tariff = *it;
            if (tariff == nullptr) {
                continue;
            }

            if (tariff->getCategory() == TariffCategory::Basic) {
                const BasicTariff* basic = static_cast<const BasicTariff*>(tariff);
                out << "Basic;"
                    << basic->getName() << ";"
                    << basic->getMonthlyFee() << ";"
                    << basic->getMinutes() << ";"
                    << basic->getGigabytes() << ";"
                    << basic->getExtraMinuteCost() << "\n";
            }
            else if (tariff->getCategory() == TariffCategory::Premium) {
                const PremiumTariff* premium = static_cast<const PremiumTariff*>(tariff);
                out << "Premium;"
                    << premium->getName() << ";"
                    << premium->getMonthlyFee() << ";"
                    << premium->getMinutes() << ";"
                    << premium->getGigabytes() << ";"
                    << (premium->hasRoamingIncluded() ? 1 : 0) << ";"
                    << premium->getPrioritySupportSpeedMbps() << "\n";
            }
            else if (tariff->getCategory() == TariffCategory::Family) {
                const FamilyTariff* family = static_cast<const FamilyTariff*>(tariff);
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
            errorMessage = "Ошибка при записи данных в файл.";
            return false;
        }

        errorMessage.clear();
        return true;
    }

    bool TariffFileStorage::loadFromFile(const std::string& filePath, TariffCatalog& catalog, std::string& errorMessage) {
        std::ifstream in(filePath);
        if (!in.is_open()) {
            errorMessage = "Не удалось открыть файл для чтения: " + filePath;
            return false;
        }

        catalog.clear();

        std::string line;
        int lineNumber = 0;
        while (std::getline(in, line)) {
            ++lineNumber;
            if (line.empty()) {
                continue;
            }

            std::string parts[8];
            int count = 0;
            if (!splitLine(line, parts, 8, count) || count < 6) {
                errorMessage = "Неверный формат строки " + std::to_string(lineNumber);
                return false;
            }

            const std::string& type = parts[0];
            const std::string& name = parts[1];
            double fee = 0.0;
            int minutes = 0;
            int gigabytes = 0;

            std::stringstream ssBase(parts[2] + " " + parts[3] + " " + parts[4]);
            if (!(ssBase >> fee >> minutes >> gigabytes)) {
                errorMessage = "Ошибка чтения чисел в строке " + std::to_string(lineNumber);
                return false;
            }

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
                return false;
            }

            if (!catalog.addTariff(created)) {
                delete created;
                errorMessage = "Превышен лимит тарифов в каталоге при загрузке файла.";
                return false;
            }
        }

        errorMessage.clear();
        return true;
    }

}