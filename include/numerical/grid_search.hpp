/// @file
/// Exhaustive search for the parameters of the shear-stress model.

#pragma once

#include "numerical/shear_stress_model.hpp"

#include <array>
#include <vector>

namespace numerical
{

/// Number of equal divisions of each parameter's range, in the order B, C, D, E and F.
using GridDivisions = std::array<int, parameter_count>;

/// Fits the shear-stress model by trying every point of a grid.
///
/// A range with n divisions has n + 1 grid points, including both bounds. If several points have
/// the same error, the first one wins, with F varying fastest.
/// @param measurements Data to fit.
/// @param bounds Search range of each parameter.
/// @param divisions Number of divisions of each range.
/// @return The grid point with the lowest total absolute error.
/// @throws std::invalid_argument If there are no measurements, the bounds are invalid, or a number
///   of divisions is not positive.
/// @throws std::runtime_error If the model is undefined at every grid point.
Fit grid_search(const std::vector<Measurement>& measurements, const ParameterBounds& bounds,
                const GridDivisions& divisions);

} // namespace numerical
