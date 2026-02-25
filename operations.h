#ifndef OPERATIONS_H
#define OPERATIONS_H

#include <iostream>
#include <string>
#include <pqxx/pqxx>

using namespace std;

void showMenu();

// просмотр
void viewAllGames(pqxx::work& txn);
void viewAllPlatforms(pqxx::work& txn);
void viewAllPublishers(pqxx::work& txn);

// поиск
void searchGamesByCountry(pqxx::work& txn);
void searchPlatformsByPublisher(pqxx::work& txn);

// операции
void registerNewPurchase(pqxx::work& txn);
void updateGameStatus(pqxx::work& txn);
void cancelGame(pqxx::work& txn);

// аналитика
void showPopularPlatforms(pqxx::work& txn);    
void showMostExpensiveGame(pqxx::work& txn);    
void showPublishersCatalog(pqxx::work& txn);     
void showGeneralStats(pqxx::work& txn);          

// демонстрация SQL-инъекций
void demoVulnerableSearch(pqxx::work& txn);
void demoUnionInjection(pqxx::work& txn);
void demoVulnerableDelete(pqxx::work& txn);

#endif  
