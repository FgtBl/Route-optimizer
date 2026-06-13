#include <gtest/gtest.h>

#include "opencl/opencl_manager.hpp"

TEST(OpenCLTest, Initializationop)
{
    opencl::OpenCLManager manager;

    EXPECT_TRUE(
        manager.isAvailable()
    );
}

TEST(OpenCLTest, MultipleInitializationop)
{
    opencl::OpenCLManager m1;
    opencl::OpenCLManager m2;

    EXPECT_TRUE(
        m1.isAvailable()
    );

    EXPECT_TRUE(
        m2.isAvailable()
    );
}

TEST(OpenCLTest, EvaluateFitnessReturnsResultop)
{
    opencl::OpenCLManager manager;

    if (!manager.isAvailable())
    {
        GTEST_SKIP();
    }

    std::vector<int> routes =
    {
        0,1,2,3
    };

    std::vector<float> coords =
    {
        0,0,
        10,0,
        20,0,
        30,0
    };

    std::vector<float> demands =
    {
        0,0,0,0
    };

    std::vector<float> ready =
    {
        0,0,0,0
    };

    std::vector<float> due =
    {
        1000,1000,1000,1000
    };

    auto result =
        manager.evaluateFitness(
            routes,
            coords,
            demands,
            ready,
            due,
            1000,
            1,
            4
        );

    EXPECT_EQ(
        result.size(),
        1
    );
}

TEST(OpenCLTest, MultipleRoutesop)
{
    opencl::OpenCLManager manager;

    if (!manager.isAvailable())
    {
        GTEST_SKIP();
    }

    std::vector<int> routes =
    {
        0,1,2,3,
        3,2,1,0
    };

    std::vector<float> coords =
    {
        0,0,
        10,0,
        20,0,
        30,0
    };

    std::vector<float> demands =
    {
        0,0,0,0
    };

    std::vector<float> ready =
    {
        0,0,0,0
    };

    std::vector<float> due =
    {
        1000,1000,1000,1000
    };

    auto result =
        manager.evaluateFitness(
            routes,
            coords,
            demands,
            ready,
            due,
            1000,
            2,
            4
        );

    EXPECT_EQ(
        result.size(),
        2
    );
}