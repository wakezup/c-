#ifndef TABLE_H_
#define TABLE_H_

#include <QString>
#include <QStringList>
#include <QVariant>
#include <QVector>
#include <QtSql/QSqlQuery>

namespace autosalon {

/// <summary>Вид поля: определяет элемент ввода в форме.</summary>
enum class FieldType { kText, kInteger, kMoney, kDate, kChoice, kLookup };

/// <summary>Описание одного столбца таблицы и правил его проверки.</summary>
struct Field {
  QString column;  // имя столбца в БД
  QString label;   // подпись для пользователя
  FieldType type;
  QString rule;  // шаблон, список вариантов или SQL-запрос
  QString hint;  // пример правильного ввода
  double min = 0;
  double max = 0;
  bool required = true;
};

/// <summary>Базовый класс таблицы: чтение, добавление, изменение и
/// удаление.</summary>
class Table {
 public:
  /// <summary>Конструктор; копирование таблиц запрещено.</summary>
  Table() = default;
  Table(const Table&) = delete;
  Table& operator=(const Table&) = delete;
  /// <summary>Виртуальный деструктор базового класса.</summary>
  virtual ~Table() = default;
  /// <summary>Имя таблицы в базе данных.</summary>
  /// <returns>Имя таблицы</returns>
  virtual QString Name() const = 0;
  /// <summary>Название вкладки.</summary>
  /// <returns>Название для пользователя</returns>
  virtual QString Title() const = 0;
  /// <summary>Редактируемые поля таблицы.</summary>
  /// <returns>Список описаний полей</returns>
  virtual QVector<Field> Fields() const = 0;
  /// <summary>Первичный ключ таблицы.</summary>
  /// <returns>Имена столбцов ключа</returns>
  virtual QStringList Keys() const = 0;

  /// <summary>Читает все записи: сначала ключ, затем поля.</summary>
  /// <returns>Выполненный запрос</returns>
  QSqlQuery Select() const;
  /// <summary>Добавляет запись.</summary>
  /// <param name="values">Значения в порядке полей</param>
  /// <returns>Текст ошибки или пустая строка</returns>
  QString Insert(const QVariantList& values) const;
  /// <summary>Изменяет запись.</summary>
  /// <param name="values">Новые значения полей</param>
  /// <param name="key">Значения ключа записи</param>
  /// <returns>Текст ошибки или пустая строка</returns>
  QString Update(const QVariantList& values, const QVariantList& key) const;
  /// <summary>Удаляет запись.</summary>
  /// <param name="key">Значения ключа записи</param>
  /// <returns>Текст ошибки или пустая строка</returns>
  QString Remove(const QVariantList& key) const;

 private:
  /// <summary>Имена редактируемых столбцов.</summary>
  /// <returns>Список столбцов</returns>
  QStringList Columns() const;
  /// <summary>Строит условие поиска по ключу.</summary>
  /// <returns>Часть SQL с WHERE</returns>
  QString Where() const;
  /// <summary>Выполняет запрос с параметрами.</summary>
  /// <param name="sql">Текст запроса</param>
  /// <param name="values">Значения параметров</param>
  /// <returns>Текст ошибки или пустая строка</returns>
  static QString Run(const QString& sql, const QVariantList& values);
};

}  // namespace autosalon

#endif  // TABLE_H_
