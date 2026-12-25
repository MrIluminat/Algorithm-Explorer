#pragma once
#include "raylib.h"
#include "AppState.h"
#include <iostream>
#include <string>
using namespace std;
void UpdateDebugFlags(AppVar& Var);
void DrawDebugOverlay(AppVar& Var, const Font& mainFont);