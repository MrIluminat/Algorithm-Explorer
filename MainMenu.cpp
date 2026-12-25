#include "MainMenu.h"
#include "ConsoleLabs.h"
Rectangle GetMainMenuRecCoords(int row, int column, const AppVar& Var) {
	return Rectangle{ float(Var.wx - 1100) / 2 + 600 * (column - 1), float(Var.wy) / 4 + 150 * (row - 1), 500, 100 };
}
void DrawMainMenu(AppVar& Var, const Font& mainFont) {
	Vector2 TxtPos = { (Var.wx - (MeasureTextEx(mainFont, "Algorithm Explorer", 50, 1).x)) / 2, 50.0f };
	float TitleTxtSize = 22.0;
	DrawTextEx(mainFont, "Algorithm Explorer", TxtPos, 50, 1, Var.maincolor);
	const char* BtnTitle[3][2] = {
		u8"ЛР 1. Сортировки",
		u8"ЛР 2. Рекурсивные алгоритмы",
		u8"ЛР 3. Динамическое программирование",
		u8"ЛР 4. Алгоритмы на графах",
		u8"ЛР 5. Обходы графов",
		u8"ЛР 6. Списки"
	};
	for (int i = 1; i <= 3; i++) {
		for (int j = 1; j <= 2; j++) {
			int LabIndex = (i * 2) - 1 + (j - 1);
			Rectangle rec = GetMainMenuRecCoords(i, j, Var);
			bool hover = CheckCollisionPointRec(GetMousePosition(), rec);
			bool isConsole = (LabIndex >= 3);
			Color fillColor, borderColor, textColor;
			if (isConsole) {
				fillColor = hover ? Color{ 220, 190, 50, 255 } : Color{ 180, 150, 30, 255 };
				borderColor = Var.maincolor;
				textColor = BLACK;
			}
			else {
				fillColor = hover ? GREEN : DARKGREEN;
				borderColor = Var.maincolor;
				textColor = Var.maincolor;
			}
			Vector2 TitlePos = { rec.x + (rec.width - MeasureTextEx(mainFont, BtnTitle[i - 1][j - 1], TitleTxtSize, 1).x) / 2, rec.y + (rec.height - MeasureTextEx(mainFont, BtnTitle[i - 1][j - 1], TitleTxtSize, 1).y) / 2 };
			DrawRectangleRec(rec, fillColor);
			DrawRectangleLinesEx(rec, 1, borderColor);
			DrawTextEx(mainFont, BtnTitle[i - 1][j - 1], TitlePos, TitleTxtSize, 1, textColor);
		}
	}
	Rectangle exitBtn = { 20, Var.wy - 80, 60, 60 };
	Rectangle homeBtn = { Var.wx - 80, Var.wy - 80, 60, 60 };
	Rectangle courseBtn = { float(Var.wx - 500) / 2, float(Var.wy) - 120, 500, 100 };
	bool hoverExit = CheckCollisionPointRec(GetMousePosition(), exitBtn);
	bool hoverHome = CheckCollisionPointRec(GetMousePosition(), homeBtn);
	bool hoverCourse = CheckCollisionPointRec(GetMousePosition(), courseBtn);
	DrawRectangleRec(exitBtn, hoverExit ? RED : Color{ 150, 30, 30, 255 });
	DrawRectangleLinesEx(exitBtn, 2, Var.maincolor);
	DrawRectangleRec(homeBtn, hoverHome ? BLUE : DARKBLUE);
	DrawRectangleLinesEx(homeBtn, 2, Var.maincolor);
	Vector2 exitTxtSize = MeasureTextEx(mainFont, "В", 34, 1);
	Vector2 homeTxtSize = MeasureTextEx(mainFont, "Н", 34, 1);
	DrawTextEx(mainFont, u8"В", Vector2{ exitBtn.x + (exitBtn.width - exitTxtSize.x) / 2, exitBtn.y + (exitBtn.height - exitTxtSize.y) / 2 }, 34, 1, WHITE);
	DrawTextEx(mainFont, u8"Н", Vector2{ homeBtn.x + (homeBtn.width - homeTxtSize.x) / 2, homeBtn.y + (homeBtn.height - homeTxtSize.y) / 2 }, 34, 1, WHITE);
	DrawRectangleRec(courseBtn, hoverCourse ? GREEN : DARKGREEN);
	DrawRectangleLinesEx(courseBtn, 1, Var.maincolor);
	Vector2 courseTxtSize = MeasureTextEx(mainFont, u8"Курсовая работа", TitleTxtSize, 1);
	DrawTextEx(mainFont, u8"Курсовая работа", Vector2{ courseBtn.x + (courseBtn.width - courseTxtSize.x) / 2, courseBtn.y + (courseBtn.height - courseTxtSize.y) / 2 }, TitleTxtSize, 1, Var.maincolor);
	if (Var.WarningTimer > 0.0f) {
		float TimeCalc = Var.WarningTimer;
		unsigned char alpha = (unsigned char)(255.0f * TimeCalc);
		Color WarningColor = { 230, 41, 55, alpha };
		DrawTextEx(mainFont, u8"В разработке!", Vector2{ Var.MousePos.x + 15, Var.MousePos.y + 15 }, 15, 1, WarningColor);
	}
}
void UpdateMainMenu(AppVar& Var) {
	bool hoveringConsole = false;
	for (int i = 1; i <= 3; i++) {
		for (int j = 1; j <= 2; j++) {
			int LabIndex = (i * 2) - 1 + (j - 1);
			bool hover = CheckCollisionPointRec(GetMousePosition(), GetMainMenuRecCoords(i, j, Var));
			if (LabIndex >= 3) {
				if (hover) hoveringConsole = true;
				if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
					RunConsoleLab(LabIndex);
				}
			}
			else {
				if (hover && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
					Var.currentScreen = LabIndex + 2;
				}
			}
		}
	}
	Rectangle exitBtn = { 20, Var.wy - 80, 60, 60 };
	Rectangle homeBtn = { Var.wx - 80, Var.wy - 80, 60, 60 };
	Rectangle courseBtn = { float(Var.wx - 500) / 2, float(Var.wy) - 120, 500, 100 };
	if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
		if (CheckCollisionPointRec(GetMousePosition(), exitBtn)) {
			Var.currentScreen = 99;
		}
		if (CheckCollisionPointRec(GetMousePosition(), homeBtn)) {
			Var.currentScreen = 0;
			SetWindowSize(Var.wlx, Var.wly);
			int mon = GetCurrentMonitor();
			int monwx = GetMonitorWidth(mon);
			int monwy = GetMonitorHeight(mon);
			int WinX = (monwx - Var.wlx) / 2;
			int WinY = (monwy - Var.wly) / 2;
			SetWindowPosition(WinX, WinY);
		}
		if (CheckCollisionPointRec(GetMousePosition(), courseBtn)) {
			Var.currentScreen = 9;
		}
	}
	if (hoveringConsole) {
		Var.WarningTimer = 1.0f;
	}
	else if (Var.WarningTimer > 0.0f) {
		Var.WarningTimer -= GetFrameTime();
		if (Var.WarningTimer < 0.0f) Var.WarningTimer = 0.0f;
	}
}