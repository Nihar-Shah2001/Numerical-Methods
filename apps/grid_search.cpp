// Fits the shear-stress model to Data.txt by exhaustive search. See docs/grid_search.md.

#include "numerical/grid_search.hpp"
#include "numerical/shear_stress_model.hpp"

#include "console.hpp"

#include <cstddef>
#include <string>

namespace
{

void grid_search()
{
    const auto measurements = console::ask_measurements();
    const auto bounds = console::ask_bounds();
    numerical::GridDivisions divisions{};
    for (std::size_t i = 0; i < numerical::parameter_count; ++i)
    {
        const std::string name(1, numerical::parameter_names.at(i));
        divisions.at(i) = console::ask_count("Enter the number of divisions of " + name);
    }
    console::print_fit(numerical::grid_search(measurements, bounds, divisions));
}

} // namespace

int main()
{
    return console::run(grid_search);
}
