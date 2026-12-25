#pragma once
#include "raylib.h"
#include "AppState.h"

Font LoadRussianFont(const char* fileName, int fontSize);
float LerpTimer(AppVar& Var, float Duration);
float LerpDT(float current, float target, float speed, float deltaTime);