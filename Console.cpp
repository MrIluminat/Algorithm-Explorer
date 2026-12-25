#include "Console.h"
void UpdateConsoleFlags(AppVar& Var) {
	if (IsKeyPressed(KEY_GRAVE)) {
		Var.ShowConsole = !Var.ShowConsole;
		cout << (Var.ShowConsole ? "\n[Algorithm Explorer]: Консоль отображена\n" : "\n[Algorithm Explorer]: Консоль скрыта\n");
	}


};
void DrawConsole(AppVar& Var, const Font& mainFont) {
	if (Var.ShowConsole) {
		Rectangle Console{};
	}
};
void UpdateConsole(AppVar& Var) {};
