#pragma once

#include "catalog/TariffCatalog.hpp"
#include <string>

namespace mobile {

class TariffFileStorage {
public:
    static bool saveToFile(const std::string& filePath, const TariffCatalog& catalog, std::string& errorMessage);
    static bool loadFromFile(const std::string& filePath, TariffCatalog& catalog, std::string& errorMessage);
};

} // namespace mobile
