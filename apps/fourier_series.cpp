// Prints the Fourier series of f(x) on an interval. See docs/fourier_series.md.

#include "numerical/fourier.hpp"

#include "console.hpp"

#include <cmath>
#include <iostream>

namespace
{

// The function to expand. Edit it to use another one.
double f(double x)
{
    return std::abs(std::sin(x));
}

void fourier_series()
{
    const int count = console::ask_count("Enter the number of harmonics");
    const auto lower = console::ask<double>("Enter the start of the interval");
    const auto upper = console::ask<double>("Enter the end of the interval");

    const numerical::FourierSeries series = numerical::fourier_series(f, lower, upper, count);
    std::cout << "\n\nf(x) = " << series.mean;
    int k = 0;
    for (const numerical::Harmonic& harmonic : series.harmonics)
    {
        const double frequency = ++k * series.frequency;
        std::cout << " + " << harmonic.cosine << " cos(" << frequency << "x) + " << harmonic.sine
                  << " sin(" << frequency << "x)";
    }
    std::cout << '\n';
}

} // namespace

int main()
{
    return console::run(fourier_series);
}
