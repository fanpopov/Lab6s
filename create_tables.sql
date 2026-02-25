DROP TABLE IF EXISTS purchases;
DROP TABLE IF EXISTS games;
DROP TABLE IF EXISTS platforms;
DROP TABLE IF EXISTS publishers;
DROP TABLE IF EXISTS countries;

CREATE TABLE countries (
    country_id SERIAL PRIMARY KEY,
    code VARCHAR(2) NOT NULL UNIQUE,
    name VARCHAR(100) NOT NULL
);

CREATE TABLE publishers (
    publisher_id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    base_country_id INTEGER REFERENCES countries(country_id) ON DELETE SET NULL
);

CREATE TABLE platforms (
    platform_id SERIAL PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    manufacturer VARCHAR(100),
    user_base INTEGER CHECK (user_base > 0)  -- количество активных игроков (аналог capacity)
);

CREATE TABLE games (
    game_id SERIAL PRIMARY KEY,
    title VARCHAR(200) NOT NULL,
    platform_id INTEGER REFERENCES platforms(platform_id) ON DELETE SET NULL,
    publisher_id INTEGER REFERENCES publishers(publisher_id) ON DELETE CASCADE,
    dev_country_id INTEGER REFERENCES countries(country_id) ON DELETE SET NULL,
    pub_country_id INTEGER REFERENCES countries(country_id) ON DELETE SET NULL,
    release_date TIMESTAMP NOT NULL,
    status VARCHAR(20) DEFAULT 'Announced',
    price DECIMAL(10, 2) NOT NULL
);

CREATE TABLE purchases (
    purchase_id SERIAL PRIMARY KEY,
    game_id INTEGER REFERENCES games(game_id) ON DELETE CASCADE,
    player_name VARCHAR(150) NOT NULL,
    email VARCHAR(100) NOT NULL,
    license_key VARCHAR(50),
    purchase_date DATE DEFAULT CURRENT_DATE
);
