#include <iostream>
#include <string>
#include "queries.h"

using namespace std;

// Общая функция сохранения данных
bool saveInput(PGconn* conn)
{
    string name;

    cout << "Enter mission name: ";
    getline(cin >> ws, name);

    // Создаем временную таблицу
    PGresult* res = PQexec(conn,
        "CREATE TEMP TABLE IF NOT EXISTS saved_input "
        "(id SERIAL PRIMARY KEY, name TEXT);");

    if (PQresultStatus(res) != PGRES_COMMAND_OK)
    {
        cout << PQerrorMessage(conn) << endl;
        PQclear(res);
        return false;
    }
    PQclear(res);
    // Безопасно сохраняем строку
    const char* values[] = {name.c_str()};
    res = PQexecParams(
        conn,
        "INSERT INTO saved_input (name) VALUES ($1);",
        1, nullptr, values,
        nullptr, nullptr, 0
    );
    if (PQresultStatus(res) != PGRES_COMMAND_OK)
    {
        cout << PQerrorMessage(conn) << endl;
        PQclear(res);
        return false;
    }
    PQclear(res);
    cout << "Input saved successfully" << endl;
    return true;
}

// Уязвимая функция
void injection5(PGconn* conn)
{
    if (saveInput(conn) == false)
        return;
    PGresult* res = PQexec(conn,
        "SELECT name FROM saved_input "
        "ORDER BY id DESC LIMIT 1;");
    if (PQresultStatus(res) != PGRES_TUPLES_OK ||
        PQntuples(res) == 0)
    {
        cout << "Error reading data" << endl;
        PQclear(res);
        return;
    }

    string name = PQgetvalue(res, 0, 0);
    PQclear(res);
    string sql = "SELECT * FROM missions WHERE name = '"
                 + name + "';";
    cout << "SQL query: " << sql << endl;
    executeQuery(conn, sql.c_str());
}

// Защищенная функция
void injection5_check(PGconn* conn)
{
    if (saveInput(conn) == false)
        return;
    executeQuery(conn, R"(
        SELECT * FROM missions
        WHERE name = (
            SELECT name FROM saved_input
            ORDER BY id DESC LIMIT 1
        );
    )");
}