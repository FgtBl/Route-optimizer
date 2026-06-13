#include "ga/genetic_algorithm.hpp"

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>

static std::vector<float>
buildCoordinateArray(
    const graph::Graph& graph
)
{
    std::vector<float> result;

    for (const auto& city :
        graph.getCities())
    {
        result.push_back(city.x);
        result.push_back(city.y);
    }

    return result;
}

namespace ga
{
    GeneticAlgorithm::GeneticAlgorithm(
        size_t populationSize,
        size_t generations,
        double mutationRate,
        double vehicleCapacity
    )
        :
        vehicleCapacity_(vehicleCapacity),
        populationSize_(populationSize),
        generations_(generations),
        mutationRate_(mutationRate),
        rng_(std::random_device{}())
    {
    }

    double GeneticAlgorithm::distance(
        const graph::City& a,
        const graph::City& b
    )
    {
        const double dx = a.x - b.x;
        const double dy = a.y - b.y;

        return std::sqrt(
            dx * dx +
            dy * dy
        );
    }

    double GeneticAlgorithm::calculateFitness(
        Chromosome& chromosome,
        const graph::Graph& graph
    )
    {
        const auto& cities =
            graph.getCities();

        double totalDistance = 0.0;

        double currentTime = 0.0;

        double totalLoad = 0.0;

        double penalty = 0.0;

        for (
            size_t i = 0;
            i < chromosome.route.size();
            ++i
            )
        {
            int current =
                chromosome.route[i];

            int next =
                chromosome.route[
                    (i + 1) %
                        chromosome.route.size()
                ];

            const auto& currentCity =
                cities[current];

            const auto& nextCity =
                cities[next];

            double segmentDistance =
                distance(
                    currentCity,
                    nextCity
                );

            totalDistance +=
                segmentDistance;

            currentTime +=
                segmentDistance;

            totalLoad +=
                currentCity.demand;

            if (
                currentTime <
                currentCity.readyTime
                )
            {
                currentTime =
                    currentCity.readyTime;
            }

            if (
                currentTime >
                currentCity.dueTime
                )
            {
                penalty +=
                    (currentTime -
                        currentCity.dueTime)
                    * 1000.0;
            }
        }

        if (
            totalLoad >
            vehicleCapacity_
            )
        {
            penalty +=
                (totalLoad -
                    vehicleCapacity_)
                * 10000.0;
        }

        chromosome.fitness =
            totalDistance + penalty;

        return chromosome.fitness;
    }

    Population GeneticAlgorithm::initializePopulation(
        size_t cityCount
    )
    {
        Population population(populationSize_);

        std::vector<int> base(cityCount);

        for (size_t i = 0; i < cityCount; ++i)
            base[i] = static_cast<int>(i);

        for (auto& chromosome : population.individuals())
        {
            chromosome.route = base;

            std::shuffle(
                chromosome.route.begin(),
                chromosome.route.end(),
                rng_
            );
        }

        return population;
    }

    Chromosome GeneticAlgorithm::tournamentSelection(
        const Population& population
    )
    {
        std::uniform_int_distribution<> dist(
            0,
            static_cast<int>(population.individuals().size() - 1)
        );

        const int tournamentSize = 5;

        Chromosome best;
        best.fitness = std::numeric_limits<double>::max();

        for (int i = 0; i < tournamentSize; ++i)
        {
            const auto& candidate =
                population.individuals()[dist(rng_)];

            if (candidate.fitness < best.fitness)
                best = candidate;
        }

        return best;
    }

    Chromosome GeneticAlgorithm::crossover(
        const Chromosome& parent1,
        const Chromosome& parent2
    )
    {
        size_t n = parent1.route.size();

        Chromosome child;

        child.route.resize(n, -1);

        std::uniform_int_distribution<> dist(
            0,
            static_cast<int>(n - 1)
        );

        size_t start = dist(rng_);
        size_t end = dist(rng_);

        if (start > end)
            std::swap(start, end);

        for (size_t i = start; i <= end; ++i)
        {
            child.route[i] = parent1.route[i];
        }

        size_t current = (end + 1) % n;

        for (size_t i = 0; i < n; ++i)
        {
            int city =
                parent2.route[(end + 1 + i) % n];

            bool exists =
                std::find(
                    child.route.begin(),
                    child.route.end(),
                    city
                ) != child.route.end();

            if (!exists)
            {
                child.route[current] = city;

                current = (current + 1) % n;
            }
        }

        return child;
    }

