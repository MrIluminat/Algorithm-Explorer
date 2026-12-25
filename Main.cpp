#include "raylib.h"
#include "AppState.h"
#include "Utilities.h"
#include "Launcher.h"
#include "Opening.h"
#include "MainMenu.h"
#include "Debug.h"
#include "Console.h"
#include "LAB1.h"
#include "LAB2.h"
#include "Coursework.h"
#include <iostream>
#include <string>
using namespace std;

int main() {
    AppVar Var;
    setlocale(LC_ALL, "Rus");
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(Var.wlx, Var.wly, "Algorithm Explorer - Launcher");
    SetTargetFPS(30);
    Font LauncherFont = LoadRussianFont("consola.ttf", 20);
    Font mainFont = LoadRussianFont("consola.ttf", 50);
    Texture2D Logo = LoadTexture("logo.png");
    Image LauncherIco = LoadImage("icon.png");
    ImageFormat(&LauncherIco, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    SetWindowIcon(LauncherIco);
    UnloadImage(LauncherIco);
    while (!WindowShouldClose()) {
        if (Var.currentScreen == 99) break;
        switch (Var.currentScreen) {
        case 0: UpdateLauncherMenu(Var); break;
        case 1: UpdateOpening(Var); break;
        case 2: UpdateMainMenu(Var); break;
        case 3: UpdateLab1(Var); break;
        case 4: UpdateLab2(Var); break;
        case 5: break;
        case 6: break;
        case 7: break;
        case 8: break;
        case 9: UpdateCoursework(Var); break;
        }
        UpdateDebugFlags(Var);
        UpdateConsoleFlags(Var);
        BeginDrawing();
        ClearBackground(Var.darkMode ? BLACK : WHITE);
        switch (Var.currentScreen) {
        case 0: DrawLauncherMenu(Var, LauncherFont); break;
        case 1: DrawOpening(Var, mainFont, Logo); break;
        case 2: DrawMainMenu(Var, mainFont); break;
        case 3: DrawLab1(Var, mainFont); break;
        case 4: DrawLab2(Var, mainFont); break;
        case 5: break;
        case 6: break;
        case 7: break;
        case 8: break;
        case 9: DrawCoursework(Var, mainFont, LauncherFont); break;
        }
        DrawDebugOverlay(Var, LauncherFont);
        EndDrawing();
    }
    UnloadFont(LauncherFont);
    UnloadFont(mainFont);
    UnloadTexture(Logo);
    CloseWindow();
}