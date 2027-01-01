#include "table.h"

QStringList Table::columns() const
{
    QStringList list;
    for (const Field &f : fields())
        list << f.column;
    return list;
}

QString Table::where() const
{
    return " WHERE " + keys().join(" = ? AND ") + " = ?";
}

QString Table::run(const QString &sql, const QVariantList &values)
{
    QSqlQuery query;
    query.prepare(sql);                 // параметры защищают от SQL-инъекций
    for (const QVariant &v : values)
        query.addBindValue(v);
    return query.exec() ? QString() : query.lastError().text();
}

QSqlQuery Table::select() const
{
    return QSqlQuery(QString("SELECT %1 FROM %2 ORDER BY %3")
        .arg((keys() + columns()).join(", "), name(), keys().join(", ")));
}

QString Table::insert(const QVariantList &values) const
{
    QStringList marks;
    for (int i = 0; i < values.size(); ++i)
        marks << "?";
    return run(QString("INSERT INTO %1 (%2) VALUES (%3)")
        .arg(name(), columns().join(", "), marks.join(", ")), values);
}

QString Table::update(const QVariantList &values, const QVariantList &key) const
{
    return run("UPDATE " + name() + " SET " + columns().join(" = ?, ") + " = ?" + where(),
               values + key);
}

QString Table::remove(const QVariantList &key) const
{
    return run("DELETE FROM " + name() + where(), key);
}
