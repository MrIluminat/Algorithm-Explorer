#pragma once
#include "raylib.h"
#include "AppState.h"
#include <iostream>
#include <string>
Rectangle GetMainMenuRecCoords(int row, const AppVar& Var);
void DrawMainMenu(AppVar& Var, const Font& mainFont);
void UpdateMainMenu(AppVar& Var);