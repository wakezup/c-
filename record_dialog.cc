#include "record_dialog.h"

#include <QRegularExpression>
#include <QtSql/QSqlQuery>
#include <QtWidgets>

namespace autosalon {

RecordDialog::RecordDialog(const Table& table, const QVariantList& row,
                           QWidget* parent)
    : QDialog(parent), table_(table), fields_(table.Fields()) {
  setWindowTitle((row.isEmpty() ? "Добавление: " : "Изменение: ") +
                 table_.Title());
  setMinimumWidth(420);
  auto* form = new QFormLayout(this);
  const int key_count = table_.Keys().size();
  key_ = row.mid(0, key_count);

  for (int i = 0; i < fields_.size(); ++i) {
    QVariant value = row.isEmpty() ? QVariant() : row[key_count + i];
    editors_ << CreateEditor(fields_[i], value);
    form->addRow(fields_[i].label + (fields_[i].required ? " *" : ""),
                 editors_[i]);
  }
  auto* buttons = new QDialogButtonBox;
  buttons->addButton("Сохранить", QDialogButtonBox::AcceptRole);
  buttons->addButton("Отмена", QDialogButtonBox::RejectRole);
  form->addRow(buttons);
  connect(buttons, &QDialogButtonBox::accepted, this, [this] { accept(); });
  connect(buttons, &QDialogButtonBox::rejected, this, [this] { reject(); });
}

QWidget* RecordDialog::CreateEditor(const Field& f, const QVariant& value) {
  const bool has = value.isValid();
  switch (f.type) {
    case FieldType::kText: {
      auto* edit = new QLineEdit(value.toString());
      edit->setMaxLength(static_cast<int>(f.max));
      edit->setPlaceholderText(f.hint);
      return edit;
    }
    case FieldType::kInteger: {
      auto* spin = new QSpinBox;
      spin->setRange(static_cast<int>(f.min), static_cast<int>(f.max));
      if (has) spin->setValue(value.toInt());
      return spin;
    }
    case FieldType::kMoney: {
      auto* spin = new QDoubleSpinBox;
      spin->setRange(f.min, f.max);
      if (has) spin->setValue(value.toDouble());
      return spin;
    }
    case FieldType::kDate: {
      auto* edit = new QDateEdit(has ? value.toDate() : QDate::currentDate());
      edit->setMaximumDate(QDate::currentDate());
      edit->setCalendarPopup(true);
      return edit;
    }
    default: {  // Choice и Lookup
      auto* box = new QComboBox;
      if (f.type == FieldType::kChoice) {
        for (const QString& option : f.rule.split(';'))
          box->addItem(option, option);
      } else {
        QSqlQuery query(f.rule);
        while (query.next())
          box->addItem(query.value(1).toString(), query.value(0));
      }
      if (has) box->setCurrentIndex(box->findData(value));
      return box;
    }
  }
}

QVariantList RecordDialog::Values() const {
  QVariantList list;
  for (QWidget* w : editors_) {
    if (auto* edit = qobject_cast<QLineEdit*>(w)) {
      QString s = edit->text().trimmed();
      list << (s.isEmpty() ? QVariant() : QVariant(s));  // пусто = NULL
    } else if (auto* spin = qobject_cast<QSpinBox*>(w)) {
      list << spin->value();
    } else if (auto* money = qobject_cast<QDoubleSpinBox*>(w)) {
      list << money->value();
    } else if (auto* day = qobject_cast<QDateEdit*>(w)) {
      list << day->date();
    } else if (auto* box = qobject_cast<QComboBox*>(w)) {
      list << box->currentData();
    }
  }
  return list;
}

void RecordDialog::accept() {
  const QVariantList data = Values();
  for (int i = 0; i < fields_.size(); ++i) {
    const Field& f = fields_[i];
    const QString s = data[i].toString();
    bool ok = !s.isEmpty() || !f.required;
    if (ok && !s.isEmpty() && f.type == FieldType::kText)
      ok = QRegularExpression("^(?:" + f.rule + ")$").match(s).hasMatch();
    if (!ok) {
      QMessageBox::warning(
          this, "Проверьте ввод",
          "Поле «" + f.label + "» заполнено неверно.\n" + f.hint);
      editors_[i]->setFocus();
      return;
    }
  }
  const QString error =
      key_.isEmpty() ? table_.Insert(data) : table_.Update(data, key_);
  if (error.isEmpty())
    QDialog::accept();
  else
    QMessageBox::critical(this, "База не приняла данные", error);
}

}  // namespace autosalon
