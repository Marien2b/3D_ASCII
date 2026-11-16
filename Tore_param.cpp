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

//pour compiler: g++ -std=c++17 Tore_param.cpp matrix.cpp -o Tore_param

using namespace std;

struct Camera {
    Vec3 position;// Position de la caméra
    Vec3 target{0, 0, 0}; // La caméra regarde vers l'origine
    Vec3 light{1, -1, 1};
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

constexpr int Ntheta = 100;
constexpr int Nphi = 50;
constexpr int H = 40;
constexpr int W = 80;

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

void afficher(const char (&screen)[H][W]) {
    std::string frame;
    frame.reserve((W + 1) * H);

    for (int j = 0; j < H; j++) {
        for (int i = 0; i < W; i++) {
            frame += screen[j][i];
        }
        frame += '\n';
    }

    std::cout << "\x1b[H" << frame << std::flush;
}
    
int main() {
    std::cout << "\x1b[2J\x1b[?25l";

    Param_projec param;
    param.R = 2;
    param.r = 3;

    Vec3 points[Ntheta][Nphi];

    for (int i = 0; i < Ntheta; i++) {
        double thetai = 2*(std::numbers::pi)*i / Ntheta;

        for (int j = 0; j < Nphi; j++) {
            double phij = 2*(std::numbers::pi)*j / Nphi;

            points[i][j] = param.Tore(thetai, phij);
        }
    }

    
    double zbuffer[H][W];
    char framebuffer[H][W];

    Camera cam;
    cam.position = {10, 0, 0}; //Caméra positionnée sur l'axe x à 5 unités de l'origine
    cam.K1 = 30;
    cam.K2 = 1; // Distance focale de la caméra

    double angleX = 0.01;
    double angleY = 0.25;

    bool running = true;

    while (running) {
        angleX += 0.07;
        angleY += 0.07;

        for (auto& ligne : zbuffer) {
        std::fill(std::begin(ligne), std::end(ligne),
        std::numeric_limits<double>::infinity());
        }
    
        for (auto& ligne : framebuffer) {
        std::fill(std::begin(ligne), std::end(ligne), ' ');
        }

        for (int i = 0; i < Ntheta; i++) {
            for (int j = 0; j < Nphi; j++) {
                Vec3 point = points[i][j];
                Mat3 rotationMatrix = rotX(angleX) * rotY(angleY);
                point = rotationMatrix * point;

                Vec3 normal = 
                {
                    std::cos(2 * std::numbers::pi * i / Ntheta) * std::cos(2 * std::numbers::pi * j / Nphi),
                    std::sin(2 * std::numbers::pi * i / Ntheta) * std::cos(2 * std::numbers::pi * j / Nphi),
                    std::sin(2 * std::numbers::pi * j / Nphi)
                };
                normal = rotationMatrix * normal;

                

                double luminosity = std::max(0.0, normal[0] * cam.light[0] + normal[1] * cam.light[1] + normal[2] * cam.light[2]) / (std::sqrt(3));

                float depth = cam.position[0] - point[0] ;

                if (depth > 0.01f) {
                    int a = static_cast<int>(W/2 + cam.K1 * point[1] / depth);
                    int b = static_cast<int>(H/2 - cam.K1 * point[2] / depth);

        
                        

                    if (0 <= b && b < H && 0 <= a && a < W) {
                        if (zbuffer[b][a] > std::sqrt( (point[0] - cam.position[0]) * (point[0] - cam.position[0]) + 
                                                   (point[1] - cam.position[1]) * (point[1] - cam.position[1]) + 
                                                   (point[2] - cam.position[2]) * (point[2] - cam.position[2]))) {
                            zbuffer[b][a] = std::sqrt( (point[0] - cam.position[0]) * (point[0] - cam.position[0]) + 
                                                   (point[1] - cam.position[1]) * (point[1] - cam.position[1]) + 
                                                   (point[2] - cam.position[2]) * (point[2] - cam.position[2]));
                            int index = static_cast<int>(luminosity * 14);

                            if (index < 0) index = 0;
                            if (index > 14) index = 14;

                            framebuffer[b][a] = "`.-_^;<!cj2dB%@"[index];
                    }
                }
            
            }
            
        }
        
        
    
        
}
afficher(framebuffer);
std::this_thread::sleep_for(
std::chrono::milliseconds(50));

std::cout << "\x1b[?25h";

        

    }
}



