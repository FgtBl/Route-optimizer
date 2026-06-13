#include <gtest/gtest.h>

#include "ga/genetic_algorithm.hpp"
#include "graph/graph.hpp"

TEST(GATest, SolveFiveCitiesgr)
{
    graph::Graph graph;

    graph.addCity({ 0,10,10 });
    graph.addCity({ 1,20,15 });
    graph.addCity({ 2,30,50 });
    graph.addCity({ 3,60,40 });
    graph.addCity({ 4,80,20 });

    ga::GeneticAlgorithm ga(
        100,
        100,
        0.1
    );

    auto result =
        ga.solve(graph);

    EXPECT_EQ(
        result.route.size(),
        5
    );

    EXPECT_GT(
        result.distance,
        0
    );
}

TEST(GATest, RouteContainsAllCitiesgr)
{
    graph::Graph graph;

    for (int i = 0; i < 10; ++i)
    {
        graph.addCity(
            {
                i,
                double(i),
                double(i)
            }
        );
    }

    ga::GeneticAlgorithm ga(
        100,
        100,
        0.1
    );

    auto result =
        ga.solve(graph);

    std::set<int> cities(
        result.route.begin(),
        result.route.end()
    );

    EXPECT_EQ(
        cities.size(),
        10
    );
}

TEST(GATest, CapacityPenaltygr)
{
    graph::Graph graph;

    graph.addCity(
        {
            0,
            0,
            0,
            700,
            0,
            1000
        }
    );

    graph.addCity(
        {
            1,
            10,
            10,
            700,
            0,
            1000
        }
    );

    ga::GeneticAlgorithm ga(
        100,
        100,
        0.1,
        1000
    );

    auto result =
        ga.solve(graph);

    EXPECT_GT(
        result.distance,
        100000
    );
}

TEST(GATest, TimeWindowPenaltygr)
{
    graph::Graph graph;

    graph.addCity(
        {
            0,
            0,
            0,
            10,
            0,
            1
        }
    );

    graph.addCity(
        {
            1,
            50,
            50,
            10,
            0,
            1
        }
    );

    ga::GeneticAlgorithm ga(
        100,
        100,
        0.1,
        1000
    );

    auto result =
        ga.solve(graph);

    EXPECT_GT(
        result.distance,
        100000
    );
}