#include "operations.h"

int main() {
    try {
       
       string connStr = "host=localhost port=5432 dbname=gamed user=postgres password=vlad_0409";
        pqxx::connection conn(connStr);

        if (!conn.is_open()) {
            cout << "Критическая ошибка: Нет подключения к БД!" << endl;
            return 1;
        }
        cout << "Подключение к базе данных успешно!" << endl;

        int choice = -1;
        while (choice != 0) {
            showMenu();
            cout << "Ваш выбор: ";
            
            if (!(cin >> choice)) {
                cout << "Ошибка ввода! Введите число." << endl;
                cin.clear();
                cin.ignore(10000, '\n');
                continue;
            }
            cin.ignore(); // очистка буфера

            pqxx::work txn(conn);

            try {
                switch (choice) {
                    case 1: viewAllGames(txn); break;
                    case 2: viewAllPlatforms(txn); break;
                    case 3: viewAllPublishers(txn); break;
                    case 4: searchGamesByCountry(txn); break;
                    case 5: searchPlatformsByPublisher(txn); break;
                    case 6: registerNewPurchase(txn); break;
                    case 7: updateGameStatus(txn); break;
                    case 8: cancelGame(txn); break;
                    case 9: showPopularPlatforms(txn); break;
                    case 10: showMostExpensiveGame(txn); break;
                    case 11: showPublishersCatalog(txn); break;
                    case 12: showGeneralStats(txn); break;
                    case 13: demoVulnerableSearch(txn); break;
                    case 14: demoUnionInjection(txn); break;
                    case 15: demoVulnerableDelete(txn); break;
                    case 0: cout << "Завершение работы..." << endl; break;
                    default: cout << "Неверный пункт меню." << endl;
                }
                
                if (choice != 0) {
                    txn.commit();
                }
            } catch (const exception &e) {
                cout << "Ошибка выполнения операции: " << e.what() << endl;
            }
        }

    } catch (const exception &e) {
        cerr << "Глобальная ошибка: " << e.what() << endl;
        return 1;
    }

    return 0;
}
