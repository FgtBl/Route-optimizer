#include <gtest/gtest.h>

#include "graph/graph.hpp"
#include "ga/genetic_algorithm.hpp"

TEST(IntegrationTest, FullVRPScenarioint)
{
    graph::Graph graph;

    graph.addCity(
        {
            0,
            10,
            10,
            100,
            0,
            1000
        }
    );

    graph.addCity(
        {
            1,
            20,
            15,
            250,
            0,
            1000
        }
    );

    graph.addCity(
        {
            2,
            30,
            50,
            300,
            500,
            1000
        }
    );

    graph.addCity(
        {
            3,
            60,
            40,
            400,
            0,
            1000
        }
    );

    graph.addCity(
        {
            4,
            80,
            20,
            500,
            0,
            1000
        }
    );

    ga::GeneticAlgorithm ga(
        500,
        500,
        0.15,
        1000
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

TEST(IntegrationTest, HundredCitiesint)
{
    graph::Graph graph;

    for (int i = 0; i < 100; ++i)
    {
        graph.addCity(
            {
                i,
                double(i),
                double(i * 2),
                5,
                0,
                10000
            }
        );
    }

    ga::GeneticAlgorithm ga(
        300,
        300,
        0.1,
        1000
    );

    auto result =
        ga.solve(graph);

    EXPECT_EQ(
        result.route.size(),
        100
    );

    EXPECT_GT(
        result.distance,
        0
    );
}

TEST(IntegrationTest, TenCitiesScenarioint)
{
    graph::Graph graph;

    for (int i = 0; i < 10; ++i)
    {
        graph.addCity(
            {
                i,
                double(i * 10),
                double(i * 5),
                10,
                0,
                1000
            }
        );
    }

    ga::GeneticAlgorithm ga(
        300,
        300,
        0.15,
        1000
    );

    auto result =
        ga.solve(graph);

    EXPECT_EQ(
        result.route.size(),
        10
    );

    EXPECT_GT(
        result.distance,
        0
    );
}

TEST(IntegrationTest, TwoCitiesScenarioint)
{
    graph::Graph graph;

    graph.addCity({
        0,0,0
        });

    graph.addCity({
        1,10,10
        });

    ga::GeneticAlgorithm ga(
        50,
        50,
        0.1
    );

    auto result =
        ga.solve(graph);

    EXPECT_EQ(
        result.route.size(),
        2
    );
}

TEST(IntegrationTest, Stress200Citiesint)
{
    graph::Graph graph;

    for (int i = 0; i < 200; ++i)
    {
        graph.addCity(
            {
                i,
                double(i),
                double(i * 2),
                1,
                0,
                10000
            }
        );
    }

    ga::GeneticAlgorithm ga(
        500,
        500,
        0.15,
        1000
    );

    auto result =
        ga.solve(graph);

    EXPECT_EQ(
        result.route.size(),
        200
    );
}