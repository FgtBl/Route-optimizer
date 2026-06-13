#pragma once

#include <random>
#include "opencl/opencl_manager.hpp"
#include "graph/graph.hpp"
#include "population.hpp"
#include "route_result.hpp"

namespace ga
{

class GeneticAlgorithm
{
public:

    GeneticAlgorithm(
        size_t populationSize,
        size_t generations,
        double mutationRate,
        double vehicleCapacity = 1000.0
    );

    RouteResult solve(
    const graph::Graph& graph
);

private:

    double vehicleCapacity_;
    size_t populationSize_;
    size_t generations_;
    double mutationRate_;
    opencl::OpenCLManager opencl_;
    std::mt19937 rng_;

    Population initializePopulation(
        size_t cityCount
    );

    double calculateFitness(
        Chromosome& chromosome,
        const graph::Graph& graph
    );

    Chromosome tournamentSelection(
        const Population& population
    );

    Chromosome crossover(
        const Chromosome& parent1,
        const Chromosome& parent2
    );

    void mutate(
        Chromosome& chromosome
    );

    double distance(
        const graph::City& a,
        const graph::City& b
    );

    
};

}