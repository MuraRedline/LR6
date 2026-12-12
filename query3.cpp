#include "queries.h"

// Количество миссий каждого агентства, включая агентства без миссий.
void query3(PGconn* conn)
{
    executeQuery(conn, R"(
        SELECT
            agencies.name,
            COUNT(missions.id) AS mission_count
        FROM agencies
        LEFT JOIN missions
            ON agencies.id = missions.agency_id
        GROUP BY agencies.id, agencies.name
        ORDER BY mission_count DESC;
    )");
}
