#include "ga/population.hpp"

namespace ga
{

Population::Population(size_t size)
{
    population_.resize(size);
}

std::vector<Chromosome>& Population::individuals()
{
    return population_;
}

const std::vector<Chromosome>& Population::individuals() const
{
    return population_;
}

}