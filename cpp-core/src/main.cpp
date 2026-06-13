#include <iostream>

#include "graph/graph.hpp"
#include "ga/genetic_algorithm.hpp"

int main()
{
    graph::Graph graph;

    graph.addCity({
        0,
        10,
        10,
        100,      // demand
        0,        // readyTime
        1000      // dueTime
        });

    graph.addCity({
        1,
        20,
        15,
        250,
        0,
        1000
        });

    graph.addCity({
        2,
        30,
        50,
        300,
        500,
        1000
        });

    graph.addCity({
        3,
        60,
        40,
        400,
        0,
        1
        });

    graph.addCity({
        4,
        80,
        20,
        500,
        0,
        1000
        });

    ga::GeneticAlgorithm ga(
        500,
        1000,
        0.15,
        1000.0      // грузоподъёмность
    );

    auto best = ga.solve(graph);

    std::cout << "\n===== RESULT =====\n";

    std::cout
        << "Fitness: "
        << best.distance
        << "\n";

    std::cout
        << "Route: ";

    for (auto city : best.route)
    {
        std::cout
            << city
            << " ";
    }

    std::cout << "\n";

    std::cout
        << "\nExpected total demand = "
        << (100 + 250 + 300 + 400 + 500)
        << "\n";

    std::cout
        << "Vehicle capacity = 1000\n";

    return 0;
}