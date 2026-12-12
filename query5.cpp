#include "queries.h"

// Миссии с бюджетом выше среднего и сведения об экипаже.
void query5(PGconn* conn)
{
    executeQuery(conn, R"(
        SELECT
            missions.name AS mission,
            missions.budget,
            astronauts.name AS astronaut,
            mission_crew.role
        FROM missions
        LEFT JOIN mission_crew
            ON missions.id = mission_crew.mission_id
        LEFT JOIN astronauts
            ON mission_crew.astronaut_id = astronauts.id
        WHERE missions.budget > (
            SELECT AVG(budget)
            FROM missions
        )
        ORDER BY missions.budget DESC;
    )");
}
