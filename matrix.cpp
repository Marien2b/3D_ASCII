#include <array>
#include <assert.h>

//On est dans R^3 donc on implémente le minimum

using Vec3 = std::array<double, 3>;

struct Mat3 {
    std::array<std::array<double, 3>, 3> data;
    int size = 3;
    
};

Vec3 operator*(const Mat3& A, const Vec3& v) {
    std::array<double, 3> res{};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++){
            res[i] += A.data[i][j] * v[j];
        }
        
    }
    return res;
}

Mat3 operator*(const Mat3& A, const Mat3& B) {
    Mat3 res{};

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++){
            for (int k = 0; k < 3; k++){
                res.data[i][j] += A.data[i][k] * B.data[k][j];
            }
        }
    }
    return res;
}



