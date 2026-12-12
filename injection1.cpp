#include <iostream>
#include <string>
#include "queries.h"

using namespace std;

void injection1(PGconn* conn)
{
    string name;
    cout << "Enter mission name: ";
    getline(cin >> ws, name);
    string sql = "SELECT * FROM missions WHERE name = '"
                 + name + "';";
    cout << "SQL query: " << sql << endl;
    executeQuery(conn, sql.c_str());
}

void injection1_check(PGconn* conn)
{
    string name;
    cout << "Enter mission name: ";
    getline(cin >> ws, name);
    for (int i = 0; i < name.size(); i++)
    {
        if (name[i] == '\'')
        {
            cout << "Invalid input" << endl;
            return;
        }
    }
    string sql = "SELECT * FROM missions WHERE name = '"
                 + name + "';";
    executeQuery(conn, sql.c_str());
}