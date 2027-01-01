/// @file
/// Synthetic measurements for the fitting tests.

#pragma once

#include "numerical/shear_stress_model.hpp"

#include <vector>

namespace model_data
{

/// Parameters behind the synthetic measurements.
inline constexpr numerical::Parameters truth{1, 2.5, 1, 0.5, 1.5};

/// Bounds centred on @ref truth.
inline constexpr numerical::ParameterBounds bounds{
    {{0.5, 1.5}, {2, 3}, {0.5, 1.5}, {0, 1}, {1, 2}},
};

/// Makes measurements that the model fits exactly.
/// @return Nine measurements.
inline std::vector<numerical::Measurement> measurements()
{
    std::vector<numerical::Measurement> result;
    for (const double fraction : {0.1, 0.2, 0.3})
    {
        for (const double field : {5e4, 1.5e5, 2.5e5})
        {
            numerical::Measurement row{fraction, field, 0, 4e5};
            row.shear_stress = numerical::predict_shear_stress(truth, row);
            result.push_back(row);
        }
    }
    return result;
}

} // namespace model_data
