#include "Launcher.h"
Rectangle GetLauncherRecCoords(int row, int BtnNum, const AppVar& Var) {
    switch (BtnNum) {
    case 1:
        return Rectangle{ float(Var.wlx) / 2 + 145, float(Var.wly) / 5 + 50 * row, 25, 25 };
    case 2:
        return Rectangle{ float(Var.wlx) / 2 - 30, float(Var.wly) / 5 + 50 * row, 25, 25 };
    case 3:
        return Rectangle{ float(Var.wlx) / 2, float(Var.wly) / 5 + 50 * row, 140, 25 };
    default:
        return Rectangle{ 0,0,0,0 };
    };


}
void UpdateLauncherMenu(AppVar& Var) {
    int ResX[] = { 1280,1366,1600,1920 };
    int ResY[] = { 720,768,800,1080 };
    int FPS[] = { 30, 60, 0 };
    int toggle[]{ 1,0 };
    Rectangle Startbtn{ 150,400,200,50 };
    Var.lbkgcolor = Var.darkMode ? BLACK : WHITE;
    Var.lmaincolor = Var.darkMode ? WHITE : BLACK;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 MousePos = GetMousePosition();
        for (int i = 0; i < 4; i++) {
            switch (i) {
            case 0: {
                if (CheckCollisionPointRec(MousePos, GetLauncherRecCoords(i, 1, Var))) {
                    Var.ResInd = (Var.ResInd + 1) % 4;
                    cout << "\n[AE:LAUNCHER]: Разрешение установлено на " << ResX[Var.ResInd] << " x " << ResY[Var.ResInd] << "\n";
                }
                else if (CheckCollisionPointRec(MousePos, GetLauncherRecCoords(i, 2, Var))) {
                    Var.ResInd = (Var.ResInd - 1 + 4) % 4;
                    cout << "\n[AE:LAUNCHER]: Разрешение установлено на " << Var.wx << " x " << Var.wy << "\n";
                }
                Var.wx = ResX[Var.ResInd];
                Var.wy = ResY[Var.ResInd];

                break;
            }
            case 1: {
                if (CheckCollisionPointRec(MousePos, GetLauncherRecCoords(i, 1, Var))) {
                    Var.FPSLimInd = (Var.FPSLimInd + 1) % 3;
                    if (FPS[Var.FPSLimInd] != 0) {
                        cout << "\n[AE:LAUNCHER]: Лимит кадров установлен на " << FPS[Var.FPSLimInd] << " кадров в секунду" << "\n";
                    }
                    else {
                        cout << "\n[AE:LAUNCHER]: Лимит кадров установлен на максимум" << "\n";
                    }
                }
                else if (CheckCollisionPointRec(MousePos, GetLauncherRecCoords(i, 2, Var))) {
                    Var.FPSLimInd = (Var.FPSLimInd - 1 + 3) % 3;
                    if (FPS[Var.FPSLimInd] != 0) {
                        cout << "\n[AE:LAUNCHER]: Лимит кадров установлен на " << FPS[Var.FPSLimInd] << " кадров в секунду" << "\n";
                    }
                    else {
                        cout << "\n[AE:LAUNCHER]: Лимит кадров установлен на максимум" << "\n";
                    }
                }
                Var.targetFPS = FPS[Var.FPSLimInd];

                break;
            }
            case 2: {
                if (CheckCollisionPointRec(MousePos, GetLauncherRecCoords(i, 1, Var))) {
                    Var.darkModeInd = (Var.darkModeInd + 1) % 2;
                    cout << "\n[AE:LAUNCHER]: Тёмный режим " << (toggle[Var.darkModeInd] ? "включен" : "выключен") << "\n";
                }
                else if (CheckCollisionPointRec(MousePos, GetLauncherRecCoords(i, 2, Var))) {
                    Var.darkModeInd = (Var.darkModeInd - 1 + 2) % 2;
                    cout << "\n[AE:LAUNCHER]: Тёмный режим " << (toggle[Var.darkModeInd] ? "включен" : "выключен") << "\n";
                }
                Var.darkMode = toggle[Var.darkModeInd];

                break;
            }
            case 3: {
                if (CheckCollisionPointRec(MousePos, GetLauncherRecCoords(i, 1, Var))) {
                    Var.FPSModeInd = (Var.FPSModeInd + 1) % 2;
                    cout << "\n[AE:LAUNCHER]: Счётчик кадров " << (toggle[Var.FPSModeInd] ? "включен" : "выключен") << "\n";
                }
                else if (CheckCollisionPointRec(MousePos, GetLauncherRecCoords(i, 2, Var))) {
                    Var.FPSModeInd = (Var.FPSModeInd - 1 + 2) % 2;
                    cout << "\n[AE LAUNCHER]: Счётчик кадров " << (toggle[Var.FPSModeInd] ? "включен" : "выключен") << "\n";
                }
                Var.showFPS = toggle[Var.FPSModeInd];
                break;
            }
            }
        }
    }
    if (CheckCollisionPointRec(GetMousePosition(), Startbtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Var.currentScreen = 1;
        SetWindowSize(Var.wx, Var.wy);
        int mon = GetCurrentMonitor();
        int monwx = GetMonitorWidth(mon);
        int monwy = GetMonitorHeight(mon);
        int WinX = (monwx - Var.wx) / 2;
        int WinY = (monwy - Var.wy) / 2;
        SetWindowPosition(WinX, WinY);
        SetWindowTitle("Algorithm Explorer");
        SetTargetFPS(Var.targetFPS);
        cout << "\n[AE:LAUNCHER]: Разрешение установлено на " << Var.wx << " x " << Var.wy << "\n";
        cout << "\n[AE:LAUNCHER]: Лимит кадров установлен на " << Var.targetFPS << " кадров в секунду" << "\n";
        cout << "\n[AE:LAUNCHER]: Тёмный режим " << (Var.darkMode ? "включен" : "выключен") << "\n";
        cout << "\n[AE:LAUNCHER]: Счётчик кадров " << (Var.showFPS ? "включен" : "выключен") << "\n";
    }
}
void DrawLauncherMenu(AppVar& Var, const Font& LauncherFont) {
    Rectangle Startbtn{ 150,400,200,50 };
    const char* Upline = u8"Настройки Algorithm Explorer";
    const char* SBtxt = u8"Запуск";
    Vector2 SBtxtsize = MeasureTextEx(LauncherFont, SBtxt, 20, 1);
    Vector2 SBtxtpos = { Startbtn.x + (Startbtn.width - SBtxtsize.x) / 2, Startbtn.y + (Startbtn.height - SBtxtsize.y) / 2 + 2.0f };
    Vector2 Uplinesize = MeasureTextEx(LauncherFont, Upline, 20, 1);
    Vector2 Uplinepos = { (Var.wlx / 2) - Uplinesize.x / 2, 30.0f };
    DrawTextEx(LauncherFont, Upline, Uplinepos, 20, 1, Var.lmaincolor);
    CheckCollisionPointRec(GetMousePosition(), Startbtn) ? DrawRectangleRec(Startbtn, GREEN) : DrawRectangleRec(Startbtn, DARKGREEN);
    DrawRectangleLinesEx(Startbtn, 3, Var.lmaincolor);
    DrawTextEx(LauncherFont, SBtxt, SBtxtpos, 20, 1, BLACK);
    const char* menu[] = {
        u8"Разрешение:",
        u8"Лимит кадров:",
        u8"Тёмный режим:",
        u8"Счётчик кадров:"
    };
    const char* Res[] = {
        "1280 x 720",
        "1366 x 768",
        "1600 x 900",
        "1920 x 1080"

    };
    const char* FPSLim[] = {
        "30 FPS",
        "60 FPS",
        u8"Максимум"
    };
    const char* toggleMode[]{
        u8"Включен",
        u8"Выключен"
    };
    int TextSize = 20;
    Color BtnColor{ 100, 110, 120, 255 };
    Color HvBtnColor{ 100, 110, 120, 150 };
    int menusize = sizeof(menu) / sizeof(menu[0]);
    int Ressize = sizeof(Res) / sizeof(Res[0]);
    int FPSLimsize = sizeof(FPSLim) / sizeof(FPSLim[0]);
    int toggleModesize = sizeof(toggleMode) / sizeof(toggleMode[0]);
    for (int i = 0; i < menusize; i++) {
        Vector2 menupos = { Var.wlx / 15, Var.wly / 5 + 50 * i };
        DrawTextEx(LauncherFont, menu[i], menupos, 20, 1, Var.lmaincolor);
        DrawRectangleRec(GetLauncherRecCoords(i, 1, Var), Color(CheckCollisionPointRec(GetMousePosition(), GetLauncherRecCoords(i, 1, Var)) ? HvBtnColor : BtnColor));
        DrawRectangleRec(GetLauncherRecCoords(i, 2, Var), Color(CheckCollisionPointRec(GetMousePosition(), GetLauncherRecCoords(i, 2, Var)) ? HvBtnColor : BtnColor));
        DrawRectangleRec(GetLauncherRecCoords(i, 3, Var), { 100, 110, 120, 100 });
        DrawRectangleLinesEx(GetLauncherRecCoords(i, 1, Var), 1, Var.lmaincolor);
        DrawRectangleLinesEx(GetLauncherRecCoords(i, 2, Var), 1, Var.lmaincolor);
        DrawRectangleLinesEx(GetLauncherRecCoords(i, 3, Var), 1, Var.lmaincolor);
        DrawTextEx(LauncherFont, ">", Vector2{ GetLauncherRecCoords(i,1,Var).x + 6.f, GetLauncherRecCoords(i,1,Var).y + 3.0f }, 20, 1, Var.lmaincolor);
        DrawTextEx(LauncherFont, "<", Vector2{ GetLauncherRecCoords(i,2,Var).x + 6.0f, GetLauncherRecCoords(i,2,Var).y + 3.0f }, 20, 1, Var.lmaincolor);
    }
    Vector2 InfoBox1{ GetLauncherRecCoords(0,3,Var).x + ((GetLauncherRecCoords(0,3,Var).width - MeasureTextEx(LauncherFont, Res[Var.ResInd],TextSize,1).x) / 2), GetLauncherRecCoords(0,3,Var).y + 5.0f };
    Vector2 InfoBox2{ GetLauncherRecCoords(1,3,Var).x + ((GetLauncherRecCoords(1,3,Var).width - MeasureTextEx(LauncherFont, FPSLim[Var.FPSLimInd],TextSize,1).x) / 2), GetLauncherRecCoords(1,3,Var).y + 5.0f };
    Vector2 InfoBox3{ GetLauncherRecCoords(2,3,Var).x + ((GetLauncherRecCoords(2,3,Var).width - MeasureTextEx(LauncherFont, toggleMode[Var.darkModeInd],TextSize,1).x) / 2), GetLauncherRecCoords(2,3,Var).y + 5.0f };
    Vector2 InfoBox4{ GetLauncherRecCoords(3,3,Var).x + ((GetLauncherRecCoords(3,3,Var).width - MeasureTextEx(LauncherFont, toggleMode[Var.FPSModeInd],TextSize,1).x) / 2), GetLauncherRecCoords(3,3,Var).y + 5.0f };
    DrawTextEx(LauncherFont, Res[Var.ResInd], InfoBox1, TextSize, 1, Var.lmaincolor);
    DrawTextEx(LauncherFont, FPSLim[Var.FPSLimInd], InfoBox2, TextSize, 1, Var.lmaincolor);
    DrawTextEx(LauncherFont, toggleMode[Var.darkModeInd], InfoBox3, TextSize, 1, Var.lmaincolor);
    DrawTextEx(LauncherFont, toggleMode[Var.FPSModeInd], InfoBox4, TextSize, 1, Var.lmaincolor);
}