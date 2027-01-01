-- 1. УДАЛЕНИЕ ТАБЛИЦ И СХЕМЫ (если существуют)

DROP TABLE IF EXISTS autosalon.sale_accessories;
DROP TABLE IF EXISTS autosalon.sales;
DROP TABLE IF EXISTS autosalon.accessories;
DROP TABLE IF EXISTS autosalon.employees;
DROP TABLE IF EXISTS autosalon.clients;
DROP TABLE IF EXISTS autosalon.cars;
DROP TABLE IF EXISTS autosalon.models;
DROP TABLE IF EXISTS autosalon.brands;

DROP SCHEMA IF EXISTS autosalon CASCADE;



-- 2. СОЗДАНИЕ СХЕМЫ И ТАБЛИЦ (если не существуют)

CREATE SCHEMA IF NOT EXISTS autosalon;
SET search_path = autosalon;

CREATE TABLE IF NOT EXISTS brands
(
    brand_id SERIAL PRIMARY KEY,
    name     VARCHAR(50) NOT NULL UNIQUE CHECK (LENGTH(TRIM(name)) >= 2),
    country  VARCHAR(50) NOT NULL
);

CREATE TABLE IF NOT EXISTS models
(
    model_id  SERIAL PRIMARY KEY,
    brand_id  INTEGER     NOT NULL REFERENCES brands (brand_id) ON DELETE RESTRICT,
    name      VARCHAR(50) NOT NULL,
    body_type VARCHAR(20) NOT NULL CHECK (body_type IN ('Седан', 'Хэтчбек', 'Универсал', 'Лифтбек',
                                                        'Кроссовер', 'Внедорожник', 'Минивэн', 'Купе', 'Пикап')),
    UNIQUE (brand_id, name)
);

CREATE TABLE IF NOT EXISTS cars
(
    car_id       SERIAL PRIMARY KEY,
    vin          CHAR(17)       NOT NULL UNIQUE CHECK (vin ~ '^[A-HJ-NPR-Z0-9]{17}$'),
    model_id     INTEGER        NOT NULL REFERENCES models (model_id) ON DELETE RESTRICT,
    color        VARCHAR(30)    NOT NULL,
    release_year SMALLINT       NOT NULL CHECK (release_year BETWEEN 1990 AND EXTRACT(YEAR FROM CURRENT_DATE) + 1),
    power_hp     SMALLINT       NOT NULL CHECK (power_hp BETWEEN 1 AND 2000),
    transmission VARCHAR(10)    NOT NULL CHECK (transmission IN ('МКПП', 'АКПП', 'Робот', 'Вариатор')),
    mileage      INTEGER        NOT NULL DEFAULT 0 CHECK (mileage >= 0),
    list_price   NUMERIC(12, 2) NOT NULL CHECK (list_price > 0),
    status       VARCHAR(15)    NOT NULL DEFAULT 'В наличии' CHECK (status IN ('В наличии', 'Забронирован', 'Продан'))
);

CREATE TABLE IF NOT EXISTS clients
(
    client_id SERIAL PRIMARY KEY,
    passport  VARCHAR(11)  NOT NULL UNIQUE CHECK (passport ~ '^\d{4} \d{6}$'),
    full_name VARCHAR(150) NOT NULL CHECK (LENGTH(TRIM(full_name)) >= 5),
    phone     VARCHAR(12)  NOT NULL CHECK (phone ~ '^\+7\d{10}$'),
    email     VARCHAR(100) UNIQUE CHECK (email LIKE '%_@_%._%'),
    address   VARCHAR(255)
);

CREATE TABLE IF NOT EXISTS employees
(
    employee_id  SERIAL PRIMARY KEY,
    personnel_no VARCHAR(10)  NOT NULL UNIQUE,
    full_name    VARCHAR(150) NOT NULL CHECK (LENGTH(TRIM(full_name)) >= 5),
    position     VARCHAR(50)  NOT NULL,
    phone        VARCHAR(12)  NOT NULL CHECK (phone ~ '^\+7\d{10}$'),
    hire_date    DATE         NOT NULL DEFAULT CURRENT_DATE CHECK (hire_date <= CURRENT_DATE)
);

