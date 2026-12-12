#include "queries.h"

// Агентства, у которых более двух миссий, и статистика бюджетов.
void query4(PGconn* conn)
{
    executeQuery(conn, R"(
        SELECT
            agencies.name,
            COUNT(missions.id) AS mission_count,
            AVG(missions.budget) AS average_budget,
            SUM(missions.budget) AS total_budget
        FROM agencies
        JOIN missions
            ON agencies.id = missions.agency_id
        GROUP BY agencies.id, agencies.name
        HAVING COUNT(missions.id) > 2;
    )");
}
