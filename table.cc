#include "table.h"

#include <QtSql/QSqlError>

namespace autosalon {

QStringList Table::Columns() const {
  QStringList list;
  for (const Field& f : Fields()) list << f.column;
  return list;
}

QString Table::Where() const {
  return " WHERE " + Keys().join(" = ? AND ") + " = ?";
}

QString Table::Run(const QString& sql, const QVariantList& values) {
  QSqlQuery query;
  query.prepare(sql);  // параметры защищают от SQL-инъекций
  for (const QVariant& v : values) query.addBindValue(v);
  return query.exec() ? QString() : query.lastError().text();
}

QSqlQuery Table::Select() const {
  return QSqlQuery(
      QString("SELECT %1 FROM %2 ORDER BY %3")
          .arg((Keys() + Columns()).join(", "), Name(), Keys().join(", ")));
}

QString Table::Insert(const QVariantList& values) const {
  QStringList marks;
  for (int i = 0; i < values.size(); ++i) marks << "?";
  return Run(QString("INSERT INTO %1 (%2) VALUES (%3)")
                 .arg(Name(), Columns().join(", "), marks.join(", ")),
             values);
}

QString Table::Update(const QVariantList& values,
                      const QVariantList& key) const {
  return Run("UPDATE " + Name() + " SET " + Columns().join(" = ?, ") + " = ?" +
                 Where(),
             values + key);
}

QString Table::Remove(const QVariantList& key) const {
  return Run("DELETE FROM " + Name() + Where(), key);
}

}  // namespace autosalon
