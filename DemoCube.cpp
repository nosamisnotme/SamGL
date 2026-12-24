/*
nosamisnotme
12/20/2026
SamGL
File: DemoCube.cpp
Description: (Contains a main compiler entrypoint)
    A demo implementation of SamGL. Displays a rotating cube.
*/

#include"SamGL.h"
#include<iostream>

#include<thread>
#include<chrono>
using namespace std;

const int RES_W = 1800;
const int RES_H = 1125;
const int SCALE = 2;
const char* TITLE = "SamGL TEST CUBE";
const int FPS = 60;
const int FOV = 60;
const double ASPECT = double(RES_W) / RES_H;


int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int nCmdShow
) {
    SetProcessDPIAware();

    //initialize SamGL
    SamGL sam(RES_W, RES_H, SCALE, TITLE, hInstance, nCmdShow);

    //initialize clock
    using Clock = std::chrono::steady_clock;
    const auto frameRate = std::chrono::milliseconds(1000 / FPS);
    auto last = Clock::now();

    //initialize objects(cube)
    Cube c1(0, 0, 0, 1);
    Cube c2(0, 0, 0, 2);
    Cube c3(0, 0, 0, 3);

    //initialize camera at (0,0,5)
    Mat4 view = translationMatrix(0,0,5);
    //initialize perspective matrix(handles aspect ratio and FOV)
    Mat4 proj = perspectiveMatrix(rad(FOV), ASPECT, 0.1, 100);

    while (sam.update()) {
        sam.clear();
        //get dt to get velocity/update points properly
        auto now = Clock::now();
        double dt = std::chrono::duration<double>(now - last).count();
        last = now;
        
        //rotate cube
        c1.rotate(dt * 0.25, dt * 0.25, 0);
        c2.rotate(dt * -0.5, dt * -0.5, 0);
        c3.rotate(dt * .75, dt * .75, 0);
        
        //draw cube
        sam.draw(c1,view,proj);
        sam.draw(c2, view, proj);
        sam.draw(c3, view, proj);

        std::this_thread::sleep_for(frameRate);
    }

    return 0;
}