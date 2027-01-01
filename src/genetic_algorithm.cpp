#include "numerical/genetic_algorithm.hpp"
#include "numerical/shear_stress_model.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace numerical
{
namespace
{

// Crossover and mutation happen with these chances, out of `chances`.
constexpr int chances = 11;
constexpr int crossover_chances = 10;
constexpr int mutation_chances = 2;

// A random whole number from 0 to count - 1.
int random_below(int count, RandomEngine& random)
{
    return std::uniform_int_distribution<int>(0, count - 1)(random);
}

std::uint64_t low_bits(int count)
{
    return (std::uint64_t{1} << static_cast<unsigned>(count)) - 1;
}

// A random order of 0 to count - 1. Reading it two at a time gives random pairs.
std::vector<std::size_t> shuffled_indices(std::size_t count, RandomEngine& random)
{
    std::vector<std::size_t> indices(count);
    std::iota(indices.begin(), indices.end(), std::size_t{0});
    std::shuffle(indices.begin(), indices.end(), random);
    return indices;
}

Parameters decode_all(const Chromosome& chromosome, int bits, const ParameterBounds& bounds)
{
    Parameters parameters{};
    for (std::size_t i = 0; i < parameter_count; ++i)
    {
        parameters.at(i) = decode(chromosome.at(i), bits, bounds.at(i));
    }
    return parameters;
}

Population random_population(const GeneticAlgorithmOptions& options, RandomEngine& random)
{
    std::uniform_int_distribution<std::uint64_t> any_gene(0, low_bits(options.bits));
    Population population(static_cast<std::size_t>(options.population_size));
    for (Chromosome& chromosome : population)
    {
        std::generate(chromosome.begin(), chromosome.end(), [&] { return any_gene(random); });
    }
    return population;
}

void require_valid(const GeneticAlgorithmOptions& options)
{
    if (options.bits < 1 || options.bits > max_bits)
    {
        throw std::invalid_argument("the string length must be from 1 to " +
                                    std::to_string(max_bits));
    }
    if (options.population_size <= 0 || options.population_size % 2 != 0)
    {
        throw std::invalid_argument("the population size must be a positive even number");
    }
    if (options.generations < 0)
    {
        throw std::invalid_argument("the number of generations must not be negative");
    }
}

} // namespace

double decode(std::uint64_t gene, int bits, const Bounds& range)
{
    return range.lower + (range.upper - range.lower) * static_cast<double>(gene) /
                             static_cast<double>(low_bits(bits));
}

void tournament_selection(Population& population, const std::vector<double>& errors,
                          RandomEngine& random)
{
    const std::vector<std::size_t> order = shuffled_indices(population.size(), random);
    Population selected;
    selected.reserve(population.size());
    for (std::size_t i = 0; i + 1 < order.size(); i += 2)
    {
        const std::size_t first = order[i];
        const std::size_t second = order[i + 1];
        const Chromosome& winner = population[errors[second] < errors[first] ? second : first];
        selected.insert(selected.end(), 2, winner);
    }
    population = std::move(selected);
}

void single_point_crossover(Population& population, int bits, RandomEngine& random)
{
    for (std::size_t parameter = 0; parameter < parameter_count; ++parameter)
    {
        const std::vector<std::size_t> order = shuffled_indices(population.size(), random);
        for (std::size_t i = 0; i + 1 < order.size(); i += 2)
        {
            if (random_below(chances, random) >= crossover_chances)
            {
                continue;
            }
            std::uint64_t& first = population[order[i]].at(parameter);
            std::uint64_t& second = population[order[i + 1]].at(parameter);
            const std::uint64_t tail = low_bits(1 + random_below(bits, random));
            const std::uint64_t difference = (first ^ second) & tail;
            first ^= difference;
            second ^= difference;
        }
    }
}

void mutate(Population& population, int bits, RandomEngine& random)
{
    for (Chromosome& chromosome : population)
    {
        for (std::uint64_t& gene : chromosome)
        {
            if (random_below(chances, random) < mutation_chances)
            {
                gene ^= std::uint64_t{1} << static_cast<unsigned>(random_below(bits, random));
            }
        }
    }
}

Fit genetic_algorithm(const std::vector<Measurement>& measurements, const ParameterBounds& bounds,
                      const GeneticAlgorithmOptions& options, RandomEngine& random)
{
    require_valid_fit_input(measurements, bounds);
    require_valid(options);

    Population population = random_population(options, random);
    std::vector<double> errors(population.size());
    const auto evaluate = [&]
    {
        std::transform(population.begin(), population.end(), errors.begin(),
                       [&](const Chromosome& chromosome)
                       {
                           return total_absolute_error(decode_all(chromosome, options.bits, bounds),
                                                       measurements);
                       });
    };

    evaluate();
    for (int generation = 0; generation < options.generations; ++generation)
    {
        tournament_selection(population, errors, random);
        single_point_crossover(population, options.bits, random);
        mutate(population, options.bits, random);
        evaluate();
    }

    const auto best = std::min_element(errors.begin(), errors.end());
    const auto index = static_cast<std::size_t>(best - errors.begin());
    return {decode_all(population[index], options.bits, bounds), *best};
}

} // namespace numerical
