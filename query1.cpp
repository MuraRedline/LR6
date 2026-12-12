#include "queries.h"

//Полная информация о миссиях.
void query1(PGconn* conn)
{
    executeQuery(conn, R"(
        SELECT
            missions.name AS mission,
            agencies.name AS agency,
            spacecraft.name AS spacecraft,
            targets.name AS target
        FROM missions
        INNER JOIN agencies
            ON missions.agency_id = agencies.id
        INNER JOIN spacecraft
            ON missions.spacecraft_id = spacecraft.id
        INNER JOIN targets
            ON missions.target_id = targets.id;
    )");
}
