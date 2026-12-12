#include <iostream>
#include <string>
#include "queries.h"

using namespace std;

// Уязвимая функция
void injection4(PGconn* conn)
{
    string table;
    cout << "Enter table name: ";
    getline(cin >> ws, table);
    string sql = "SELECT * FROM " + table;
    cout << "SQL query: " << sql << endl;
    executeQuery(conn, sql.c_str());
}

// Защищенная функция
void injection4_check(PGconn* conn)
{
    string table;
    cout << "Enter table name: ";
    getline(cin >> ws, table);
    if (table != "missions" &&
        table != "agencies" &&
        table != "spacecraft" &&
        table != "targets" &&
        table != "astronauts" &&
        table != "mission_crew")
    {
        cout << "Invalid input" << endl;
        return;
    }
    string sql = "SELECT * FROM " + table;
    executeQuery(conn, sql.c_str());
}