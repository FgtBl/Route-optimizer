#include "graph/graph.hpp"

namespace graph
{

void Graph::addCity(const City& city)
{
    cities_.push_back(city);
}

const std::vector<City>& Graph::getCities() const
{
    return cities_;
}

const City&
Graph::city(size_t index) const
{
    return cities_.at(index);
}
}