    void GeneticAlgorithm::mutate(
        Chromosome& chromosome
    )
    {
        std::uniform_real_distribution<> prob(0.0, 1.0);

        if (prob(rng_) > mutationRate_)
            return;

        std::uniform_int_distribution<> dist(
            0,
            static_cast<int>(chromosome.route.size() - 1)
        );

        int a = dist(rng_);
        int b = dist(rng_);

        std::swap(
            chromosome.route[a],
            chromosome.route[b]
        );
    }

    RouteResult GeneticAlgorithm::solve(
        const graph::Graph& graph
    )
    {
        std::cout
            << "OpenCL available: "
            << opencl_.isAvailable()
            << std::endl;
        auto population =
            initializePopulation(
                graph.getCities().size()
            );

        Chromosome globalBest;
        globalBest.fitness =
            std::numeric_limits<double>::max();

        for (size_t generation = 0;
            generation < generations_;
            ++generation)
        {
            if (opencl_.isAvailable())
            {
                std::vector<int> routes;

                routes.reserve(
                    populationSize_ *
                    graph.getCities().size()
                );

                for (auto& chromosome :
                    population.individuals())
                {
                    routes.insert(
                        routes.end(),
                        chromosome.route.begin(),
                        chromosome.route.end()
                    );
                }

                auto coordinates =
                    buildCoordinateArray(graph);

                std::vector<float> demands;

                for (const auto& city : graph.getCities())
                {
                    demands.push_back(
                        static_cast<float>(
                            city.demand
                            )
                    );
                }

                std::vector<float> readyTimes;

                for (const auto& city : graph.getCities())
                {
                    readyTimes.push_back(
                        static_cast<float>(
                            city.readyTime
                            )
                    );
                }

                std::vector<float> dueTimes;

                for (const auto& city : graph.getCities())
                {
                    dueTimes.push_back(
                        static_cast<float>(
                            city.dueTime
                            )
                    );
                }

                auto fitnessValues =
                    opencl_.evaluateFitness(
                        routes,
                        coordinates,
                        demands,
                        readyTimes,
                        dueTimes,
                        static_cast<float>(
                            vehicleCapacity_
                            ),
                        static_cast<int>(
                            populationSize_
                            ),
                        static_cast<int>(
                            graph.getCities().size()
                            )
                    );

                for (size_t i = 0;
                    i < fitnessValues.size();
                    ++i)
                {
                    population
                        .individuals()[i]
                        .fitness =
                        fitnessValues[i];
                }
            }
            else
            {
                for (auto& chromosome :
                    population.individuals())
                {
                    calculateFitness(
                        chromosome,
                        graph
                    );
                }
            }

            for (const auto& chromosome :
                population.individuals())
            {
                if (chromosome.fitness <
                    globalBest.fitness)
                {
                    globalBest = chromosome;
                }
            }

            std::sort(
                population.individuals().begin(),
                population.individuals().end()
            );

            Population next(populationSize_);

            const size_t eliteCount =
                populationSize_ * 0.05;

            for (size_t i = 0;
                i < eliteCount;
                ++i)
            {
                next.individuals()[i] =
                    population.individuals()[i];
            }

            for (size_t i = eliteCount;
                i < populationSize_;
                ++i)
            {
                auto parent1 =
                    tournamentSelection(population);

                auto parent2 =
                    tournamentSelection(population);

                auto child =
                    crossover(parent1, parent2);

                mutate(child);

                next.individuals()[i] =
                    child;
            }

            population = std::move(next);
        }

        RouteResult result;

        result.route =
            globalBest.route;

        result.distance =
            globalBest.fitness;

        return result;
    }

}