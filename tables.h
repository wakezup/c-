#pragma once
#include <QDate>
#include "table.h"

// Короткие функции, чтобы описания полей читались в одну строку
/// <summary>Создаёт текстовое поле.</summary>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <param name="max">Максимальная длина</param>
/// <param name="pattern">Регулярное выражение</param>
/// <param name="hint">Пример ввода</param>
/// <param name="required">Обязательное ли поле</param>
/// <returns>Описание поля</returns>
inline Field text(QString col, QString label, int max, QString pattern = ".*\\S.*",
                  QString hint = "", bool required = true)
{ return {col, label, FieldType::Text, pattern, hint, 0, double(max), required}; }
/// <summary>Создаёт поле целого числа.</summary>
/// <param name="min">Минимум</param>
/// <param name="max">Максимум</param>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <returns>Описание поля</returns>
inline Field integer(QString col, QString label, int min, int max)
{ return {col, label, FieldType::Integer, "", "", double(min), double(max)}; }
/// <summary>Создаёт денежное поле.</summary>
/// <param name="min">Минимальная сумма</param>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <returns>Описание поля</returns>
inline Field money(QString col, QString label, double min = 0.01)
{ return {col, label, FieldType::Money, "", "", min, 99999999.99}; }
/// <summary>Создаёт поле даты.</summary>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <returns>Описание поля</returns>
inline Field date(QString col, QString label)
{ return {col, label, FieldType::Date, "", ""}; }
/// <summary>Создаёт поле выбора из списка.</summary>
/// <param name="options">Варианты через точку с запятой</param>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <returns>Описание поля</returns>
inline Field choice(QString col, QString label, QString options)
{ return {col, label, FieldType::Choice, options, ""}; }
/// <summary>Создаёт поле внешнего ключа.</summary>
/// <param name="sql">Запрос, возвращающий id и название</param>
/// <param name="col">Имя столбца</param>
/// <param name="label">Подпись поля</param>
/// <returns>Описание поля</returns>
inline Field lookup(QString col, QString label, QString sql)
{ return {col, label, FieldType::Lookup, sql, ""}; }

/// <summary>Шаблон номера телефона.</summary>
const QString PHONE = "\\+7\\d{10}";

/// <summary>Таблица марок автомобилей.</summary>
class Brands : public Table
{
public:
    /// <inheritdoc/>
    QString name() const override { return "brands"; }
    /// <inheritdoc/>
    QString title() const override { return "Марки"; }
    /// <inheritdoc/>
    QStringList keys() const override { return {"brand_id"}; }
    /// <inheritdoc/>
    QVector<Field> fields() const override { return {
        text("name", "Название", 50, "\\s*\\S.*\\S\\s*", "не короче 2 символов"),
        text("country", "Страна", 50) }; }
};

/// <summary>Таблица моделей.</summary>
class Models : public Table
{
public:
    /// <inheritdoc/>
    QString name() const override { return "models"; }
    /// <inheritdoc/>
    QString title() const override { return "Модели"; }
    /// <inheritdoc/>
    QStringList keys() const override { return {"model_id"}; }
    /// <inheritdoc/>
    QVector<Field> fields() const override { return {
        lookup("brand_id", "Марка", "SELECT brand_id, name FROM brands ORDER BY name"),
        text("name", "Модель", 50),
        choice("body_type", "Кузов", "Седан;Хэтчбек;Универсал;Лифтбек;Кроссовер;Внедорожник;Минивэн;Купе;Пикап") }; }
};

/// <summary>Таблица автомобилей.</summary>
class Cars : public Table
{
public:
    /// <inheritdoc/>
    QString name() const override { return "cars"; }
    /// <inheritdoc/>
    QString title() const override { return "Автомобили"; }
    /// <inheritdoc/>
    QStringList keys() const override { return {"car_id"}; }
    /// <inheritdoc/>
    QVector<Field> fields() const override { return {
        text("vin", "VIN", 17, "[A-HJ-NPR-Z0-9]{17}", "17 символов: латиница без I, O, Q и цифры"),
        lookup("model_id", "Модель", "SELECT model_id, b.name || ' ' || m.name FROM models m "
                                     "JOIN brands b USING (brand_id) ORDER BY 2"),
        text("color", "Цвет", 30),
        integer("release_year", "Год выпуска", 1990, QDate::currentDate().year() + 1),
        integer("power_hp", "Мощность, л.с.", 1, 2000),
        choice("transmission", "Коробка", "МКПП;АКПП;Робот;Вариатор"),
        integer("mileage", "Пробег, км", 0, 2000000),
        money("list_price", "Цена, ₽"),
        choice("status", "Статус", "В наличии;Забронирован;Продан") }; }
};

