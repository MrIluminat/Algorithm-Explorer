#include "Utilities.h"
#include <cmath>

Font LoadRussianFont(const char* fileName, int fontSize) {
    int codepoints[351];
    int count = 0;
    for (int i = 32; i <= 126; i++) {
        if (i == 124) continue;
        codepoints[count++] = i;
    }
    for (int i = 0x400; i <= 0x4FF; i++) {
        codepoints[count++] = i;
    }
    return LoadFontEx(fileName, fontSize, codepoints, count);
}

float LerpTimer(AppVar& Var, float Duration) {
    Var.Timer += GetFrameTime();
    float TimeCalc = Var.Timer / Duration;
    float LerpTime = (TimeCalc < 1.0f) ? TimeCalc : 1.0f;
    {
        if ((1 - TimeCalc) < 0.001f) return 1.0f;
    }
    return LerpTime;
}

float LerpDT(float current, float target, float speed, float deltaTime) {
    if (fabsf(target - current) < 0.001f) return target;
    return current + (target - current) * (1.0f - expf(-speed * deltaTime));
}