// Prints the Fourier series of tabulated data. See docs/harmonic_analysis.md.

#include "numerical/fourier.hpp"

#include "console.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace
{

void harmonic_analysis()
{
    const int harmonic_count = console::ask_count("Enter the number of harmonics");
    const int sample_count = console::ask_count("Enter the number of points");
    std::vector<numerical::Sample> samples;
    for (int i = 1; i <= sample_count; ++i)
    {
        const std::string number = std::to_string(i);
        const auto degrees = console::ask<double>("Enter x" + number + " in degrees");
        const auto value = console::ask<double>("Enter y" + number);
        samples.push_back({degrees, value});
    }

    const numerical::FourierSeries series = numerical::harmonic_analysis(samples, harmonic_count);
    std::cout << "\n\nk\tcosine\tsine\n";
    int k = 0;
    for (const numerical::Harmonic& harmonic : series.harmonics)
    {
        std::cout << ++k << '\t' << harmonic.cosine << '\t' << harmonic.sine << '\n';
    }
    std::cout << "\ny = " << series.mean;
    k = 0;
    for (const numerical::Harmonic& harmonic : series.harmonics)
    {
        ++k;
        std::cout << " + " << harmonic.cosine << " cos(" << k << "x) + " << harmonic.sine << " sin("
                  << k << "x)";
    }
    std::cout << '\n';
}

} // namespace

int main()
{
    return console::run(harmonic_analysis);
}
