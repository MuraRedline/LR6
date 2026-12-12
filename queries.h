#ifndef QUERIES_H
#define QUERIES_H

#include <libpq-fe.h>

// Общая функция выполнения SELECT, реализованная в main.cpp.
void executeQuery(PGconn* conn, const char* sql);

// Функции пяти запросов, реализованные в отдельных .cpp.
void query1(PGconn* conn);
void query2(PGconn* conn);
void query3(PGconn* conn);
void query4(PGconn* conn);
void query5(PGconn* conn);
void injection1(PGconn* conn);
void injection1_check(PGconn* conn);
void injection2(PGconn* conn);
void injection2_check(PGconn* conn);
void injection3(PGconn* conn);
void injection3_check(PGconn* conn);
void injection4(PGconn* conn);
void injection4_check(PGconn* conn);
void injection5(PGconn* conn);
void injection5_check(PGconn* conn);
#endif
