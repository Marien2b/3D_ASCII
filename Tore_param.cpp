#include <cmath>
#include <functional>
#include <iostream>
#include <vector>
#include <array>
#include "matrix.hpp"

using namespace std;

struct Camera {
    Vec3 position;// Position de la caméra
    Vec3 target{0, 0, 0}; // La caméra regarde vers l'origine
    Vec3 light{0, -1, 1};
    double K1; // Paramètre de zoom
    double K2; // Distance caméra-tore

};

struct Param_projec {
    double R;
    double r;
    std::vector<double> Z_buffer;

    Vec3 Tore(double theta, double phi) {
        return { 
        (r + R * std::cos(phi)) * std::cos(theta),
        (r + R * std::cos(phi)) * std::sin(theta),
        R * std::sin(phi)
    };
}
};

struct Rotation {
    double Angle1; //Angle selon l'axe x
    double Angle2; //Angle selon l'axe y
    Mat3 rotX;
    Mat3 rotY;
    Rotation(double a1, double a2) : Angle1(a1), Angle2(a2) {
        rotX.data[0] = {1, 0, 0};
        rotX.data[1] = {0, std::cos(Angle1), -std::sin(Angle1)};
        rotX.data[2] = {0, std::sin(Angle1),  std::cos(Angle1)};
        rotY.data[0] = { std::cos(Angle2), 0, std::sin(Angle2)};
        rotY.data[1] = {0, 1, 0};
        rotY.data[2] = {-std::sin(Angle2), 0, std::cos(Angle2)};
    }
};

constexpr int Ntheta = 100;
constexpr int Nphi = 50;

void Ecran()
    
int main() {

    Param_projec param;
    param.R = 3;
    param.r = 2;

    Vec3 points[Ntheta][Nphi];

    for (int i; i < Ntheta; i++) {
        double thetai = 2*(std::numbers::pi)*i / Ntheta;

        for (int j; j < Nphi; j++) {
            double phij = 2*(std::numbers::pi)*j / Nphi;

            points[i][j] = param.Tore(thetai, phij);
        }
    }

    int H = 100;
    int W = 100;
    double zbuffer[100][100];
    char framebuffer[100][100];

    Camera cam;
    cam.position = {5, 0, 0}; //Caméra positionnée sur l'axe x à 5 unités de l'origine
    cam.K1 = 20;
    cam.K2 = 1.0; // Distance focale de la caméra

    //parcourir les points
    //Pour chaque point faire une rotation
    // Calculer luminosité
    //z buffer
    return 0;
}


