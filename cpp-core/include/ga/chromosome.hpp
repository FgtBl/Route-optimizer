#pragma once

#include <vector>

namespace ga
{

struct Chromosome
{
    std::vector<int> route;
    double fitness = 0.0;

    bool operator<(const Chromosome& other) const
    {
        return fitness < other.fitness;
    }
};

}