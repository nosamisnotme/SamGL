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

const int RES_W = 1280;
const int RES_H = 720;
const int SCALE = 4;
const char* TITLE = "GL TEST";
const int FPS = 60;
const double ASPECT = RES_W / RES_H;


int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int nCmdShow
) {
    SetProcessDPIAware();

    //initialize SamGL
    SamGL sam(RES_W, RES_H, SCALE, TITLE, hInstance, nCmdShow);

    using Clock = std::chrono::steady_clock;
    const auto frameRate = std::chrono::milliseconds(1000 / FPS);
    auto last = Clock::now();

    const double moveSpeed = std::chrono::duration<double>(std::chrono::milliseconds(200)).count();

   
    while (sam.update()) {
        //get dt to get velocity/update points properly
        auto now = Clock::now();
        double dt = std::chrono::duration<double>(now - last).count();
        
        if (dt > moveSpeed) {
            last = now;
            //clear screen
            sam.clear();


            //game logic....
            sam.setPixel(0, 0, 0x00ffffff);
        }

        std::this_thread::sleep_for(chrono::milliseconds(frameRate));
    }

    return 0;
}