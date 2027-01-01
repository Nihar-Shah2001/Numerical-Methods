#include "numerical/genetic_algorithm.hpp"
#include "numerical/shear_stress_model.hpp"

#include "check.hpp"
#include "model_data.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <vector>

using namespace numerical;

namespace
{

constexpr int bits = 8;

// Gives candidate i the value i for every parameter.
Population numbered_population(std::uint64_t size)
{
    Population population(size);
    for (std::uint64_t i = 0; i < size; ++i)
    {
        population[i].fill(i);
    }
    return population;
}

// Counts the candidates that have a given bit set.
int count_bit(const Population& population, std::size_t parameter, unsigned bit)
{
    return static_cast<int>(
        std::count_if(population.begin(), population.end(), [=](const Chromosome& chromosome)
                      { return ((chromosome.at(parameter) >> bit) & 1U) != 0; }));
}

void decodes_onto_the_range()
{
    CHECK(decode(0, bits, {-1, 3}) == -1);
    CHECK(decode(255, bits, {-1, 3}) == 3);
    CHECK(check::close(decode(51, bits, {0, 5}), 1, 1e-15));
    CHECK(decode((std::uint64_t{1} << 52U) - 1, max_bits, {0, 1}) == 1);
}

void selection_keeps_two_copies_of_each_winner()
{
    RandomEngine random(1);
    for (int repeat = 0; repeat < 100; ++repeat)
    {
        Population population = numbered_population(20);
        std::vector<double> errors(20);
        for (std::size_t i = 0; i < errors.size(); ++i)
        {
            errors[i] = static_cast<double>(i);
        }
        tournament_selection(population, errors, random);
        CHECK(population.size() == 20);
        // The best candidate always wins, and the worst one never does.
        for (std::uint64_t i = 0; i < 20; ++i)
        {
            Chromosome expected{};
            expected.fill(i);
            const auto copies = std::count(population.begin(), population.end(), expected);
            CHECK(copies == 0 || copies == 2);
            CHECK(i != 0 || copies == 2);
            CHECK(i != 19 || copies == 0);
        }
    }
}

void crossover_only_exchanges_bits()
{
    RandomEngine random(1);
    const Population before = numbered_population(200);
    for (int repeat = 0; repeat < 20; ++repeat)
    {
        Population after = before;
        single_point_crossover(after, bits, random);
        for (std::size_t parameter = 0; parameter < parameter_count; ++parameter)
        {
            for (unsigned bit = 0; bit < 64; ++bit)
            {
                CHECK(count_bit(after, parameter, bit) == count_bit(before, parameter, bit));
            }
        }
        CHECK(after != before);
    }
}

void mutation_flips_at_most_one_bit_of_some_genes()
{
    RandomEngine random(1);
    Population population(2000);
    mutate(population, bits, random);
    int flipped = 0;
    for (const Chromosome& chromosome : population)
    {
        for (const std::uint64_t gene : chromosome)
        {
            CHECK((gene & (gene - 1)) == 0);
            CHECK(gene < 256);
            flipped += gene != 0 ? 1 : 0;
        }
    }
    CHECK(check::close(flipped / 10000.0, 2 / 11.0, 0.03));
}

void improves_on_a_random_population()
{
    const auto measurements = model_data::measurements();
    double before = 0;
    double after = 0;
    for (std::uint64_t seed = 0; seed < 50; ++seed)
    {
        RandomEngine first(seed);
        RandomEngine second(seed);
        before += genetic_algorithm(measurements, model_data::bounds, {10, 50, 0}, first).error;
        const Fit fit = genetic_algorithm(measurements, model_data::bounds, {10, 50, 100}, second);
        after += fit.error;
        CHECK(check::close(fit.error, total_absolute_error(fit.parameters, measurements), 1e-6));
        for (std::size_t i = 0; i < parameter_count; ++i)
        {
            CHECK(fit.parameters.at(i) >= model_data::bounds.at(i).lower);
            CHECK(fit.parameters.at(i) <= model_data::bounds.at(i).upper);
        }
    }
    CHECK(after < before);
}

void repeats_a_run_with_the_same_seed()
{
    const auto measurements = model_data::measurements();
    RandomEngine first(7);
    RandomEngine second(7);
    const Fit one = genetic_algorithm(measurements, model_data::bounds, {10, 20, 10}, first);
    const Fit two = genetic_algorithm(measurements, model_data::bounds, {10, 20, 10}, second);
    CHECK(one.parameters == two.parameters);
}

void rejects_bad_options()
{
    const auto measurements = model_data::measurements();
    const std::vector<GeneticAlgorithmOptions> invalid{
        {0, 20, 1}, {53, 20, 1}, {8, 0, 1}, {8, 5, 1}, {8, -2, 1}, {8, 20, -1},
    };
    for (const GeneticAlgorithmOptions& options : invalid)
    {
        RandomEngine random(1);
        CHECK(check::throws<std::invalid_argument>(
            [&] { genetic_algorithm(measurements, model_data::bounds, options, random); }));
    }
}

} // namespace

int main()
{
    decodes_onto_the_range();
    selection_keeps_two_copies_of_each_winner();
    crossover_only_exchanges_bits();
    mutation_flips_at_most_one_bit_of_some_genes();
    improves_on_a_random_population();
    repeats_a_run_with_the_same_seed();
    rejects_bad_options();
    return check::failures() == 0 ? 0 : 1;
}
