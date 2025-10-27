#include "robot_toolbox/math_utils.h"
#include <cmath>
#include <algorithm>

namespace robot_toolbox {

double MathUtils::degToRad(double degrees) {
    return degrees * M_PI / 180.0;
}

double MathUtils::radToDeg(double radians) {
    return radians * 180.0 / M_PI;
}

double MathUtils::clamp(double value, double min, double max) {
    return std::max(min, std::min(value, max));
}

double MathUtils::lerp(double start, double end, double t) {
    t = clamp(t, 0.0, 1.0);
    return start + (end - start) * t;
}

double MathUtils::vectorNorm(const std::vector<double>& vec) {
    double sum = 0.0;
    for (const auto& val : vec) {
        sum += val * val;
    }
    return std::sqrt(sum);
}

} // namespace robot_toolbox