CREATE TABLE IF NOT EXISTS sales
(
    sale_id        SERIAL PRIMARY KEY,
    contract_no    VARCHAR(20)    NOT NULL UNIQUE,
    sale_date      DATE           NOT NULL DEFAULT CURRENT_DATE,
    car_id         INTEGER        NOT NULL UNIQUE REFERENCES cars (car_id) ON DELETE RESTRICT,
    client_id      INTEGER        NOT NULL REFERENCES clients (client_id) ON DELETE RESTRICT,
    employee_id    INTEGER        NOT NULL REFERENCES employees (employee_id) ON DELETE RESTRICT,
    payment_method VARCHAR(20)    NOT NULL DEFAULT 'Наличные'
        CHECK (payment_method IN ('Наличные', 'Безналичный расчёт', 'Кредит', 'Trade-in')),
    sale_price     NUMERIC(12, 2) NOT NULL CHECK (sale_price > 0)
);

CREATE TABLE IF NOT EXISTS accessories
(
    accessory_id SERIAL PRIMARY KEY,
    article      VARCHAR(20)    NOT NULL UNIQUE,
    name         VARCHAR(100)   NOT NULL,
    category     VARCHAR(50)    NOT NULL,
    price        NUMERIC(10, 2) NOT NULL CHECK (price >= 0)
);

CREATE TABLE IF NOT EXISTS sale_accessories
(
    sale_id       INTEGER        NOT NULL REFERENCES sales (sale_id) ON DELETE CASCADE,
    accessory_id  INTEGER        NOT NULL REFERENCES accessories (accessory_id) ON DELETE RESTRICT,
    quantity      SMALLINT       NOT NULL DEFAULT 1 CHECK (quantity > 0),
    install_price NUMERIC(10, 2) NOT NULL CHECK (install_price >= 0),
    PRIMARY KEY (sale_id, accessory_id)
);


-- Триггеры: статус автомобиля всегда соответствует продажам

-- Оформили продажу -> "Продан"; удалили или сменили машину -> "В наличии"
CREATE OR REPLACE FUNCTION autosalon.sync_car_status() RETURNS trigger AS
$$
BEGIN
    IF TG_OP IN ('UPDATE', 'DELETE') THEN
        IF TG_OP = 'DELETE' OR OLD.car_id <> NEW.car_id THEN
            UPDATE autosalon.cars SET status = 'В наличии' WHERE car_id = OLD.car_id;
        END IF;
    END IF;
    IF TG_OP IN ('INSERT', 'UPDATE') THEN
        UPDATE autosalon.cars SET status = 'Продан' WHERE car_id = NEW.car_id;
    END IF;
    RETURN NULL;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_sales_car_status
    AFTER INSERT OR UPDATE OR DELETE ON sales
    FOR EACH ROW EXECUTE FUNCTION autosalon.sync_car_status();

-- Нельзя вручную "вернуть в наличие" машину, на которую есть договор
CREATE OR REPLACE FUNCTION autosalon.check_car_status() RETURNS trigger AS
$$
BEGIN
    IF NEW.status <> 'Продан' AND EXISTS (SELECT 1 FROM autosalon.sales WHERE car_id = NEW.car_id) THEN
        RAISE EXCEPTION 'Автомобиль уже продан: сначала удалите продажу';
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_cars_check_status
    BEFORE UPDATE OF status ON cars
    FOR EACH ROW EXECUTE FUNCTION autosalon.check_car_status();


-- 3. ЗАГРУЗКА ДАННЫХ

BEGIN;


