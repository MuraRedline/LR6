#include "queries.h"

// Успешные миссии на Марс за заданный период.
void query2(PGconn* conn)
{
    executeQuery(conn, R"(
        SELECT
            missions.name,
            missions.launch_date,
            missions.status,
            missions.budget
        FROM missions
        JOIN targets
            ON missions.target_id = targets.id
        WHERE targets.name = 'Mars'
            AND missions.status = 'Success'
            AND missions.launch_date BETWEEN
                '2000-01-01' AND '2025-12-31'
        ORDER BY missions.launch_date DESC;
    )");
}
