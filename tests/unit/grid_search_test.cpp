#include "numerical/grid_search.hpp"

#include "check.hpp"
#include "model_data.hpp"

#include <stdexcept>

using numerical::grid_search;

int main()
{
    const auto measurements = model_data::measurements();
    const auto fit = grid_search(measurements, model_data::bounds, {2, 2, 2, 2, 2});
    CHECK(fit.parameters == model_data::truth);
    // Compilers may round the last digit differently, so do not expect exactly zero.
    CHECK(check::close(fit.error, 0, 1e-6));

    // Both bounds are on the grid, and a range may be a single value.
    auto bounds = model_data::bounds;
    bounds[0] = {1, 1};
    bounds[1] = {0, 2.5};
    bounds[4] = {1.5, 3};
    CHECK(grid_search(measurements, bounds, {1, 1, 2, 2, 1}).parameters == model_data::truth);

    // Errors above a million are still compared.
    auto large = measurements;
    large[0].shear_stress = 1e9;
    CHECK(grid_search(large, model_data::bounds, {1, 1, 1, 1, 1}).parameters[1] >= 2);

    CHECK(check::throws<std::invalid_argument>(
        [&] { grid_search(measurements, model_data::bounds, {2, 2, 0, 2, 2}); }));
    CHECK(check::throws<std::invalid_argument>(
        [] { grid_search({}, model_data::bounds, {1, 1, 1, 1, 1}); }));
    CHECK(check::throws<std::runtime_error>(
        [] { grid_search({{-1, 1, 1, 1}}, model_data::bounds, {1, 1, 1, 1, 1}); }));
    return check::failures() == 0 ? 0 : 1;
}
