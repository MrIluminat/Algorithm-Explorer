#include "MainMenu.h"
Rectangle GetMainMenuRecCoords(int row, const AppVar& Var) {
	for (int i = 0; i < 3; i++) {
		for (int j = 0; j < 2; j++) {
			Rectangle MainMenuBtn = { (Var.wx - 1100)/2 + 100*j, Var.wy / 4 + 150*i, 500, 100 };
		}
	}
}
void DrawMainMenu(AppVar& Var, const Font& mainFont) {
	Vector2 TxtPos = { (Var.wx - (MeasureTextEx(mainFont, "Algorithm Explorer",50,1).x)) / 2, 50.0f };
	DrawTextEx(mainFont, "Algorithm Explorer", TxtPos, 50, 1, Var.maincolor);
	DrawRectangle((Var.wx - 1100) / 2 + 600 * 0, Var.wy / 5 + 150 * 0,  500, 100, GREEN);
	DrawRectangle((Var.wx - 1100) / 2 + 600 * 1, Var.wy / 5 + 150 * 0, 500, 100, GREEN);
	DrawRectangle((Var.wx - 1100) / 2 + 600 * 0, Var.wy / 5 + 150 * 1, 500, 100, GREEN);
	DrawRectangle((Var.wx - 1100) / 2 + 600 * 1, Var.wy / 5 + 150 * 1, 500, 100, GREEN);
	DrawRectangle((Var.wx - 1100) / 2 + 600 * 0, Var.wy / 5 + 150 * 2, 500, 100, GREEN);
	DrawRectangle((Var.wx - 1100) / 2 + 600 * 1, Var.wy / 5 + 150 * 2, 500, 100, GREEN);
	DrawRectangle((Var.wx - 1100) / 2 + 600 * 0, Var.wy / 5 + 150 * 3, 500, 100, GREEN);
	DrawRectangle((Var.wx - 1100) / 2 + 600 * 1, Var.wy / 5 + 150 * 3, 500, 100, GREEN);
};
void UpdateMainMenu(AppVar& Var) {}