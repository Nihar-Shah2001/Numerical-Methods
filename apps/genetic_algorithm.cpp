// Fits the shear-stress model to Data.txt with a genetic algorithm. See docs/genetic_algorithm.md.

#include "numerical/genetic_algorithm.hpp"
#include "numerical/shear_stress_model.hpp"

#include "console.hpp"

#include <cmath>
#include <iostream>
#include <random>

namespace
{

void genetic_algorithm()
{
    const auto measurements = console::ask_measurements();
    numerical::GeneticAlgorithmOptions options{};
    options.bits = console::ask_count("Enter the string length");
    const auto bounds = console::ask_bounds();
    options.population_size = console::ask_count("Enter the population size (even)");
    options.generations = console::ask_count("Enter the number of generations");

    std::random_device seed;
    numerical::RandomEngine random(seed());
    const numerical::Fit fit = numerical::genetic_algorithm(measurements, bounds, options, random);

    console::print_fit(fit);
    std::cout << "\nRelative error at each data point:\n";
    for (const numerical::Measurement& measurement : measurements)
    {
        const double predicted = numerical::predict_shear_stress(fit.parameters, measurement);
        std::cout << std::abs((predicted - measurement.shear_stress) / measurement.shear_stress)
                  << '\n';
    }
}

} // namespace

int main()
{
    return console::run(genetic_algorithm);
}
