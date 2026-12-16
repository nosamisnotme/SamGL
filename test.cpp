#include"SamGL.h"
#include<thread>
#include<chrono>
using namespace std;

const int RES_W = 1280;
const int RES_H = 720;
const int SCALE = 4;
const char* TITLE = "GL TEST";
const int FPS = 60;

int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE,
    LPSTR,
    int nCmdShow
) {
    //initialize SamGL
    SamGL sam(RES_W, RES_H, SCALE, TITLE, hInstance, nCmdShow);

    using Clock = std::chrono::steady_clock;
    const auto frameRate = std::chrono::milliseconds(1000 / FPS);
    auto last = Clock::now();

    //rp rp1(0, 0, 0, 0x00FF0000);
    np vertex[4] = {np(-1, 1, 0.5, 0x00FF0000), np(-1, -1, 0.5, 0x00FF0000), np(1, -1, 0.5, 0x00FF0000), np(1, 1, 0.5, 0x00FF0000)};
    double vz = 1; //velocity along z axis
    //sam.setPoint(rp1);

    while (sam.update()) {
        //get dt to get velocity/update points properly
        auto now = Clock::now();
        double dt = std::chrono::duration<double>(now - last).count();
        last = now;
        //clear screen
        sam.clear();
        
        //game logic....
        for (int i = 0; i < 4; i++) {
            sam.setPoint(vertex[i]);
            vertex[i].z += (vz * dt);
        }
        
        std::this_thread::sleep_for(chrono::milliseconds(frameRate));
    }

    return 0;
}