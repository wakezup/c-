#pragma once
#include <QtSql>

/// <summary>Вид поля: определяет элемент ввода в форме.</summary>
enum class FieldType { Text, Integer, Money, Date, Choice, Lookup };

/// <summary>Описание одного столбца таблицы и правил его проверки.</summary>
struct Field
{
    QString column;          // имя столбца в БД
    QString label;           // подпись для пользователя
    FieldType type;
    QString rule;            // шаблон, список вариантов или SQL-запрос
    QString hint;            // пример правильного ввода
    double min = 0;
    double max = 0;
    bool required = true;
};

/// <summary>Базовый класс таблицы: чтение, добавление, изменение и удаление.</summary>
class Table
{
public:
    /// <summary>Виртуальный деструктор базового класса.</summary>
    virtual ~Table() = default;
    /// <summary>Имя таблицы в базе данных.</summary>
    /// <returns>Имя таблицы</returns>
    virtual QString name() const = 0;
    /// <summary>Название вкладки.</summary>
    /// <returns>Название для пользователя</returns>
    virtual QString title() const = 0;
    /// <summary>Редактируемые поля таблицы.</summary>
    /// <returns>Список описаний полей</returns>
    virtual QVector<Field> fields() const = 0;
    /// <summary>Первичный ключ таблицы.</summary>
    /// <returns>Имена столбцов ключа</returns>
    virtual QStringList keys() const = 0;

    /// <summary>Читает все записи: сначала ключ, затем поля.</summary>
    /// <returns>Выполненный запрос</returns>
    QSqlQuery select() const;
    /// <summary>Добавляет запись.</summary>
    /// <param name="values">Значения в порядке полей</param>
    /// <returns>Текст ошибки или пустая строка</returns>
    QString insert(const QVariantList &values) const;
    /// <summary>Изменяет запись.</summary>
    /// <param name="values">Новые значения полей</param>
    /// <param name="key">Значения ключа записи</param>
    /// <returns>Текст ошибки или пустая строка</returns>
    QString update(const QVariantList &values, const QVariantList &key) const;
    /// <summary>Удаляет запись.</summary>
    /// <param name="key">Значения ключа записи</param>
    /// <returns>Текст ошибки или пустая строка</returns>
    QString remove(const QVariantList &key) const;

private:
    /// <summary>Имена редактируемых столбцов.</summary>
    /// <returns>Список столбцов</returns>
    QStringList columns() const;
    /// <summary>Строит условие поиска по ключу.</summary>
    /// <returns>Часть SQL с WHERE</returns>
    QString where() const;
    /// <summary>Выполняет запрос с параметрами.</summary>
    /// <param name="sql">Текст запроса</param>
    /// <param name="values">Значения параметров</param>
    /// <returns>Текст ошибки или пустая строка</returns>
    static QString run(const QString &sql, const QVariantList &values);
};
