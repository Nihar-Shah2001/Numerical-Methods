// Finds a root of f(x) in an interval typed in the terminal. See docs/bisection.md.

#include "numerical/bisection.hpp"

#include "console.hpp"

#include <iostream>

namespace
{

// The function whose root is wanted. Edit it to solve another equation.
double f(double x)
{
    return x * x - 3 * x;
}

void bisection()
{
    const auto tolerance = console::ask<double>("Enter the tolerance");
    auto lower = console::ask<double>("Enter the lower end of the interval");
    auto upper = console::ask<double>("Enter the upper end of the interval");
    while (!numerical::brackets_root(f, lower, upper))
    {
        std::cout << "\nf has the same sign at both ends. Please enter another interval.\n";
        lower = console::ask<double>("Enter the lower end of the interval");
        upper = console::ask<double>("Enter the upper end of the interval");
    }

    const numerical::BisectionResult result = numerical::bisect(f, lower, upper, tolerance);
    std::cout << "\n\ni\ta\tb\tmidpoint\tf(midpoint)\n";
    int iteration = 0;
    for (const numerical::BisectionStep& step : result.steps)
    {
        std::cout << ++iteration << '\t' << step.lower << '\t' << step.upper << '\t'
                  << step.midpoint << '\t' << step.value << '\n';
    }
    std::cout << "\nThe root of the equation is: " << result.root << '\n';
}

} // namespace

int main()
{
    return console::run(bisection);
}
