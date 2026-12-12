#include <iostream>
#include <string>
#include "queries.h"

using namespace std;

// Уязвимая функция
void injection2(PGconn* conn)
{
    string id;
    cout << "Enter mission ID: ";
    getline(cin >> ws, id);
    string sql = "SELECT * FROM missions WHERE id = " + id;
    cout << "SQL query: " << sql << endl;
    executeQuery(conn, sql.c_str());
}

// Защищенная функция
void injection2_check(PGconn* conn)
{
    string id;
    cout << "Enter mission ID: ";
    getline(cin >> ws, id);
    if (id.empty())
    {
        cout << "Invalid input" << endl;
        return;
    }
    for (int i = 0; i < id.size(); i++)
    {
        if (id[i] < '0' || id[i] > '9')
        {
            cout << "Invalid input" << endl;
            return;
        }
    }
    string sql = "SELECT * FROM missions WHERE id = " + id;
    executeQuery(conn, sql.c_str());
}