/// <summary>Таблица клиентов.</summary>
class Clients : public Table
{
public:
    /// <inheritdoc/>
    QString name() const override { return "clients"; }
    /// <inheritdoc/>
    QString title() const override { return "Клиенты"; }
    /// <inheritdoc/>
    QStringList keys() const override { return {"client_id"}; }
    /// <inheritdoc/>
    QVector<Field> fields() const override { return {
        text("passport", "Паспорт", 11, "\\d{4} \\d{6}", "5712 345678"),
        text("full_name", "ФИО", 150, "\\s*\\S.{3,}\\S\\s*", "не короче 5 символов"),
        text("phone", "Телефон", 12, PHONE, "+79121112233"),
        text("email", "Email", 100, "\\S+@\\S+\\.\\S+", "name@mail.ru", false),
        text("address", "Адрес", 255, ".*", "", false) }; }
};

/// <summary>Таблица сотрудников.</summary>
class Employees : public Table
{
public:
    /// <inheritdoc/>
    QString name() const override { return "employees"; }
    /// <inheritdoc/>
    QString title() const override { return "Сотрудники"; }
    /// <inheritdoc/>
    QStringList keys() const override { return {"employee_id"}; }
    /// <inheritdoc/>
    QVector<Field> fields() const override { return {
        text("personnel_no", "Табельный №", 10),
        text("full_name", "ФИО", 150, "\\s*\\S.{3,}\\S\\s*", "не короче 5 символов"),
        text("position", "Должность", 50),
        text("phone", "Телефон", 12, PHONE, "+73422001017"),
        date("hire_date", "Дата приёма") }; }
};

/// <summary>Таблица продаж.</summary>
class Sales : public Table
{
public:
    /// <inheritdoc/>
    QString name() const override { return "sales"; }
    /// <inheritdoc/>
    QString title() const override { return "Продажи"; }
    /// <inheritdoc/>
    QStringList keys() const override { return {"sale_id"}; }
    /// <inheritdoc/>
    QVector<Field> fields() const override { return {
        text("contract_no", "Договор №", 20),
        date("sale_date", "Дата продажи"),
        lookup("car_id", "Автомобиль", "SELECT car_id, vin FROM cars ORDER BY vin"),
        lookup("client_id", "Клиент", "SELECT client_id, full_name FROM clients ORDER BY 2"),
        lookup("employee_id", "Сотрудник", "SELECT employee_id, full_name FROM employees ORDER BY 2"),
        choice("payment_method", "Оплата", "Наличные;Безналичный расчёт;Кредит;Trade-in"),
        money("sale_price", "Сумма, ₽") }; }
};

/// <summary>Таблица дополнительного оборудования.</summary>
class Accessories : public Table
{
public:
    /// <inheritdoc/>
    QString name() const override { return "accessories"; }
    /// <inheritdoc/>
    QString title() const override { return "Аксессуары"; }
    /// <inheritdoc/>
    QStringList keys() const override { return {"accessory_id"}; }
    /// <inheritdoc/>
    QVector<Field> fields() const override { return {
        text("article", "Артикул", 20),
        text("name", "Название", 100),
        text("category", "Категория", 50),
        money("price", "Цена, ₽", 0) }; }
};

/// <summary>Таблица аксессуаров в продажах (составной ключ).</summary>
class SaleAccessories : public Table
{
public:
    /// <inheritdoc/>
    QString name() const override { return "sale_accessories"; }
    /// <inheritdoc/>
    QString title() const override { return "Аксессуары в продажах"; }
    /// <inheritdoc/>
    QStringList keys() const override { return {"sale_id", "accessory_id"}; }
    /// <inheritdoc/>
    QVector<Field> fields() const override { return {
        lookup("sale_id", "Договор", "SELECT sale_id, contract_no FROM sales ORDER BY 2"),
        lookup("accessory_id", "Аксессуар", "SELECT accessory_id, name FROM accessories ORDER BY 2"),
        integer("quantity", "Количество", 1, 32767),
        money("install_price", "Цена с установкой, ₽", 0) }; }
};
