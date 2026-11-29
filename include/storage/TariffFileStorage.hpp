#pragma once

#include "catalog/TariffCatalog.hpp"
#include <string>

namespace mobile {

// Сохранение и загрузка каталога тарифов в текстовый файл с разделителем ';'
class TariffFileStorage {
public:
    static bool saveToFile(const std::string& filePath, const TariffCatalog& catalog, std::string& errorMessage);
    static bool loadFromFile(const std::string& filePath, TariffCatalog& catalog, std::string& errorMessage);
};

} // namespace mobile
