#pragma once

#include <array>

using Vec3 = std::array<double, 3>;

struct Mat3 {
    std::array<std::array<double, 3>, 3> data{};
};

Vec3 operator*(const Mat3& A, const Vec3& v);
Mat3 operator*(const Mat3& A, const Mat3& B);