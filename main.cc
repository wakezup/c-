#include <QtSql/QSqlDatabase>
#include <QtSql/QSqlError>
#include <QtSql/QSqlQuery>
#include <QtWidgets>
#include <memory>
#include <utility>

#include "table_page.h"
#include "tables.h"

/// <summary>Точка входа: подключается к базе и открывает главное
/// окно.</summary> <param name="argc">Число аргументов</param> <param
/// name="argv">Аргументы</param> <returns>Код завершения</returns>
int main(int argc, char* argv[]) {
  QApplication app(argc, argv);

  // Параметры подключения: поменяйте под свой сервер
  QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
  db.setHostName("localhost");
  db.setPort(5432);
  db.setDatabaseName("postgres");
  db.setUserName("postgres");

  bool entered = false;
  db.setPassword(QInputDialog::getText(
      nullptr, "Подключение", "Пароль PostgreSQL:", QLineEdit::Password, "",
      &entered));
  if (!entered) return 0;
  if (!db.open()) {
    QMessageBox::critical(nullptr, "Нет подключения", db.lastError().text());
    return 1;
  }
  QSqlQuery("SET search_path = autosalon");

  QTabWidget window;
  auto add_page = [&window](std::unique_ptr<autosalon::Table> table) {
    auto* page = new autosalon::TablePage(std::move(table));
    window.addTab(page, page->Title());
    page->Reload();
  };
  add_page(std::make_unique<autosalon::Brands>());
  add_page(std::make_unique<autosalon::Models>());
  add_page(std::make_unique<autosalon::Cars>());
  add_page(std::make_unique<autosalon::Clients>());
  add_page(std::make_unique<autosalon::Employees>());
  add_page(std::make_unique<autosalon::Sales>());
  add_page(std::make_unique<autosalon::Accessories>());
  add_page(std::make_unique<autosalon::SaleAccessories>());
  // при переключении вкладки подтягиваем свежие данные
  QObject::connect(&window, &QTabWidget::currentChanged, [&window](int i) {
    static_cast<autosalon::TablePage*>(window.widget(i))->Reload();
  });
  window.setWindowTitle("Автосалон");
  window.resize(1100, 600);
  window.show();
  return app.exec();
}
