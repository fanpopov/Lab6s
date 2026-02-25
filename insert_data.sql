INSERT INTO countries (code, name) VALUES
('RU', 'Россия'),
('US', 'США'),
('JP', 'Япония'),
('CA', 'Канада'),
('GB', 'Великобритания');

INSERT INTO publishers (name, base_country_id) VALUES
('Electronic Arts', (SELECT country_id FROM countries WHERE code = 'US')),
('Nintendo', (SELECT country_id FROM countries WHERE code = 'JP')),
('Ubisoft', (SELECT country_id FROM countries WHERE code = 'CA')),
('1C', (SELECT country_id FROM countries WHERE code = 'RU'));

INSERT INTO platforms (name, manufacturer, user_base) VALUES
('PlayStation 5', 'Sony', 50000000),
('Xbox Series X', 'Microsoft', 30000000),
('Nintendo Switch', 'Nintendo', 120000000),
('PC', 'Various', 1000000000);

INSERT INTO games (title, platform_id, publisher_id, dev_country_id, pub_country_id, release_date, status, price) VALUES
('FIFA 24', 1, 1, (SELECT country_id FROM countries WHERE code = 'CA'), (SELECT country_id FROM countries WHERE code = 'US'), '2024-09-27 00:00:00', 'Released', 59.99),
('The Legend of Zelda: Breath of the Wild 2', 3, 2, (SELECT country_id FROM countries WHERE code = 'JP'), (SELECT country_id FROM countries WHERE code = 'JP'), '2024-12-31 23:59:59', 'In Development', 69.99),
('Assassin''s Creed: Mirage', 1, 3, (SELECT country_id FROM countries WHERE code = 'CA'), (SELECT country_id FROM countries WHERE code = 'GB'), '2024-10-05 00:00:00', 'Released', 49.99),
('Far Cry 7', 2, 3, (SELECT country_id FROM countries WHERE code = 'CA'), (SELECT country_id FROM countries WHERE code = 'US'), '2025-03-15 10:00:00', 'Announced', 59.99),
('Корсары: Город потерянных кораблей', 4, 4, (SELECT country_id FROM countries WHERE code = 'RU'), (SELECT country_id FROM countries WHERE code = 'RU'), '2024-06-01 00:00:00', 'Cancelled', 19.99);

INSERT INTO purchases (game_id, player_name, email, license_key) VALUES
(1, 'Иван Петров', 'ivan@mail.ru', 'FIFA24-12345-ABCDE'),
(1, 'Джон Доу', 'john.doe@example.com', 'FIFA24-67890-FGHIJ'),
(3, 'Анна Смирнова', 'anna@gmail.com', 'ACMIR-11111-XXXXX'),
(4, 'Майкл Джордан', 'mj@nba.com', 'FC7-22222-YYYYY');
