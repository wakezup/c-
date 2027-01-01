#pragma once
#include <QtWidgets>
#include "table.h"

/// <summary>Окно добавления и изменения записи с проверкой ввода.</summary>
class RecordDialog : public QDialog
{
public:
    /// <summary>Строит форму по описанию полей.</summary>
    /// <param name="table">Таблица</param>
    /// <param name="values">Ключ и поля записи, пусто при добавлении</param>
    /// <param name="parent">Родительское окно</param>
    RecordDialog(const Table &table, const QVariantList &values, QWidget *parent);
    /// <summary>Собирает введённые значения.</summary>
    /// <returns>Значения в порядке полей</returns>
    QVariantList values() const;
    /// <summary>Проверяет поля и сохраняет запись; закрывает окно только при успехе.</summary>
    void accept() override;

private:
    /// <summary>Таблица, с которой работает окно.</summary>
    const Table &table;
    /// <summary>Ключ изменяемой записи, пуст для новой.</summary>
    QVariantList key;               // пустой, если запись новая
    /// <summary>Описания полей формы.</summary>
    QVector<Field> fields;
    /// <summary>Элементы ввода в порядке полей.</summary>
    QVector<QWidget *> editors;

    /// <summary>Создаёт элемент ввода по виду поля.</summary>
    /// <param name="field">Описание поля</param>
    /// <param name="value">Текущее значение</param>
    /// <returns>Готовый виджет</returns>
    static QWidget *createEditor(const Field &field, const QVariant &value);
};
