#pragma once
#include "raylib.h"
#include "raymath.h"
#include "AppState.h"
#include <iostream>
#include <string>
using namespace std;
Rectangle GetMainMenuRecCoords(int row, int column, const AppVar& Var);
void DrawMainMenu(AppVar& Var, const Font& mainFont);
void UpdateMainMenu(AppVar& Var);