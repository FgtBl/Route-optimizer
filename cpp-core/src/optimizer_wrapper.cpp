#include "ga/optimizer_wrapper.hpp"

#include "graph/graph.hpp"
#include "ga/genetic_algorithm.hpp"

namespace ga
{

    RouteResult
        OptimizerWrapper::solve(
            const std::vector<Client>& clients,
            double vehicleCapacity
        )
    {
        graph::Graph graph;

        int id = 0;

        for (const auto& client : clients)
        {
            graph.addCity(
                {
                    id++,
                    client.lat,
                    client.lon,
                    client.demand,
                    client.readyTime,
                    client.dueTime
                });
        }

        GeneticAlgorithm ga(
            1000,
            1000,
            0.10,
            vehicleCapacity
        );

        return ga.solve(graph);
    }

}