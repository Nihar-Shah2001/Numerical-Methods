#include "numerical/shear_stress_model.hpp"

#include "check.hpp"
#include "model_data.hpp"

#include <cmath>
#include <limits>
#include <sstream>
#include <stdexcept>

using namespace numerical;

int main()
{
    // With B = 0 the saturation term is 1 / 2, and with D = E = F = 0 only C mu0 / 2 is left.
    CHECK(check::close(predict_shear_stress({0, 2, 0, 0, 0}, {0.1, 1e5, 0, 4e5}), 1.257e-6, 1e-18));
    // Doubling C doubles the stress, and with B = 0 the stress is proportional to H^F.
    CHECK(check::close(predict_shear_stress({0, 2, 1, 1, 2}, {0.1, 200, 0, 4e5}) /
                           predict_shear_stress({0, 1, 1, 1, 2}, {0.1, 100, 0, 4e5}),
                       8, 1e-12));

    const auto measurements = model_data::measurements();
    // Compilers may round the last digit differently, so do not expect exactly zero.
    CHECK(check::close(total_absolute_error(model_data::truth, measurements), 0, 1e-6));
    CHECK(total_absolute_error({1, 2, 1, 0.5, 1.5}, measurements) > 1);
    CHECK(std::isinf(total_absolute_error(model_data::truth, {{-1, 1, 1, 1}})));

    std::istringstream text("0.1 2 3 4\n0.5 6 7 8\n9");
    const auto rows = read_measurements(text, 2);
    CHECK(rows.size() == 2);
    CHECK(rows[1].volume_fraction == 0.5 && rows[1].field == 6);
    CHECK(rows[1].shear_stress == 7 && rows[1].magnetization == 8);
    CHECK(check::throws<std::runtime_error>([&] { read_measurements(text, 1); }));

    ParameterBounds bounds = model_data::bounds;
    CHECK(!check::throws<std::invalid_argument>(
        [&] { require_valid_fit_input(measurements, bounds); }));
    CHECK(check::throws<std::invalid_argument>([&] { require_valid_fit_input({}, bounds); }));
    bounds[2] = {2, 1};
    CHECK(check::throws<std::invalid_argument>([&]
                                               { require_valid_fit_input(measurements, bounds); }));
    bounds[2] = {0, std::numeric_limits<double>::infinity()};
    CHECK(check::throws<std::invalid_argument>([&]
                                               { require_valid_fit_input(measurements, bounds); }));
    return check::failures() == 0 ? 0 : 1;
}
