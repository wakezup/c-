#include "recorddialog.h"

RecordDialog::RecordDialog(const Table &table, const QVariantList &row, QWidget *parent)
    : QDialog(parent), table(table), fields(table.fields())
{
    setWindowTitle((row.isEmpty() ? "Добавление: " : "Изменение: ") + table.title());
    setMinimumWidth(420);
    auto *form = new QFormLayout(this);
    const int keyCount = table.keys().size();
    key = row.mid(0, keyCount);

    for (int i = 0; i < fields.size(); ++i) {
        QVariant value = row.isEmpty() ? QVariant() : row[keyCount + i];
        editors << createEditor(fields[i], value);
        form->addRow(fields[i].label + (fields[i].required ? " *" : ""), editors[i]);
    }
    auto *buttons = new QDialogButtonBox;
    buttons->addButton("Сохранить", QDialogButtonBox::AcceptRole);
    buttons->addButton("Отмена", QDialogButtonBox::RejectRole);
    form->addRow(buttons);
    connect(buttons, &QDialogButtonBox::accepted, this, [this] { accept(); });
    connect(buttons, &QDialogButtonBox::rejected, this, [this] { reject(); });
}

QWidget *RecordDialog::createEditor(const Field &f, const QVariant &value)
{
    const bool has = value.isValid();
    switch (f.type) {
    case FieldType::Text: {
        auto *edit = new QLineEdit(value.toString());
        edit->setMaxLength(int(f.max));
        edit->setPlaceholderText(f.hint);
        return edit;
    }
    case FieldType::Integer: {
        auto *spin = new QSpinBox;
        spin->setRange(int(f.min), int(f.max));
        if (has) spin->setValue(value.toInt());
        return spin;
    }
    case FieldType::Money: {
        auto *spin = new QDoubleSpinBox;
        spin->setRange(f.min, f.max);
        if (has) spin->setValue(value.toDouble());
        return spin;
    }
    case FieldType::Date: {
        auto *edit = new QDateEdit(has ? value.toDate() : QDate::currentDate());
        edit->setMaximumDate(QDate::currentDate());
        edit->setCalendarPopup(true);
        return edit;
    }
    default: {                                   // Choice и Lookup
        auto *box = new QComboBox;
        if (f.type == FieldType::Choice) {
            for (const QString &option : f.rule.split(';'))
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

QVariantList RecordDialog::values() const
{
    QVariantList list;
    for (QWidget *w : editors) {
        if (auto *edit = qobject_cast<QLineEdit *>(w)) {
            QString s = edit->text().trimmed();
            list << (s.isEmpty() ? QVariant() : QVariant(s));   // пусто = NULL
        }
        else if (auto *spin = qobject_cast<QSpinBox *>(w)) list << spin->value();
        else if (auto *money = qobject_cast<QDoubleSpinBox *>(w)) list << money->value();
        else if (auto *day = qobject_cast<QDateEdit *>(w)) list << day->date();
        else if (auto *box = qobject_cast<QComboBox *>(w)) list << box->currentData();
    }
    return list;
}

void RecordDialog::accept()
{
    const QVariantList data = values();
    for (int i = 0; i < fields.size(); ++i) {
        const Field &f = fields[i];
        const QString s = data[i].toString();
        bool ok = !s.isEmpty() || !f.required;
        if (ok && !s.isEmpty() && f.type == FieldType::Text)
            ok = QRegularExpression("^(?:" + f.rule + ")$").match(s).hasMatch();
        if (!ok) {
            QMessageBox::warning(this, "Проверьте ввод",
                "Поле «" + f.label + "» заполнено неверно.\n" + f.hint);
            editors[i]->setFocus();
            return;
        }
    }
    const QString error = key.isEmpty() ? table.insert(data) : table.update(data, key);
    if (error.isEmpty())
        QDialog::accept();
    else
        QMessageBox::critical(this, "База не приняла данные", error);
}
