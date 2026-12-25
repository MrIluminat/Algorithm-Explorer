#pragma once
#include "raylib.h"
#include "AppState.h"
#include <iostream>
#include <string>
using namespace std;
Rectangle GetLauncherRecCoords(int row, int BtnNum, const AppVar& Var);
void UpdateLauncherMenu(AppVar& Var);
void DrawLauncherMenu(AppVar& Var, const Font& LauncherFont);