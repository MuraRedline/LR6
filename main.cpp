#include <iostream>
#include "queries.h"

using namespace std;

// Выполнение запроса и вывод таблицы.
void executeQuery(PGconn* conn, const char* sql)
{
    PGresult* res = PQexec(conn, sql);
    if (res == nullptr)
    {
        cout << PQerrorMessage(conn) << endl;
        return;
    }
    if (PQresultStatus(res) != PGRES_TUPLES_OK)
    {
        cout << PQresultErrorMessage(res) << endl;
        PQclear(res);
        return;
    }
    int rows = PQntuples(res);
    int cols = PQnfields(res);
    // Названия столбцов.
    for (int j = 0; j < cols; j++)
    {
        cout << PQfname(res, j) << "\t";
    }
    cout << endl;
    // Значения всех строк и столбцов.
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (PQgetisnull(res, i, j))
                cout << "NULL\t";
            else
                cout << PQgetvalue(res, i, j) << "\t";
        }
        cout << endl;
    }
    cout << "Rows: " << rows << endl;
    PQclear(res);
}

int main()
{
    // Одно соединение используется всеми запросами.
    PGconn* conn = PQconnectdb(
        "host=localhost port=5432 dbname=space_missions user=murai"
    );

    if (conn == nullptr)
    {
        cout << "Cannot allocate connection" << endl;
        return 1;
    }

    if (PQstatus(conn) != CONNECTION_OK)
    {
        cout << PQerrorMessage(conn) << endl;
        PQfinish(conn);
        return 1;
    }

    cout << "Connection successful" << endl;

    int choice;

    while (true)
    {
        cout << "\n1. Mission information\n";
        cout << "2. Successful Mars missions\n";
        cout << "3. Mission count by agency\n";
        cout << "4. Agencies with more than two missions\n";
        cout << "5. Missions with above-average budgets\n";
        cout << "6. Boolean injection\n";
        cout << "7. Boolean protection\n";
        cout << "8. Numeric injection\n";
        cout << "9. Numeric protection\n";
        cout << "10. ORDER BY injection\n";
        cout << "11. ORDER BY protection\n";
        cout << "12. Table name injection\n";
        cout << "13. Table name protection\n";
        cout << "14. Second-order injection\n";
        cout << "15. Second-order protection\n";
        cout << "0. Exit\n";
        cout << "Choose query: ";

        if (!(cin >> choice))
        {
            cout << "Input ended or invalid input" << endl;
            break;
        }

        if (choice == 0)
            break;

        switch (choice)
        {
            case 1: query1(conn); break;
            case 2: query2(conn); break;
            case 3: query3(conn); break;
            case 4: query4(conn); break;
            case 5: query5(conn); break;

            case 6: injection1(conn); break;
            case 7: injection1_check(conn); break;
            case 8: injection2(conn); break;
            case 9: injection2_check(conn); break;
            case 10: injection3(conn); break;
            case 11: injection3_check(conn); break;
            case 12: injection4(conn); break;
            case 13: injection4_check(conn); break;
            case 14: injection5(conn); break;
            case 15: injection5_check(conn); break;

            default: cout << "Unknown query" << endl;
        }
    }

    PQfinish(conn);
    return 0;
}
