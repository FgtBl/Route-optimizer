#include <gtest/gtest.h>

#include "ga/genetic_algorithm.hpp"
#include "graph/graph.hpp"

TEST(GATest, SolveFiveCitiesga)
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

TEST(GATest, RouteContainsAllCitiesga)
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

TEST(GATest, CapacityPenaltyga)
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

TEST(GATest, TimeWindowPenaltyga)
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

TEST(GATest, RouteHasNoDuplicatesga)
{
    graph::Graph graph;

    for (int i = 0; i < 20; ++i)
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
        200,
        200,
        0.1
    );

    auto result =
        ga.solve(graph);

    std::set<int> unique(
        result.route.begin(),
        result.route.end()
    );

    EXPECT_EQ(
        unique.size(),
        result.route.size()
    );
}

TEST(GATest, LargeGraph50Citiesga)
{
    graph::Graph graph;

    for (int i = 0; i < 50; ++i)
    {
        graph.addCity(
            {
                i,
                double(i * 3),
                double(i * 2)
            }
        );
    }

    ga::GeneticAlgorithm ga(
        300,
        300,
        0.15
    );

    auto result =
        ga.solve(graph);

    EXPECT_EQ(
        result.route.size(),
        50
    );
}

TEST(GATest, LargeGraph100Citiesga)
{
    graph::Graph graph;

    for (int i = 0; i < 100; ++i)
    {
        graph.addCity(
            {
                i,
                double(i),
                double(i * 5)
            }
        );
    }

    ga::GeneticAlgorithm ga(
        500,
        300,
        0.15
    );

    auto result =
        ga.solve(graph);

    EXPECT_EQ(
        result.route.size(),
        100
    );
}

TEST(GATest, SmallCapacityProducesPenaltyga)
{
    graph::Graph graph;

    graph.addCity({
        0,0,0,
        500,0,1000
        });

    graph.addCity({
        1,10,10,
        500,0,1000
        });

    graph.addCity({
        2,20,20,
        500,0,1000
        });

    ga::GeneticAlgorithm ga(
        100,
        100,
        0.1,
        100
    );

    auto result =
        ga.solve(graph);

    EXPECT_GT(
        result.distance,
        100000
    );
}

TEST(GATest, LargeCapacityAvoidsPenaltyga)
{
    graph::Graph graph;

    graph.addCity({
        0,0,0,
        100,0,1000
        });

    graph.addCity({
        1,10,10,
        100,0,1000
        });

    graph.addCity({
        2,20,20,
        100,0,1000
        });

    ga::GeneticAlgorithm ga(
        100,
        100,
        0.1,
        1000
    );

    auto result =
        ga.solve(graph);

    EXPECT_LT(
        result.distance,
        100000
    );
}

