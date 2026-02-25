#include "operations.h"


void showMenu() {
    cout << endl << string(40, '=');
    cout << "\n СИСТЕМА УПРАВЛЕНИЯ ИГРОВОЙ ИНДУСТРИЕЙ " << endl;
      cout <<  string(40, '=') << endl;

    cout << "1.  Все игры (каталог)" << endl;
    cout << "2.  Все платформы" << endl;
    cout << "3.  Все издатели" << endl;
     cout << endl << string(40, '=');
 
    cout << "\n ПОИСК " << endl;
    cout << string(40, '=') << endl;

    cout << "4.  Поиск игр по стране (разработки/издания)" << endl;
    cout << "5.  Платформы конкретного издателя" << endl;
    cout << endl << string(40, '=');

    cout << "\n ОПЕРАЦИИ "<< endl;
    cout << string(40, '=') << endl;

    cout << "6.  Купить игру (регистрация покупки)" << endl;
    cout << "7.  Обновить статус игры" << endl;
    cout << "8.  Удалить игру (отмена релиза)" << endl;
    cout << endl << string(40, '=');

    cout << "\n АНАЛИТИКА " << endl;
    cout <<  string(40, '=') << endl;

    cout << "9.  Популярные платформы (>1 игры)" << endl;
    cout << "10. Самая дорогая игра" << endl;
    cout << "11. Каталог игр по издателям" << endl;
    cout << "12. Общая статистика" << endl;
    cout << endl << string(40, '=');

    cout << "\n БЕЗОПАСНОСТЬ (SQL Injection)" << endl;
    cout  << string(40, '=') << endl;

    cout << "13. Уязвимый поиск покупателя" << endl;
    cout << "14. UNION инъекция (покупки)" << endl;
    cout << "15. Уязвимое удаление покупки" << endl;
    cout << endl << string(40, '=') << endl;

    cout << "\n0.  Выход" << endl;
}

// все игры
void viewAllGames(pqxx::work& txn) {
    cout << "\n--- Список всех игр ---" << endl;
    pqxx::result res = txn.exec(
        "SELECT g.title, g.release_date, g.status, g.price, "
        "       pl.name AS platform, pub.name AS publisher, "
        "       dc.name AS dev_country, pc.name AS pub_country "
        "FROM games g "
        "JOIN platforms pl ON g.platform_id = pl.platform_id "
        "JOIN publishers pub ON g.publisher_id = pub.publisher_id "
        "JOIN countries dc ON g.dev_country_id = dc.country_id "
        "JOIN countries pc ON g.pub_country_id = pc.country_id "
        "ORDER BY g.release_date"
    );
    for (const auto& row : res) {
        cout << "[" << row["title"].c_str() << "] "
             << row["platform"].c_str() << " | "
             << row["publisher"].c_str() << " | "
             << row["status"].c_str() << " | "
             << row["price"].as<double>() << " $" << endl;
    }
}

// все платформы
void viewAllPlatforms(pqxx::work& txn) {
    pqxx::result res = txn.exec(
        "SELECT name, manufacturer, user_base FROM platforms ORDER BY name"
    );
    for (const auto& row : res) {
        cout << row["name"].c_str() << " (" << row["manufacturer"].c_str()
             << ") - пользователей: " << row["user_base"].as<int>() << endl;
    }
}

// все издатели
void viewAllPublishers(pqxx::work& txn) {
    pqxx::result res = txn.exec(
        "SELECT p.name, c.name AS country "
        "FROM publishers p LEFT JOIN countries c ON p.base_country_id = c.country_id "
        "ORDER BY p.name"
    );
    for (const auto& row : res) {
        cout << row["name"].c_str() << " (" << row["country"].c_str() << ")" << endl;
    }
}

// пПоиск игр по стране
void searchGamesByCountry(pqxx::work& txn) {
    string countryName;
    cout << "Введите название страны (или часть): ";
    getline(cin, countryName);

    pqxx::result res = txn.exec_params(
        "SELECT g.title, dc.name as dev_country, pc.name as pub_country "
        "FROM games g "
        "JOIN countries dc ON g.dev_country_id = dc.country_id "
        "JOIN countries pc ON g.pub_country_id = pc.country_id "
        "WHERE dc.name ILIKE '%' || $1 || '%' OR pc.name ILIKE '%' || $1 || '%'",
        countryName
    );

    if (res.empty()) 
        cout << "Игр не найдено." << endl;
    else
        for (const auto& row : res) {
            cout << row["title"].c_str() << " (разработка: " << row["dev_country"].c_str()
                 << ", издание: " << row["pub_country"].c_str() << ")" << endl;
        }
}

// поиск платформ по издателю
void searchPlatformsByPublisher(pqxx::work& txn) {
    string publisherName;
    cout << "Введите название издателя: ";
    getline(cin, publisherName);

    pqxx::result res = txn.exec_params(
        "SELECT DISTINCT pl.name, pl.manufacturer, pl.user_base "
        "FROM platforms pl "
        "JOIN games g ON pl.platform_id = g.platform_id "
        "JOIN publishers pub ON g.publisher_id = pub.publisher_id "
        "WHERE pub.name ILIKE $1",
        publisherName
    );

    if (res.empty()) 
        cout << "Платформ не найдено." << endl;
    else
        for (const auto& row : res) {
            cout << row["name"].c_str() << " (" << row["manufacturer"].c_str()
                 << ") - пользователей: " << row["user_base"].as<int>() << endl;
        }
}

