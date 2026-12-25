#include "Debug.h"
void UpdateDebugFlags(AppVar& Var) {
    if (IsKeyPressed(KEY_F3)) {
        Var.debugMode = !Var.debugMode;
        if (Var.debugMode) {
            cout << "\n==========================================================\n";
            cout << "\n[Algorithm Explorer]: Внимание! Переход в режим отладки.\n";
            cout << "С - координаты курсора\n" << "G - координатная сетка \n" << "F - счётчик кадров\n";
            cout << "\n==========================================================\n";
        }
        else {
            cout << "\n==========================================================\n";
            cout << "\n[Algorithm Explorer]: Режим отладки выключен. Штатный режим работы.\n";
            cout << "\n==========================================================\n";
        }

    }
    if (IsKeyPressed(KEY_C) && Var.debugMode) {
        Var.showCoords = !Var.showCoords;
        cout << "[ОТЛАДКА]: Координаты " << (Var.showCoords ? "отображаются" : "скрыты") << "\n";
    }
    if (IsKeyPressed(KEY_G) && Var.debugMode) {
        Var.showGrid = !Var.showGrid;
        cout << "[ОТЛАДКА]: Координатная сетка " << (Var.showGrid ? "включена" : "выключена") << "\n";
    }
    if (IsKeyPressed(KEY_F) && Var.debugMode) {
        Var.showFPS = !Var.showFPS;
        cout << "[ОТЛАДКА]: Счётчик кадров " << (Var.showFPS ? "включён" : "выключен") << "\n";
    }
}
void DrawDebugOverlay(AppVar& Var, const Font& mainFont) {
    if (Var.showCoords && Var.debugMode) {
        Vector2 mousepos = GetMousePosition();
        DrawLine(0, mousepos.y, Var.wx, mousepos.y, Var.maincolor);
        DrawLine(mousepos.x, 0, mousepos.x, Var.wy, Var.maincolor);
        DrawCircle(mousepos.x, mousepos.y, 2, RED);
        string coords = "x:" + to_string((int)mousepos.x) + "\ty:" + to_string((int)mousepos.y);
        DrawTextEx(mainFont, coords.c_str(), Vector2{ mousepos.x + 15, mousepos.y + 15 }, 15, 1, RED);
    }
    if (Var.showGrid && Var.debugMode) {
        int gridsize = 50;
        for (int x = 0; x < Var.wx; x += gridsize) {
            DrawLine(x, 0, x, Var.wy, Var.maincolor);
        }
        for (int y = 0; y < Var.wy; y += gridsize) {
            DrawLine(0, y, Var.wx, y, Var.maincolor);
        }
    }
    if (Var.showFPS && Var.currentScreen == 2 || Var.showFPS && Var.debugMode && Var.currentScreen == 0) {
        const char* FPS = TextFormat("FPS: %i", GetFPS());
        Vector2 FPSBox{ 10, 10 };
        if (GetFPS() >= 30) {
            DrawTextEx(mainFont, FPS, FPSBox, 20, 1, GREEN);
        }
        else {
            DrawTextEx(mainFont, FPS, FPSBox, 20, 1, RED);
        };


    };

}