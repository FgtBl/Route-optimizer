#pragma once

#include <vector>

#include "chromosome.hpp"

namespace ga
{

class Population
{
public:

    explicit Population(size_t size);

    std::vector<Chromosome>& individuals();

    const std::vector<Chromosome>& individuals() const;

private:

    std::vector<Chromosome> population_;
};

}