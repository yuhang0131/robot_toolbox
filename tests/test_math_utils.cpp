#include "robot_toolbox/math_utils.h"
#include <iostream>
#include <cmath>
#include <cassert>

using namespace robot_toolbox;

void test_deg_to_rad() {
    double deg = 180.0;
    double rad = MathUtils::degToRad(deg);
    assert(std::abs(rad - M_PI) < 1e-6);
    std::cout << "test_deg_to_rad passed" << std::endl;
}

void test_rad_to_deg() {
    double rad = M_PI;
    double deg = MathUtils::radToDeg(rad);
    assert(std::abs(deg - 180.0) < 1e-6);
    std::cout << "test_rad_to_deg passed" << std::endl;
}

void test_clamp() {
    assert(MathUtils::clamp(5.0, 0.0, 10.0) == 5.0);
    assert(MathUtils::clamp(-5.0, 0.0, 10.0) == 0.0);
    assert(MathUtils::clamp(15.0, 0.0, 10.0) == 10.0);
    std::cout << "test_clamp passed" << std::endl;
}

void test_lerp() {
    double result = MathUtils::lerp(0.0, 10.0, 0.5);
    assert(std::abs(result - 5.0) < 1e-6);
    std::cout << "test_lerp passed" << std::endl;
}

void test_vector_norm() {
    std::vector<double> vec = {3.0, 4.0};
    double norm = MathUtils::vectorNorm(vec);
    assert(std::abs(norm - 5.0) < 1e-6);
    std::cout << "test_vector_norm passed" << std::endl;
}

int main() {
    test_deg_to_rad();
    test_rad_to_deg();
    test_clamp();
    test_lerp();
    test_vector_norm();
    
    std::cout << "\nAll tests passed!" << std::endl;
    return 0;
}
