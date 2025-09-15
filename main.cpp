#include <iostream>
#include <cmath>
#include <thread>
#include <chrono>
#include <windows.h>

const int WIDTH = 80;
const int HEIGHT = 40;
const float R1 = 1.0f;
const float R2 = 2.0f;
const float K2 = 5.0f;
const float K1 = WIDTH * K2 * 3 / (8 * (R1 + R2));

void gotoxy(int x, int y) {
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void drawDonut(float A, float B) {
    char output[HEIGHT][WIDTH];
    float zBuffer[HEIGHT][WIDTH];
    
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            output[i][j] = ' ';
            zBuffer[i][j] = 0;
        }
    }

    float cosA = cos(A), sinA = sin(A);
    float cosB = cos(B), sinB = sin(B);

    for (float theta = 0; theta < 2 * M_PI; theta += 0.07) {
        float costheta = cos(theta), sintheta = sin(theta);
        
        for (float phi = 0; phi < 2 * M_PI; phi += 0.02) {
            float cosphi = cos(phi), sinphi = sin(phi);
            
            float circlex = R2 + R1 * costheta;
            float circley = R1 * sintheta;
            
            float x = circlex * (cosB * cosphi + sinA * sinB * sinphi) - circley * cosA * sinB;
            float y = circlex * (sinB * cosphi - sinA * cosB * sinphi) + circley * cosA * cosB;
            float z = K2 + cosA * circlex * sinphi + circley * sinA;
            float ooz = 1 / z;
            
            int xp = (int)(WIDTH / 2 + K1 * ooz * x);
            int yp = (int)(HEIGHT / 2 - K1 * ooz * y);
            
            float L = cosphi * costheta * sinB - cosA * costheta * sinphi - 
                     sinA * sintheta + cosB * (cosA * sintheta - costheta * sinA * sinphi);
            
            if (L > 0) {
                if (ooz > zBuffer[yp][xp]) {
                    zBuffer[yp][xp] = ooz;
                    int luminance_index = L * 8;
                    char shades[] = ".:-=+*#%@";
                    output[yp][xp] = shades[luminance_index > 8 ? 8 : luminance_index];
                }
            }
        }
    }

    gotoxy(0, 0);
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            std::cout << output[i][j];
        }
        std::cout << std::endl;
    }
}

int main() {
    system("cls");
    hideCursor();
    
    std::cout << " ASMR Пончик - Наслаждайтесь медитативной визуализацией \n";
    std::cout << "Нажмите Ctrl+C для выхода...\n\n";
    
    float A = 0, B = 0;
    
    while (true) {
        drawDonut(A, B);
        A += 0.07;
        B += 0.03;
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
    
    return 0;
}