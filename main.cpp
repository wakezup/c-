#include <QtWidgets>
#include "tablepage.h"
#include "tables.h"

/// <summary>Точка входа: подключается к базе и открывает главное окно.</summary>
/// <param name="argc">Число аргументов</param>
/// <param name="argv">Аргументы</param>
/// <returns>Код завершения</returns>
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Параметры подключения: поменяйте под свой сервер
    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("localhost");
    db.setPort(5432);
    db.setDatabaseName("postgres");
    db.setUserName("postgres");

    bool entered = false;
    db.setPassword(QInputDialog::getText(nullptr, "Подключение", "Пароль PostgreSQL:",
                                         QLineEdit::Password, "", &entered));
    if (!entered)
        return 0;
    if (!db.open()) {
        QMessageBox::critical(nullptr, "Нет подключения", db.lastError().text());
        return 1;
    }
    QSqlQuery("SET search_path = autosalon");

    QTabWidget window;
    const QList<Table *> tables = { new Brands, new Models, new Cars, new Clients,
        new Employees, new Sales, new Accessories, new SaleAccessories };
    for (Table *table : tables) {
        auto *page = new TablePage(table);
        window.addTab(page, page->title());
        page->reload();
    }
    // при переключении вкладки подтягиваем свежие данные
    QObject::connect(&window, &QTabWidget::currentChanged, [&window](int i) {
        static_cast<TablePage *>(window.widget(i))->reload();
    });
    window.setWindowTitle("Автосалон");
    window.resize(1100, 600);
    window.show();
    return app.exec();
}
