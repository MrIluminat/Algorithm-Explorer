#include "raylib.h"
#include "AppState.h"
#include "Launcher.h"
#include "Opening.h"
#include "MainMenu.h"
#include "Debug.h"
#include <iostream>
#include <string>
using namespace std;
// Функция загрузки шрифта с кириллицей
Font LoadRussianFont(const char* fileName, int fontSize) {
    int codepoints[351];
    int count = 0;
    for (int i = 32; i <= 126; i++) {
        if (i == 124) continue;
        codepoints[count++] = i;
    }
    for (int i = 0x400; i <= 0x4FF; i++) {
        codepoints[count++] = i;
    }
    return LoadFontEx(fileName, fontSize, codepoints, count);
}
int main() {
    AppVar Var;
    setlocale(LC_ALL, "Rus");
    SetTraceLogLevel(LOG_WARNING);
    SetTargetFPS(30);
    InitWindow(Var.wlx, Var.wly, "Algorithm Explorer - Launcher");
    Font LauncherFont = LoadRussianFont("consola.ttf", 20);
    Font mainFont = LoadRussianFont("consola.ttf", 50);
    Texture2D Logo = LoadTexture("logo.png");
    Image LauncherIco = LoadImage("icon.png");
    ImageFormat(&LauncherIco, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
    SetWindowIcon(LauncherIco);
    UnloadImage(LauncherIco);
    while (!WindowShouldClose()) {
        switch (Var.currentScreen) {
            case 0: {
                UpdateLauncherMenu(Var);
                break;
            }
            case 1: {
                UpdateOpening(Var);
                break;
            }
            case 2: {
                UpdateMainMenu(Var);
                break;
            }

        }
        UpdateDebugFlags(Var);
        BeginDrawing();
        switch (Var.currentScreen) {
        case 0: {
            DrawLauncherMenu(Var, LauncherFont);
            break;
        }
        case 1: {
            DrawOpening(Var, mainFont, Logo);
            break;
        }
        case 2: {
            DrawMainMenu(Var, mainFont);
            break;
        }
        }
        DrawDebugOverlay(Var, LauncherFont);
        BeginDrawing();
        ClearBackground(Var.lbkgcolor);
        EndDrawing();
    }
    UnloadFont(LauncherFont);
    UnloadFont(mainFont);
    UnloadTexture(Logo);
    CloseWindow();
    }