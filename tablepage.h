#pragma once
#include <QtWidgets>
#include <memory>
#include "table.h"

/// <summary>Вкладка с данными одной таблицы и кнопками действий.</summary>
class TablePage : public QWidget
{
public:
    /// <summary>Создаёт вкладку.</summary>
    /// <param name="table">Объект таблицы, вкладка становится его владельцем</param>
    explicit TablePage(Table *table);
    /// <summary>Заново загружает данные из базы.</summary>
    void reload();
    /// <summary>Название таблицы для вкладки.</summary>
    /// <returns>Название</returns>
    QString title() const { return table->title(); }

private:
    /// <summary>Отображаемая таблица.</summary>
    std::unique_ptr<Table> table;
    /// <summary>Виджет со строками.</summary>
    QTableWidget *view;
    /// <summary>Исходные значения строк.</summary>
    QVector<QVariantList> rows;      // исходные значения строк

    /// <summary>Открывает окно добавления.</summary>
    void add();
    /// <summary>Открывает окно изменения выбранной строки.</summary>
    void edit();
    /// <summary>Удаляет выбранную строку после подтверждения.</summary>
    void remove();
    /// <summary>Показывает окно записи и обновляет данные.</summary>
    /// <param name="row">Значения строки, пусто при добавлении</param>
    void openDialog(const QVariantList &row);
    /// <summary>Проверяет, выбрана ли строка.</summary>
    /// <returns>true, если выбрана</returns>
    bool hasSelection();
};
