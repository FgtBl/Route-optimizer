#pragma once

namespace graph
{

    struct City
    {
        int id;

        double x;
        double y;

        double demand = 0.0;

        double readyTime = 0.0;

        double dueTime = 999999.0;
    };

}