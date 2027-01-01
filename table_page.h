#ifndef TABLE_PAGE_H_
#define TABLE_PAGE_H_

#include <QVariant>
#include <QVector>
#include <QtWidgets/QTableWidget>
#include <QtWidgets/QWidget>
#include <memory>

#include "table.h"

namespace autosalon {

/// <summary>Вкладка с данными одной таблицы и кнопками действий.</summary>
class TablePage : public QWidget {
 public:
  /// <summary>Создаёт вкладку.</summary>
  /// <param name="table">Объект таблицы, вкладка становится его
  /// владельцем</param>
  explicit TablePage(std::unique_ptr<Table> table);
  /// <summary>Заново загружает данные из базы.</summary>
  void Reload();
  /// <summary>Название таблицы для вкладки.</summary>
  /// <returns>Название</returns>
  QString Title() const { return table_->Title(); }

 private:
  /// <summary>Отображаемая таблица.</summary>
  std::unique_ptr<Table> table_;
  /// <summary>Виджет со строками.</summary>
  QTableWidget* view_;
  /// <summary>Исходные значения строк.</summary>
  QVector<QVariantList> rows_;  // исходные значения строк

  /// <summary>Открывает окно добавления.</summary>
  void Add();
  /// <summary>Открывает окно изменения выбранной строки.</summary>
  void Edit();
  /// <summary>Удаляет выбранную строку после подтверждения.</summary>
  void Remove();
  /// <summary>Показывает окно записи и обновляет данные.</summary>
  /// <param name="row">Значения строки, пусто при добавлении</param>
  void OpenDialog(const QVariantList& row);
  /// <summary>Проверяет, выбрана ли строка.</summary>
  /// <returns>true, если выбрана</returns>
  bool HasSelection();
};

}  // namespace autosalon

#endif  // TABLE_PAGE_H_