// регистрация покупки
void registerNewPurchase(pqxx::work& txn) {
    string title, playerName, email, license;
    
    cout << "Название игры: ";
    getline(cin, title);

    pqxx::result gameRes = txn.exec_params("SELECT game_id FROM games WHERE title = $1", title);
    if (gameRes.empty()) {
        cout << "Ошибка: Игра не найдена!" << endl;
        return;
    }
    int gameId = gameRes[0][0].as<int>();

    cout << "Имя игрока: ";
    getline(cin, playerName);
    cout << "Email: ";
    getline(cin, email);
    cout << "Лицензионный ключ: ";
    getline(cin, license);

    txn.exec_params(
        "INSERT INTO purchases (game_id, player_name, email, license_key) "
        "VALUES ($1, $2, $3, $4)",
        gameId, playerName, email, license
    );
    cout << "Покупка успешно зарегистрирована!" << endl;
}

//обновление статуса игры
void updateGameStatus(pqxx::work& txn) {
    string title, newStatus;
    cout << "Название игры: ";
    getline(cin, title);
    cout << "Новый статус (Announced/In Development/Released/Cancelled): ";
    getline(cin, newStatus);

    pqxx::result res = txn.exec_params(
        "UPDATE games SET status = $1 WHERE title = $2",
        newStatus, title
    );

    if (res.affected_rows() > 0) cout << "Статус обновлён." << endl;
    else cout << "Игра не найдена." << endl;
}

///удаление игры
void cancelGame(pqxx::work& txn) {
    string title;
    cout << "Введите название игры для удаления: ";
    getline(cin, title);

    pqxx::result res = txn.exec_params(
        "DELETE FROM games WHERE title = $1", title
    );

    cout << "Удалено записей: " << res.affected_rows() << endl;
}

// популярные платформы 
void showPopularPlatforms(pqxx::work& txn) {
    cout << "\n--- Платформы с более чем одной игрой ---" << endl;
    pqxx::result res = txn.exec(
        "SELECT pl.name, COUNT(g.game_id) as games_count "
        "FROM platforms pl "
        "JOIN games g ON pl.platform_id = g.platform_id "
        "GROUP BY pl.name "
        "HAVING COUNT(g.game_id) > 1 "
        "ORDER BY games_count DESC"
    );

    for (const auto& row : res) {
        cout << row["name"].c_str() << ": " << row["games_count"].as<int>() << " игр" << endl;
    }
}

// самая дорогая игра
void showMostExpensiveGame(pqxx::work& txn) {
    cout << "\n--- Самая дорогая игра ---" << endl;
    pqxx::result res = txn.exec(
        "SELECT title, price FROM games "
        "WHERE price = (SELECT MAX(price) FROM games)"
    );

    for (const auto& row : res) {
        cout << "Игра \"" << row["title"].c_str() 
             << "\" стоит " << row["price"].as<double>() << " $" << endl;
    }
}

// каталог игр по издателям
void showPublishersCatalog(pqxx::work& txn) {
    cout << "\n--- Игры по издателям ---" << endl;
    pqxx::result res = txn.exec(
        "SELECT pub.name AS publisher, COUNT(g.game_id) as games_count "
        "FROM publishers pub "
        "LEFT JOIN games g ON pub.publisher_id = g.publisher_id "
        "GROUP BY pub.name"
    );

    for (const auto& row : res) {
        cout << row["publisher"].c_str() << ": " << row["games_count"].as<int>() << " игр" << endl;
    }
}

// общая статистика
void showGeneralStats(pqxx::work& txn) {
    cout << "\n--- Общая статистика ---" << endl;
    pqxx::result res = txn.exec(
        "SELECT "
        "(SELECT COUNT(*) FROM games) as total_games, "
        "(SELECT AVG(price)::numeric(10,2) FROM games) as avg_price, "
        "(SELECT COUNT(*) FROM purchases) as total_purchases"
    );
    
    cout << "Всего игр: " << res[0]["total_games"].as<int>() << endl;
    cout << "Средняя цена: " << res[0]["avg_price"].as<double>() << " $" << endl;
    cout << "Продано копий: " << res[0]["total_purchases"].as<int>() << endl;
}

// уязвимый поиск покупателя
void demoVulnerableSearch(pqxx::work& txn) {
    string namePart;
    cout << "Введите имя покупателя: ";
    getline(cin, namePart);

    string query = "SELECT * FROM purchases WHERE player_name LIKE '%" + namePart + "%'";
    cout << "Выполняемый SQL: " << query << endl;

    try {
        pqxx::result res = txn.exec(query);
        for (const auto& row : res) {
            cout << "Покупка ID: " << row["purchase_id"].c_str() 
                 << ", Покупатель: " << row["player_name"].c_str() << endl;
        }
    } catch (const exception& e) {
        cout << "Ошибка SQL: " << e.what() << endl;
    }
   
}

//  UNION инъекция
void demoUnionInjection(pqxx::work& txn) {
    string idStr;
    cout << "Введите ID покупки: ";
    getline(cin, idStr);

    string query = "SELECT player_name, email FROM purchases WHERE purchase_id = " + idStr;
    cout << "Выполняемый SQL: " << query << endl;
    
    try {
        pqxx::result res = txn.exec(query);
        for (const auto& row : res) {
            cout << "Данные: " << row[0].c_str() << " | " << row[1].c_str() << endl;
        }
    } catch (const exception& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
    
}

// уязвимое удаление
void demoVulnerableDelete(pqxx::work& txn) {
    string email;
    cout << "Введите email покупателя для удаления покупок: ";
    getline(cin, email);

    string query = "DELETE FROM purchases WHERE email = '" + email + "'";
    cout << "SQL: " << query << endl;
    cout << " Запрос сформирован" << endl;
    
}
