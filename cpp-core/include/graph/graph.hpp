#pragma once

#include <vector>

#include "city.hpp"

namespace graph
{

class Graph
{
public:

    void addCity(const City& city);
    const City& city(size_t index) const;
    const std::vector<City>& getCities() const;

private:

    std::vector<City> cities_;
};

}