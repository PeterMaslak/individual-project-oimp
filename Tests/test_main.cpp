#include "catalog/TariffCatalog.hpp"
#include "containers/TariffList.hpp"
#include "logging/Logger.hpp"
#include "storage/TariffFileStorage.hpp"
#include "tariffs/BasicTariff.hpp"
#include "tariffs/FamilyTariff.hpp"
#include "tariffs/PremiumTariff.hpp"
#include <filesystem>
#include <gtest/gtest.h>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace mobile;

class MobileOperatorTest : public ::testing::Test {
protected:
    void SetUp() override {
#ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
#endif
        Logger::init(LogLevel::Error);
    }
};

TEST_F(MobileOperatorTest, TariffPolymorphicCostCalculation) {
    BasicTariff basic("Старт", 300.0, 200, 10, 2.5);
    PremiumTariff premium("Премиум", 1000.0, 2000, 100, true, 300);
    FamilyTariff family("Семья", 800.0, 1500, 50, 4, 200.0);

    EXPECT_DOUBLE_EQ(basic.calculateTotalCost(2), 600.0);
    EXPECT_DOUBLE_EQ(premium.calculateTotalCost(3), 2850.0);
    EXPECT_DOUBLE_EQ(family.calculateTotalCost(3), 1200.0);
}

TEST_F(MobileOperatorTest, TariffValidationThrowsOnInvalidInput) {
    EXPECT_THROW(BasicTariff("", 300.0, 100, 5, 1.0), std::invalid_argument);
    EXPECT_THROW(BasicTariff("Тест", -100.0, 100, 5, 1.0), std::invalid_argument);
    EXPECT_THROW(FamilyTariff("Семья", 500.0, 500, 20, 1, 100.0), std::invalid_argument);

    FamilyTariff family("Семья", 500.0, 500, 20, 3, 100.0);
    EXPECT_THROW(family.calculateTotalCost(4), std::out_of_range);
    EXPECT_THROW(family.calculateTotalCost(0), std::out_of_range);
}

TEST_F(MobileOperatorTest, TariffListOperationsAndRuleOfFive) {
    TariffList<int> list;
    list.pushBack(10);
    list.pushBack(20);
    list.pushBack(30);

    EXPECT_EQ(list.getSize(), 3);
    EXPECT_EQ(list.find(20), 1);
    EXPECT_TRUE(list.contains(30));
    EXPECT_FALSE(list.contains(99));

    list.removeAt(1);
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(list.at(1), 30);
    EXPECT_THROW(list.removeAt(5), std::out_of_range);

    TariffList<int> copy = list;
    copy.pushBack(40);
    EXPECT_EQ(list.getSize(), 2);
    EXPECT_EQ(copy.getSize(), 3);
}

TEST_F(MobileOperatorTest, CatalogSortFilterAndStats) {
    TariffCatalog catalog(10);
    ASSERT_TRUE(catalog.addTariff(new PremiumTariff("VIP", 1200.0, 3000, 100, true, 500)));
    ASSERT_TRUE(catalog.addTariff(new BasicTariff("Мини", 250.0, 100, 5, 3.0)));
    ASSERT_TRUE(catalog.addTariff(new FamilyTariff("Дом", 700.0, 1000, 40, 4, 150.0)));

    catalog.sortByMonthlyFee(true);
    EXPECT_EQ(catalog.getTariffAt(0)->getName(), "Мини");
    EXPECT_EQ(catalog.getTariffAt(2)->getName(), "VIP");

    TariffSearchCriteria criteria;
    criteria.hasMaxMonthlyFee = true;
    criteria.maxMonthlyFee = 800.0;
    TariffList<const Tariff*> found = catalog.search(criteria);
    EXPECT_EQ(found.getSize(), 2);

    auto stats = catalog.getCategoryStatistics();
    EXPECT_EQ(stats[TariffCategory::Basic], 1);
    EXPECT_EQ(stats[TariffCategory::Premium], 1);
    EXPECT_EQ(stats[TariffCategory::Family], 1);

    EXPECT_TRUE(catalog.removeTariffByIndex(0));
    EXPECT_EQ(catalog.getCount(), 2);
}

TEST_F(MobileOperatorTest, FileStorageTextAndBinaryRoundTrip) {
    TariffCatalog original(10);
    original.addTariff(new BasicTariff("Базовый", 350.0, 300, 15, 2.0));
    original.addTariff(new PremiumTariff("Ультра", 1500.0, 5000, 200, true, 1000));

    std::string error;
    const std::string txtPath = "test_tariffs_tmp.txt";
    const std::string binPath = "test_tariffs_tmp.bin";

    ASSERT_TRUE(TariffFileStorage::saveToFile(txtPath, original, error)) << error;
    TariffCatalog loadedTxt(10);
    ASSERT_TRUE(TariffFileStorage::loadFromFile(txtPath, loadedTxt, error)) << error;
    EXPECT_EQ(loadedTxt.getCount(), 2);
    EXPECT_EQ(loadedTxt.getTariffAt(1)->getName(), "Ультра");

    ASSERT_TRUE(TariffFileStorage::saveToBinaryFile(binPath, original, error)) << error;
    TariffCatalog loadedBin(10);
    ASSERT_TRUE(TariffFileStorage::loadFromBinaryFile(binPath, loadedBin, error)) << error;
    EXPECT_EQ(loadedBin.getCount(), 2);
    EXPECT_DOUBLE_EQ(loadedBin.getTariffAt(0)->getMonthlyFee(), 350.0);
    EXPECT_FALSE(TariffFileStorage::loadFromBinaryFile("non_existent_file.bin", loadedBin, error));

    std::filesystem::remove(txtPath);
    std::filesystem::remove(binPath);
}