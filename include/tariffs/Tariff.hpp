#pragma once

#include <ostream>
#include <stdexcept>
#include <string>

namespace mobile {

/**
 *  Тип тарифа мобильной связи.
 */
enum class TariffCategory {
    Basic,
    Premium,
    Family
};

/**
 *  Преобразует категорию тарифа в строку.
 *  category Категория тарифа.
 *  Название категории.
 */
inline std::string toString(TariffCategory category) {
    switch (category) {
        case TariffCategory::Basic:
            return "Basic";
        case TariffCategory::Premium:
            return "Premium";
        case TariffCategory::Family:
            return "Family";
    }
    return "Unknown";
}

/**
 *  Абстрактный базовый класс тарифа мобильной связи.
 *
 * Определяет общий интерфейс для всех типов тарифов и хранит общие параметры:
 * название, абонентскую плату, пакет минут и объём интернет-трафика.
 */
class Tariff {
public:
    /**
     *  Конструктор базового тарифа с проверкой входных данных.
     *  name Название тарифа (не пустое).
     *  monthlyFee Ежемесячная абонентская плата (>= 0).
     *  minutes Пакет включённых минут (>= 0).
     *  gigabytes Объём интернет-трафика в ГБ (>= 0).
     *  std::invalid_argument При некорректных значениях параметров.
     */
    Tariff(std::string name, double monthlyFee, int minutes, int gigabytes)
        : name_(std::move(name)),
          monthlyFee_(monthlyFee),
          minutes_(minutes),
          gigabytes_(gigabytes) {
        validate();
    }

    virtual ~Tariff() = default;

    /**
     *  Возвращает название тарифа.
     */
    const std::string& getName() const noexcept { return name_; }

    /**
     *  Возвращает ежемесячную абонентскую плату.
     */
    double getMonthlyFee() const noexcept { return monthlyFee_; }

    /**
     *  Возвращает число включённых минут.
     */
    int getMinutes() const noexcept { return minutes_; }

    /**
     *  Возвращает объём интернет-трафика в ГБ.
     */
    int getGigabytes() const noexcept { return gigabytes_; }

    /**
     *  Устанавливает новую абонентскую плату.
     *  fee Новая стоимость (>= 0).
     *  std::invalid_argument Если стоимость отрицательная.
     */
    void setMonthlyFee(double fee) {
        if (!(fee >= 0.0) || fee > 1e9) {
            throw std::invalid_argument("Monthly fee must be a valid non-negative number");
        }
        monthlyFee_ = fee;
    }

    /**
     *  Возвращает категорию тарифа.
     */
    virtual TariffCategory getCategory() const noexcept = 0;

    /**
     *  Рассчитывает итоговую стоимость месяца с учётом специфики тарифа.
     *  activeUsers Количество активных абонентов/линий (>= 1).
     *  Итоговая стоимость.
     */
    virtual double calculateTotalCost(int activeUsers = 1) const = 0;

    /**
     * Выводит подробное описание тарифа в поток.
     * os Выходной поток.
     */
    virtual void printDetails(std::ostream& os) const = 0;

private:
    std::string name_;
    double monthlyFee_;
    int minutes_;
    int gigabytes_;

    void validate() const {
        if (name_.empty()) {
            throw std::invalid_argument("Tariff name cannot be empty");
        }
        if (!(monthlyFee_ >= 0.0) || monthlyFee_ > 1e9) {
            throw std::invalid_argument("Monthly fee must be non-negative");
        }
        if (minutes_ < 0) {
            throw std::invalid_argument("Minutes cannot be negative");
        }
        if (gigabytes_ < 0) {
            throw std::invalid_argument("Gigabytes cannot be negative");
        }
    }
};

}
