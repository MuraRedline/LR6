#include <iostream>
#include <string>
#include "queries.h"

using namespace std;

// Уязвимая функция
void injection3(PGconn* conn)
{
    string column;
    cout << "Enter column for sorting: ";
    getline(cin >> ws, column);
    string sql = "SELECT * FROM missions ORDER BY " + column;
    cout << "SQL query: " << sql << endl;
    executeQuery(conn, sql.c_str());
}

// Защищенная функция
void injection3_check(PGconn* conn)
{
    string column;
    cout << "Enter column for sorting: ";
    getline(cin >> ws, column);
    if (column != "id" &&
        column != "name" &&
        column != "budget" &&
        column != "launch_date" &&
        column != "status")
    {
        cout << "Invalid input" << endl;
        return;
    }
    string sql = "SELECT * FROM missions ORDER BY " + column;
    executeQuery(conn, sql.c_str());
}