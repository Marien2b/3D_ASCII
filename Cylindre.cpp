#include <cmath>
#include <functional>
#include <iostream>
#include <vector>
#include <array>
#include <algorithm>
#include <limits>
#include <thread>
#include <chrono>
#include <numbers>
#include "matrix.hpp"



struct Cam{
    double K1;
    double K2;
    Vec3 LIGHT{1, -1, 1};

};

struct Param_projec {
    double R;
    double h;

    Vec3 cylindre(double z, double theta) {
        return { 
        R *  std::cos(theta),
        R * std::sin(theta),
        z
        };
    }

};

Mat3 rotX(double angle) {

    Mat3 rotX;
    rotX.data[0] = {1, 0, 0};
    rotX.data[1] = {0, std::cos(angle), -std::sin(angle)};
    rotX.data[2] = {0, std::sin(angle),  std::cos(angle)};
    return rotX;
}

Mat3 rotY(double angle) {
    Mat3 rotY;
    rotY.data[0] = { std::cos(angle), 0, std::sin(angle)};
    rotY.data[1] = {0, 1, 0};
    rotY.data[2] = {-std::sin(angle), 0, std::cos(angle)};
    return rotY;
}

constexpr int Ntheta = 100;
constexpr int Nz = 50;
constexpr int H = 40;
constexpr int W = 80;


void afficher(const char (&screen)[H][W]){
    std::string frame;
    frame.reserve(H * W + H);
    for (int i = 0; i < H; ++i) {
        for (int j = 0; j < W; ++j) {
            frame += screen[i][j];
        }
        frame += '\n';
    }
    std::cout << "\x1b[H" << frame << std::flush;

}

int main() {
    std::cout << "\x1b[2J\x1b[?25l";
    Param_projec param;
    param.R = 2;
    param.h = 3;

    Vec3 points[Ntheta][Nz];

    for (int i = 0; i < Ntheta; i++) {
        double theta = 2 * std::numbers::pi * i / Ntheta;
        for (int j = 0; j < Nz; j++) {
            double z = -param.h / 2 + param.h * j / Nz;
            points[i][j] = param.cylindre(z, theta);
        }
    }

    double zbuffer[H][W];
    char framebuffer[H][W];

    Cam cam;
    Vec3 position = {10, 0, 0}; //Caméra positionnée sur l'axe x à 5 unités de l'origine
    cam.K1 = 30;
    cam.K2 = 1; // Distance focale de la caméra

    double angleX = 0.01;
    double angleY = 0.25;

    bool running = true;

    while (running) {
        
    }







    
}