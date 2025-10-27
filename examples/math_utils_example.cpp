#include "robot_toolbox/math_utils.h"
#include <iostream>
#include <vector>

int main() {
    using namespace robot_toolbox;

    // 角度弧度转换
    double degrees = 90.0;
    double radians = MathUtils::degToRad(degrees);
    std::cout << degrees << " degrees = " << radians << " radians" << std::endl;
    std::cout << radians << " radians = " << MathUtils::radToDeg(radians) << " degrees" << std::endl;

    // 数值限制
    double value = 15.0;
    double clamped = MathUtils::clamp(value, 0.0, 10.0);
    std::cout << "Clamping " << value << " to [0, 10]: " << clamped << std::endl;

    // 线性插值
    double start = 0.0, end = 100.0, t = 0.5;
    std::cout << "Lerp from " << start << " to " << end << " at t=" << t 
              << ": " << MathUtils::lerp(start, end, t) << std::endl;

    // 向量模
    std::vector<double> vec = {3.0, 4.0};
    std::cout << "Norm of [3, 4]: " << MathUtils::vectorNorm(vec) << std::endl;

    return 0;
}
