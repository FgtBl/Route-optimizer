#pragma once

#include <vector>
#include <utility>
#include "route_result.hpp"
#include "client.hpp"

namespace ga
{

    class OptimizerWrapper
    {
    public:

        RouteResult solve(
            const std::vector<Client>& clients,
            double vehicleCapacity
        );
    };

}