DELETE FROM sale_accessories;
DELETE FROM sales;
DELETE FROM accessories;
DELETE FROM employees;
DELETE FROM clients;
DELETE FROM cars;
DELETE FROM models;
DELETE FROM brands;

ALTER SEQUENCE IF EXISTS brands_brand_id_seq RESTART WITH 1;
ALTER SEQUENCE IF EXISTS models_model_id_seq RESTART WITH 1;
ALTER SEQUENCE IF EXISTS cars_car_id_seq RESTART WITH 1;
ALTER SEQUENCE IF EXISTS clients_client_id_seq RESTART WITH 1;
ALTER SEQUENCE IF EXISTS employees_employee_id_seq RESTART WITH 1;
ALTER SEQUENCE IF EXISTS sales_sale_id_seq RESTART WITH 1;
ALTER SEQUENCE IF EXISTS accessories_accessory_id_seq RESTART WITH 1;


INSERT INTO brands (name, country)
VALUES ('Toyota', 'Япония'),
       ('Kia', 'Южная Корея');

INSERT INTO models (brand_id, name, body_type)
VALUES (1, 'Camry', 'Седан'),
       (1, 'RAV4', 'Кроссовер'),
       (2, 'Sportage', 'Кроссовер');

INSERT INTO cars (vin, model_id, color, release_year, power_hp, transmission, mileage, list_price, status)
VALUES ('XW7BF3HK70S100001', 1, 'Белый', 2025, 200, 'АКПП', 15, 3290000, 'Продан'),
       ('XW7BF3HK70S100002', 1, 'Чёрный', 2025, 200, 'АКПП', 12, 3290000, 'Продан'),
       ('Z94G2813BSR200003', 3, 'Серый', 2025, 150, 'АКПП', 8, 2790000, 'Продан'),
       ('JTMW43FV20D300004', 2, 'Синий', 2022, 199, 'Вариатор', 18500, 2850000, 'Продан');

INSERT INTO clients (passport, full_name, phone, email, address)
VALUES ('5712 345678', 'Иванов Иван Иванович', '+79121112233', 'ivanov@mail.ru', 'г. Пермь, ул. Ленина, 10-5'),
       ('5714 567890', 'Петрова Анна Сергеевна', '+79124445566', 'petrova@ya.ru', 'г. Пермь, ул. Мира, 5-23'),
       ('5709 112233', 'Сидоров Пётр Алексеевич', '+79027778899', 'sidorov@gmail.com', 'г. Краснокамск, ул. Шоссейная, 7');

INSERT INTO employees (personnel_no, full_name, position, phone, hire_date)
VALUES ('Т-017', 'Смирнов Алексей Викторович', 'Менеджер по продажам', '+73422001017', '2021-03-15'),
       ('Т-023', 'Козлова Мария Андреевна', 'Старший менеджер', '+73422001023', '2019-08-01');

INSERT INTO sales (contract_no, sale_date, car_id, client_id, employee_id, payment_method, sale_price)
VALUES ('Д-001', '2026-09-03', 1, 1, 1, 'Наличные', 3150000),
       ('Д-002', '2026-09-10', 3, 2, 2, 'Кредит', 2750000),
       ('Д-003', '2026-09-18', 2, 3, 1, 'Безналичный расчёт', 3290000),
       ('Д-004', '2026-10-02', 4, 1, 2, 'Trade-in', 2800000);

INSERT INTO accessories (article, name, category, price)
VALUES ('A-101', 'Коврики салона', 'Аксессуары', 6000),
       ('A-205', 'Охранная система', 'Безопасность', 45000),
       ('A-310', 'Колёсный диск R17', 'Шины и диски', 15000);

INSERT INTO sale_accessories (sale_id, accessory_id, quantity, install_price)
VALUES (1, 1, 1, 5500),
       (1, 2, 1, 45000),
       (2, 1, 1, 6000),
       (2, 3, 4, 14500),
       (3, 2, 1, 43000),
       (4, 1, 1, 6000);

COMMIT;