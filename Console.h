#pragma once
#include "raylib.h"
#include "AppState.h"
#include <iostream>
#include <string>
using namespace std;
void UpdateConsoleFlags(AppVar& Var);
void DrawConsole(AppVar& Var, const Font& mainFont);
void UpdateConsole(AppVar& Var);
