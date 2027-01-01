#include "tablepage.h"
#include "recorddialog.h"

TablePage::TablePage(Table *t) : table(t), view(new QTableWidget)
{
    view->setSelectionBehavior(QAbstractItemView::SelectRows);
    view->setSelectionMode(QAbstractItemView::SingleSelection);
    view->setEditTriggers(QAbstractItemView::NoEditTriggers);

    auto *buttons = new QHBoxLayout;
    auto addButton = [&](const QString &caption, void (TablePage::*action)()) {
        auto *button = new QPushButton(caption);
        buttons->addWidget(button);
        connect(button, &QPushButton::clicked, this, action);
    };
    addButton("Добавить", &TablePage::add);
    addButton("Изменить", &TablePage::edit);
    addButton("Удалить", &TablePage::remove);
    addButton("Обновить", &TablePage::reload);
    buttons->addStretch();

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(buttons);
    layout->addWidget(view);
    connect(view, &QTableWidget::cellDoubleClicked, this, [this] { edit(); });
}

void TablePage::reload()
{
    const QVector<Field> fields = table->fields();
    const int keyCount = table->keys().size();

    QStringList headers;
    QVector<QMap<int, QString>> names(fields.size());   // id -> понятное название
    for (int i = 0; i < fields.size(); ++i) {
        headers << fields[i].label;
        if (fields[i].type == FieldType::Lookup) {
            QSqlQuery q(fields[i].rule);
            while (q.next())
                names[i][q.value(0).toInt()] = q.value(1).toString();
        }
    }

    view->setRowCount(0);
    view->setColumnCount(fields.size());
    view->setHorizontalHeaderLabels(headers);
    rows.clear();

    QSqlQuery query = table->select();
    while (query.next()) {
        QVariantList row;
        for (int c = 0; c < keyCount + fields.size(); ++c)
            row << (query.isNull(c) ? QVariant() : query.value(c));
        rows << row;

        const int r = view->rowCount();
        view->insertRow(r);
        for (int i = 0; i < fields.size(); ++i) {
            const QVariant v = row[keyCount + i];
            QString s = v.toString();
            if (fields[i].type == FieldType::Lookup) s = names[i].value(v.toInt());
            if (fields[i].type == FieldType::Date)   s = v.toDate().toString("dd.MM.yyyy");
            if (fields[i].type == FieldType::Money)  s = QString::number(v.toDouble(), 'f', 2);
            view->setItem(r, i, new QTableWidgetItem(s));
        }
    }
    view->resizeColumnsToContents();
}

bool TablePage::hasSelection()
{
    if (!view->selectionModel()->selectedRows().isEmpty())
        return true;
    QMessageBox::information(this, "Подсказка", "Сначала выберите строку в таблице.");
    return false;
}

void TablePage::openDialog(const QVariantList &row)
{
    RecordDialog dialog(*table, row, this);
    if (dialog.exec() == QDialog::Accepted)
        reload();
}

void TablePage::add() { openDialog({}); }

void TablePage::edit()
{
    if (hasSelection())
        openDialog(rows[view->currentRow()]);
}

void TablePage::remove()
{
    if (!hasSelection())
        return;
    if (QMessageBox::question(this, "Удаление", "Удалить выбранную запись?") != QMessageBox::Yes)
        return;
    const QString error = table->remove(rows[view->currentRow()].mid(0, table->keys().size()));
    if (!error.isEmpty())
        QMessageBox::critical(this, "Не удалось удалить",
            "Возможно, на запись ссылаются другие таблицы.\n\n" + error);
    reload();
}
