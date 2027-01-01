/// @file
/// Binary-coded genetic algorithm for the parameters of the shear-stress model.

#pragma once

#include "numerical/shear_stress_model.hpp"

#include <array>
#include <cstdint>
#include <random>
#include <vector>

namespace numerical
{

/// Source of randomness. Seed it with a fixed value to repeat a run.
using RandomEngine = std::mt19937_64;

/// One candidate: a bit string for each parameter, held in the low bits of an integer.
using Chromosome = std::array<std::uint64_t, parameter_count>;

/// All candidates of one generation.
using Population = std::vector<Chromosome>;

/// Longest supported bit string. Every such integer is exact as a double.
inline constexpr int max_bits = 52;

/// Size of a run of the genetic algorithm.
struct GeneticAlgorithmOptions
{
    int bits;            ///< Length of each parameter's bit string, from 1 to @ref max_bits.
    int population_size; ///< Number of candidates, a positive even number.
    int generations;     ///< Number of generations, which may be 0.
};

/// Maps a bit string linearly onto a range.
/// @param gene Bit string. All zeros gives the lower bound and all ones the upper bound.
/// @param bits Length of the bit string.
/// @param range Range to map onto.
/// @return The parameter value.
double decode(std::uint64_t gene, int bits, const Bounds& range);

/// Pairs the candidates at random and replaces the population by two copies of each winner.
/// @param population Candidates, an even number of them. Changed in place.
/// @param errors Error of each candidate. The lower one of a pair wins.
/// @param random Source of randomness.
void tournament_selection(Population& population, const std::vector<double>& errors,
                          RandomEngine& random);

/// Pairs the candidates at random, separately for each parameter, and swaps the tails of the bit
/// strings of 10 in 11 pairs at a random point.
/// @param population Candidates, an even number of them. Changed in place.
/// @param bits Length of each bit string.
/// @param random Source of randomness.
void single_point_crossover(Population& population, int bits, RandomEngine& random);

/// Flips one random bit in each bit string with probability 2 in 11.
/// @param population Candidates. Changed in place.
/// @param bits Length of each bit string.
/// @param random Source of randomness.
void mutate(Population& population, int bits, RandomEngine& random);

/// Fits the shear-stress model with a genetic algorithm.
///
/// The best candidate is not protected from crossover and mutation, so the error can rise from one
/// generation to the next.
/// @param measurements Data to fit.
/// @param bounds Search range of each parameter.
/// @param options Size of the run.
/// @param random Source of randomness.
/// @return The best candidate of the last generation.
/// @throws std::invalid_argument If there are no measurements, or the bounds or options are
///   invalid.
Fit genetic_algorithm(const std::vector<Measurement>& measurements, const ParameterBounds& bounds,
                      const GeneticAlgorithmOptions& options, RandomEngine& random);

} // namespace numerical
