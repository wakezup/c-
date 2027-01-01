#include "table_page.h"

#include <QMap>
#include <QtSql/QSqlQuery>
#include <QtWidgets>
#include <utility>

#include "record_dialog.h"

namespace autosalon {

TablePage::TablePage(std::unique_ptr<Table> table)
    : table_(std::move(table)), view_(new QTableWidget) {
  view_->setSelectionBehavior(QAbstractItemView::SelectRows);
  view_->setSelectionMode(QAbstractItemView::SingleSelection);
  view_->setEditTriggers(QAbstractItemView::NoEditTriggers);

  auto* buttons = new QHBoxLayout;
  auto add_button = [&](const QString& caption, void (TablePage::*action)()) {
    auto* button = new QPushButton(caption);
    buttons->addWidget(button);
    connect(button, &QPushButton::clicked, this, action);
  };
  add_button("Добавить", &TablePage::Add);
  add_button("Изменить", &TablePage::Edit);
  add_button("Удалить", &TablePage::Remove);
  add_button("Обновить", &TablePage::Reload);
  buttons->addStretch();

  auto* layout = new QVBoxLayout(this);
  layout->addLayout(buttons);
  layout->addWidget(view_);
  connect(view_, &QTableWidget::cellDoubleClicked, this, [this] { Edit(); });
}

void TablePage::Reload() {
  const QVector<Field> fields = table_->Fields();
  const int key_count = table_->Keys().size();

  QStringList headers;
  QVector<QMap<int, QString>> names(fields.size());  // id -> понятное название
  for (int i = 0; i < fields.size(); ++i) {
    headers << fields[i].label;
    if (fields[i].type == FieldType::kLookup) {
      QSqlQuery q(fields[i].rule);
      while (q.next()) names[i][q.value(0).toInt()] = q.value(1).toString();
    }
  }

  view_->setRowCount(0);
  view_->setColumnCount(fields.size());
  view_->setHorizontalHeaderLabels(headers);
  rows_.clear();

  QSqlQuery query = table_->Select();
  while (query.next()) {
    QVariantList row;
    for (int c = 0; c < key_count + fields.size(); ++c)
      row << (query.isNull(c) ? QVariant() : query.value(c));
    rows_ << row;

    const int r = view_->rowCount();
    view_->insertRow(r);
    for (int i = 0; i < fields.size(); ++i) {
      const QVariant v = row[key_count + i];
      QString s = v.toString();
      if (fields[i].type == FieldType::kLookup) s = names[i].value(v.toInt());
      if (fields[i].type == FieldType::kDate)
        s = v.toDate().toString("dd.MM.yyyy");
      if (fields[i].type == FieldType::kMoney)
        s = QString::number(v.toDouble(), 'f', 2);
      view_->setItem(r, i, new QTableWidgetItem(s));
    }
  }
  view_->resizeColumnsToContents();
}

bool TablePage::HasSelection() {
  if (!view_->selectionModel()->selectedRows().isEmpty()) return true;
  QMessageBox::information(this, "Подсказка",
                           "Сначала выберите строку в таблице.");
  return false;
}

void TablePage::OpenDialog(const QVariantList& row) {
  RecordDialog dialog(*table_, row, this);
  if (dialog.exec() == QDialog::Accepted) Reload();
}

void TablePage::Add() { OpenDialog({}); }

void TablePage::Edit() {
  if (HasSelection()) OpenDialog(rows_[view_->currentRow()]);
}

void TablePage::Remove() {
  if (!HasSelection()) return;
  if (QMessageBox::question(this, "Удаление", "Удалить выбранную запись?") !=
      QMessageBox::Yes)
    return;
  const QString error =
      table_->Remove(rows_[view_->currentRow()].mid(0, table_->Keys().size()));
  if (!error.isEmpty())
    QMessageBox::critical(
        this, "Не удалось удалить",
        "Возможно, на запись ссылаются другие таблицы.\n\n" + error);
  Reload();
}

}  // namespace autosalon
