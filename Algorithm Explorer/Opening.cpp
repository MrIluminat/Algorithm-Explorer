#include "Opening.h"
void DrawOpening(AppVar& Var, const Font& mainFont, const Texture2D& Logo) {
	DrawTexture(Logo, (Var.wx - Logo.width)/2, (Var.wy - Logo.height) / 2,Var.LogoCol);
	Vector2 TxtPos = { (Var.wx - (MeasureTextEx(mainFont, "Algorithm Explorer",50,1).x)) / 2, 50.0f};
	DrawTextEx(mainFont, "Algorithm Explorer", TxtPos, 50, 1 , Var.maincolor);
	Rectangle ProgressBar = { (Var.wx - Logo.width) / 2, (Var.wy + Logo.height) / 2 + 50, 512, 50 };
	DrawRectangleRec (ProgressBar, DARKGRAY);
	DrawRectangle((Var.wx - 512) / 2, (Var.wy + Logo.width) / 2 + 50, Var.ProgressBarFill, 50, GREEN);
	DrawRectangleLinesEx(ProgressBar, 3, Var.maincolor);
}
void UpdateOpening(AppVar& Var) {
	float OpeningDur = 1.0f;
	Var.OpeningTimer += GetFrameTime();
	float TimeCalc = Var.OpeningTimer / OpeningDur;
	float ProgressBarFillDur = (TimeCalc < 1.0f) ? TimeCalc : 1.0f;
	Var.bkgcolor = Var.darkMode ? BLACK : WHITE;
	Var.maincolor = Var.darkMode ? WHITE : BLACK;
	Var.ProgressBarFill = Lerp(0.0f, 512.0f, ProgressBarFillDur);
	unsigned char alpha = (unsigned char)(Lerp(0.0f, 255.0f, ProgressBarFillDur));
	Var.LogoCol = { 255,255,255,alpha };
	if (Var.OpeningTimer >= OpeningDur) {
		cout << "\n[Algorithm Explorer]: Успешный запуск\n";
		Var.currentScreen = 2;
	}

}