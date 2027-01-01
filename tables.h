#ifndef TABLES_H_
#define TABLES_H_

#include <QDate>
#include <QString>
#include <QStringList>
#include <QVector>

#include "table.h"

namespace autosalon {

// Короткие функции, чтобы описания полей читались в одну строку
/// <summary>Создаёт текстовое поле.</summary>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <param name="max">Максимальная длина</param>
/// <param name="pattern">Регулярное выражение</param>
/// <param name="hint">Пример ввода</param>
/// <param name="required">Обязательное ли поле</param>
/// <returns>Описание поля</returns>
inline Field TextField(QString col, QString label, int max,
                       QString pattern = ".*\\S.*", QString hint = "",
                       bool required = true) {
  return {col,  label, FieldType::kText,         pattern,
          hint, 0,     static_cast<double>(max), required};
}
/// <summary>Создаёт поле целого числа.</summary>
/// <param name="min">Минимум</param>
/// <param name="max">Максимум</param>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <returns>Описание поля</returns>
inline Field IntegerField(QString col, QString label, int min, int max) {
  return {col,
          label,
          FieldType::kInteger,
          "",
          "",
          static_cast<double>(min),
          static_cast<double>(max)};
}
/// <summary>Создаёт денежное поле.</summary>
/// <param name="min">Минимальная сумма</param>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <returns>Описание поля</returns>
inline Field MoneyField(QString col, QString label, double min = 0.01) {
  return {col, label, FieldType::kMoney, "", "", min, 99999999.99};
}
/// <summary>Создаёт поле даты.</summary>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <returns>Описание поля</returns>
inline Field DateField(QString col, QString label) {
  return {col, label, FieldType::kDate, "", ""};
}
/// <summary>Создаёт поле выбора из списка.</summary>
/// <param name="options">Варианты через точку с запятой</param>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <returns>Описание поля</returns>
inline Field ChoiceField(QString col, QString label, QString options) {
  return {col, label, FieldType::kChoice, options, ""};
}
/// <summary>Создаёт поле внешнего ключа.</summary>
/// <param name="sql">Запрос, возвращающий id и название</param>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <returns>Описание поля</returns>
inline Field LookupField(QString col, QString label, QString sql) {
  return {col, label, FieldType::kLookup, sql, ""};
}

/// <summary>Шаблон номера телефона.</summary>
inline constexpr char kPhonePattern[] = "\\+7\\d{10}";

/// <summary>Таблица марок автомобилей.</summary>
class Brands : public Table {
 public:
  /// <inheritdoc/>
  QString Name() const override { return "brands"; }
  /// <inheritdoc/>
  QString Title() const override { return "Марки"; }
  /// <inheritdoc/>
  QStringList Keys() const override { return {"brand_id"}; }
  /// <inheritdoc/>
  QVector<Field> Fields() const override {
    return {TextField("name", "Название", 50, "\\s*\\S.*\\S\\s*",
                      "не короче 2 символов"),
            TextField("country", "Страна", 50)};
  }
};

/// <summary>Таблица моделей.</summary>
class Models : public Table {
 public:
  /// <inheritdoc/>
  QString Name() const override { return "models"; }
  /// <inheritdoc/>
  QString Title() const override { return "Модели"; }
  /// <inheritdoc/>
  QStringList Keys() const override { return {"model_id"}; }
  /// <inheritdoc/>
  QVector<Field> Fields() const override {
    return {LookupField("brand_id", "Марка",
                        "SELECT brand_id, name FROM brands ORDER BY name"),
            TextField("name", "Модель", 50),
            ChoiceField("body_type", "Кузов",
                        "Седан;Хэтчбек;Универсал;Лифтбек;Кроссовер;Внедорожник;"
                        "Минивэн;Купе;Пикап")};
  }
};

/// <summary>Таблица автомобилей.</summary>
class Cars : public Table {
 public:
  /// <inheritdoc/>
  QString Name() const override { return "cars"; }
  /// <inheritdoc/>
  QString Title() const override { return "Автомобили"; }
  /// <inheritdoc/>
  QStringList Keys() const override { return {"car_id"}; }
  /// <inheritdoc/>
  QVector<Field> Fields() const override {
    return {
        TextField("vin", "VIN", 17, "[A-HJ-NPR-Z0-9]{17}",
                  "17 символов: латиница без I, O, Q и цифры"),
        LookupField("model_id", "Модель",
                    "SELECT model_id, b.name || ' ' || m.name FROM models m "
                    "JOIN brands b USING (brand_id) ORDER BY 2"),
        TextField("color", "Цвет", 30),
        IntegerField("release_year", "Год выпуска", 1990,
                     QDate::currentDate().year() + 1),
        IntegerField("power_hp", "Мощность, л.с.", 1, 2000),
        ChoiceField("transmission", "Коробка", "МКПП;АКПП;Робот;Вариатор"),
        IntegerField("mileage", "Пробег, км", 0, 2000000),
        MoneyField("list_price", "Цена, ₽"),
        ChoiceField("status", "Статус", "В наличии;Забронирован;Продан")};
  }
};

/// <summary>Таблица клиентов.</summary>
class Clients : public Table {
 public:
  /// <inheritdoc/>
  QString Name() const override { return "clients"; }
  /// <inheritdoc/>
  QString Title() const override { return "Клиенты"; }
  /// <inheritdoc/>
  QStringList Keys() const override { return {"client_id"}; }
  /// <inheritdoc/>
  QVector<Field> Fields() const override {
    return {
        TextField("passport", "Паспорт", 11, "\\d{4} \\d{6}", "5712 345678"),
        TextField("full_name", "ФИО", 150, "\\s*\\S.{3,}\\S\\s*",
                  "не короче 5 символов"),
        TextField("phone", "Телефон", 12, kPhonePattern, "+79121112233"),
        TextField("email", "Email", 100, "\\S+@\\S+\\.\\S+", "name@mail.ru",
                  false),
        TextField("address", "Адрес", 255, ".*", "", false)};
  }
};

/// <summary>Таблица сотрудников.</summary>
class Employees : public Table {
 public:
  /// <inheritdoc/>
  QString Name() const override { return "employees"; }
  /// <inheritdoc/>
  QString Title() const override { return "Сотрудники"; }
  /// <inheritdoc/>
  QStringList Keys() const override { return {"employee_id"}; }
  /// <inheritdoc/>
  QVector<Field> Fields() const override {
    return {TextField("personnel_no", "Табельный №", 10),
            TextField("full_name", "ФИО", 150, "\\s*\\S.{3,}\\S\\s*",
                      "не короче 5 символов"),
            TextField("position", "Должность", 50),
            TextField("phone", "Телефон", 12, kPhonePattern, "+73422001017"),
            DateField("hire_date", "Дата приёма")};
  }
};

/// <summary>Таблица продаж.</summary>
class Sales : public Table {
 public:
  /// <inheritdoc/>
  QString Name() const override { return "sales"; }
  /// <inheritdoc/>
  QString Title() const override { return "Продажи"; }
  /// <inheritdoc/>
  QStringList Keys() const override { return {"sale_id"}; }
  /// <inheritdoc/>
  QVector<Field> Fields() const override {
    return {
        TextField("contract_no", "Договор №", 20),
        DateField("sale_date", "Дата продажи"),
        LookupField("car_id", "Автомобиль",
                    "SELECT car_id, vin FROM cars ORDER BY vin"),
        LookupField("client_id", "Клиент",
                    "SELECT client_id, full_name FROM clients ORDER BY 2"),
        LookupField("employee_id", "Сотрудник",
                    "SELECT employee_id, full_name FROM employees ORDER BY 2"),
        ChoiceField("payment_method", "Оплата",
                    "Наличные;Безналичный расчёт;Кредит;Trade-in"),
        MoneyField("sale_price", "Сумма, ₽")};
  }
};

/// <summary>Таблица дополнительного оборудования.</summary>
class Accessories : public Table {
 public:
  /// <inheritdoc/>
  QString Name() const override { return "accessories"; }
  /// <inheritdoc/>
  QString Title() const override { return "Аксессуары"; }
  /// <inheritdoc/>
  QStringList Keys() const override { return {"accessory_id"}; }
  /// <inheritdoc/>
  QVector<Field> Fields() const override {
    return {TextField("article", "Артикул", 20),
            TextField("name", "Название", 100),
            TextField("category", "Категория", 50),
            MoneyField("price", "Цена, ₽", 0)};
  }
};

/// <summary>Таблица аксессуаров в продажах (составной ключ).</summary>
class SaleAccessories : public Table {
 public:
  /// <inheritdoc/>
  QString Name() const override { return "sale_accessories"; }
  /// <inheritdoc/>
  QString Title() const override { return "Аксессуары в продажах"; }
  /// <inheritdoc/>
  QStringList Keys() const override { return {"sale_id", "accessory_id"}; }
  /// <inheritdoc/>
  QVector<Field> Fields() const override {
    return {
        LookupField("sale_id", "Договор",
                    "SELECT sale_id, contract_no FROM sales ORDER BY 2"),
        LookupField("accessory_id", "Аксессуар",
                    "SELECT accessory_id, name FROM accessories ORDER BY 2"),
        IntegerField("quantity", "Количество", 1, 32767),
        MoneyField("install_price", "Цена с установкой, ₽", 0)};
  }
};

}  // namespace autosalon

#endif  // TABLES_H_
