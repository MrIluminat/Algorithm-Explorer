#include "Coursework.h"
#include <vector>
#include <string>
#include <cmath>
#include <cstdio>
#include <algorithm>
#include <cstdlib>

using namespace std;

static const int CW_N = 8;
static const int CW_E = 14;

static const float CITY_NX[CW_N] = { 0.15f, 0.42f, 0.78f, 0.92f, 0.78f, 0.42f, 0.12f, 0.50f };
static const float CITY_NY[CW_N] = { 0.20f, 0.08f, 0.10f, 0.42f, 0.80f, 0.92f, 0.78f, 0.50f };
static const char* CITY_NAME[CW_N] = { u8"Склад", u8"Б", u8"В", u8"Г", u8"Д", u8"Е", u8"Ж", u8"З" };

struct CWEdge { int a, b; float w; };
static const CWEdge CW_EDGES[CW_E] = {
    {0, 1, 20.0f}, {0, 7, 15.0f}, {0, 6, 25.0f},
    {1, 2, 30.0f}, {1, 7, 18.0f},
    {2, 3, 22.0f}, {2, 7, 28.0f},
    {3, 4, 26.0f}, {3, 7, 20.0f},
    {4, 5, 24.0f}, {4, 7, 22.0f},
    {5, 6, 28.0f}, {5, 7, 16.0f},
    {6, 7, 21.0f}
};

static float CW_DIST[CW_N][CW_N];
static int CW_NEXT[CW_N][CW_N];
static bool cwInited = false;

struct CWOrder { int city, weight, priority, value, deadline; bool selected, loaded; };
struct CWSwap { int a, b; };

struct CWState {
    int phase;
    float phaseTimer;
    bool isTest;
    int capacity;
    vector<CWOrder> orders;
    vector<CWSwap> swaps;
    vector<int> perm;
    int stepIdx;
    float animT;
    int animA, animB;
    vector<int> loadSeq;
    int loadIdx;
    float loadT;
    int totalWeight, totalValue;
    vector<int> routePath;
    vector<float> edgeTimes;
    float routeTotalTime;
    float routeElapsed;
    float routeDistance;
    string statusLine;
    Texture2D carTex;
    bool carTexLoaded;
    bool carTexTried;
    unsigned int rng;
};

static CWState CW;

static float cwClamp(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static unsigned int cwRngNext() {
    CW.rng = CW.rng * 1103515245u + 12345u;
    return (CW.rng >> 16) & 0x7FFFu;
}
static int cwRand(int lo, int hi) {
    return lo + (int)(cwRngNext() % (unsigned int)(hi - lo + 1));
}

static void cwInit() {
    for (int i = 0; i < CW_N; i++)
        for (int j = 0; j < CW_N; j++) {
            CW_DIST[i][j] = (i == j) ? 0.0f : 1e9f;
            CW_NEXT[i][j] = -1;
        }
    for (int e = 0; e < CW_E; e++) {
        int a = CW_EDGES[e].a, b = CW_EDGES[e].b;
        CW_DIST[a][b] = CW_DIST[b][a] = CW_EDGES[e].w;
        CW_NEXT[a][b] = b;
        CW_NEXT[b][a] = a;
    }
    for (int k = 0; k < CW_N; k++)
        for (int i = 0; i < CW_N; i++)
            for (int j = 0; j < CW_N; j++)
                if (CW_DIST[i][k] + CW_DIST[k][j] < CW_DIST[i][j]) {
                    CW_DIST[i][j] = CW_DIST[i][k] + CW_DIST[k][j];
                    CW_NEXT[i][j] = CW_NEXT[i][k];
                }
    CW.phase = 0;
    CW.rng = 1337u;
    CW.carTexLoaded = false;
    CW.carTexTried = false;
    CW.statusLine = u8"Нажмите: Новые заказы";
    cwInited = true;
}

static vector<int> cwPath(int from, int to) {
    vector<int> p;
    p.push_back(from);
    if (from == to) return p;
    int cur = from;
    for (int g = 0; g < CW_N + 2 && cur != to; g++) {
        cur = CW_NEXT[cur][to];
        if (cur == -1) break;
        p.push_back(cur);
    }
    return p;
}

static void cwNewOrders(bool test) {
    CW.isTest = test;
    int count = test ? 50 : 12;
    CW.capacity = test ? 300 : 50;
    CW.orders.clear();
    CW.orders.resize(count);
    for (int i = 0; i < count; i++) {
        CWOrder& o = CW.orders[i];
        o.city = cwRand(1, CW_N - 1);
        o.weight = test ? cwRand(2, 30) : cwRand(5, 20);
        o.priority = cwRand(1, 3);
        o.value = cwRand(10, 200);
        o.deadline = cwRand(10, 120);
        o.selected = false;
        o.loaded = false;
    }
    CW.perm.resize(count);
    for (int i = 0; i < count; i++) CW.perm[i] = i;
    CW.swaps.clear();
    for (int i = 0; i < count; i++) {
        int minIdx = i;
        for (int j = i + 1; j < count; j++)
            if (CW.orders[CW.perm[j]].deadline < CW.orders[CW.perm[minIdx]].deadline) minIdx = j;
        if (minIdx != i) {
            CW.swaps.push_back({ i, minIdx });
            int t = CW.perm[i]; CW.perm[i] = CW.perm[minIdx]; CW.perm[minIdx] = t;
        }
    }
    for (int i = 0; i < count; i++) CW.perm[i] = i;
    CW.stepIdx = 0;
    CW.animT = 0;
    CW.animA = -1;
    CW.animB = -1;
    CW.phase = 1;
    CW.phaseTimer = 0;
    CW.totalWeight = 0;
    CW.totalValue = 0;
    CW.loadSeq.clear();
    CW.loadIdx = 0;
    CW.loadT = 0;
    CW.routePath.clear();
    CW.edgeTimes.clear();
    CW.routeTotalTime = 0;
    CW.routeElapsed = 0;
    CW.routeDistance = 0;
    CW.statusLine = u8"Сортируем...";
}

static void cwComputeLoad() {
    int n = (int)CW.orders.size();
    int cap = CW.capacity;
    vector<vector<int>> dp(n + 1, vector<int>(cap + 1, 0));
    for (int i = 1; i <= n; i++) {
        int w = CW.orders[i - 1].weight;
        int v = CW.orders[i - 1].value;
        for (int c = 0; c <= cap; c++) {
            dp[i][c] = dp[i - 1][c];
            if (c >= w) {
                int alt = dp[i - 1][c - w] + v;
                if (alt > dp[i][c]) dp[i][c] = alt;
            }
        }
    }
    for (int i = 0; i < n; i++) CW.orders[i].selected = false;
    CW.totalWeight = 0;
    CW.totalValue = 0;
    vector<int> selected;
    int c = cap;
    for (int i = n; i >= 1; i--) {
        if (dp[i][c] != dp[i - 1][c]) {
            CW.orders[i - 1].selected = true;
            selected.push_back(i - 1);
            c -= CW.orders[i - 1].weight;
        }
    }
    sort(selected.begin(), selected.end(), [](int a, int b) {
        float ra = (float)CW.orders[a].value / (float)CW.orders[a].weight;
        float rb = (float)CW.orders[b].value / (float)CW.orders[b].weight;
        return ra > rb;
        });
    CW.loadSeq = selected;
    CW.loadIdx = 0;
    CW.loadT = 0;
}

static float cwEdgeWeight(int a, int b) {
    for (int e = 0; e < CW_E; e++) {
        if ((CW_EDGES[e].a == a && CW_EDGES[e].b == b) || (CW_EDGES[e].a == b && CW_EDGES[e].b == a))
            return CW_EDGES[e].w;
    }
    return CW_DIST[a][b];
}

static void cwPushLeg(int from, int to) {
    vector<int> p = cwPath(from, to);
    for (int i = 0; i + 1 < (int)p.size(); i++) {
        int a = p[i], b = p[i + 1];
        float ew = cwEdgeWeight(a, b);
        CW.routePath.push_back(b);
        float t2 = ew * 0.04f;
        CW.edgeTimes.push_back(t2);
        CW.routeTotalTime += t2;
        CW.routeDistance += ew;
    }
}

static void cwComputeRoute() {
    vector<int> targets;
    for (int i = 0; i < (int)CW.perm.size(); i++) {
        int cardId = CW.perm[i];
        if (CW.orders[cardId].selected) {
            int city = CW.orders[cardId].city;
            bool seen = false;
            for (int t : targets) if (t == city) { seen = true; break; }
            if (!seen) targets.push_back(city);
        }
    }
    CW.routePath.clear();
    CW.edgeTimes.clear();
    CW.routeTotalTime = 0;
    CW.routeDistance = 0;
    CW.routeElapsed = 0;
    CW.routePath.push_back(0);
    int cur = 0;
    for (int t : targets) {
        cwPushLeg(cur, t);
        cur = t;
    }
    if (cur != 0) cwPushLeg(cur, 0);
}

void UpdateCoursework(AppVar& Var) {
    if (!cwInited) cwInit();
    float dt = GetFrameTime();
    float sp = CW.isTest ? 0.7f : 1.0f;
    float wx = (float)Var.wx;

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        float backW = 76.0f, testW = 56.0f, newW = 136.0f, btnH = 44.0f, gap = 8.0f;
        Rectangle backBtn = { wx - 15.0f - backW, 13.0f, backW, btnH };
        Rectangle testBtn = { backBtn.x - gap - testW, 13.0f, testW, btnH };
        Rectangle newBtn = { testBtn.x - gap - newW, 13.0f, newW, btnH };
        Vector2 mp = GetMousePosition();
        if (CheckCollisionPointRec(mp, backBtn)) { Var.currentScreen = 2; return; }
        if (CheckCollisionPointRec(mp, testBtn)) { cwNewOrders(true); return; }
        if (CheckCollisionPointRec(mp, newBtn)) { cwNewOrders(false); return; }
    }

    switch (CW.phase) {
    case 0: break;
    case 1: {
        if (CW.stepIdx < (int)CW.swaps.size()) {
            if (CW.animA == -1) {
                CW.animA = CW.perm[CW.swaps[CW.stepIdx].a];
                CW.animB = CW.perm[CW.swaps[CW.stepIdx].b];
                CW.animT = 0;
            }
            CW.animT += dt * sp / 0.3f;
            if (CW.animT >= 1.0f) {
                int a = CW.swaps[CW.stepIdx].a, b = CW.swaps[CW.stepIdx].b;
                int t = CW.perm[a]; CW.perm[a] = CW.perm[b]; CW.perm[b] = t;
                CW.stepIdx++;
                CW.animA = -1; CW.animB = -1;
                CW.animT = 0;
            }
        }
        if (CW.stepIdx >= (int)CW.swaps.size()) {
            CW.phase = 2;
            CW.phaseTimer = 0;
            CW.statusLine = u8"Сортировка: готово";
        }
        break;
    }
    case 2: {
        CW.phaseTimer += dt * sp;
        if (CW.phaseTimer >= 1.2f) {
            cwComputeLoad();
            CW.phase = 3;
            CW.phaseTimer = 0;
            CW.statusLine = u8"Погрузка...";
        }
        break;
    }
    case 3: {
        if (CW.loadIdx < (int)CW.loadSeq.size()) {
            CW.loadT += dt * sp / 0.4f;
            if (CW.loadT >= 1.0f) {
                int idx = CW.loadSeq[CW.loadIdx];
                CW.orders[idx].loaded = true;
                CW.totalWeight += CW.orders[idx].weight;
                CW.totalValue += CW.orders[idx].value;
                CW.loadIdx++;
                CW.loadT = 0;
            }
        }
        if (CW.loadIdx >= (int)CW.loadSeq.size()) {
            CW.phase = 4;
            CW.phaseTimer = 0;
            CW.statusLine = u8"Погрузка: готова";
        }
        break;
    }
    case 4: {
        CW.phaseTimer += dt * sp;
        if (CW.phaseTimer >= 1.2f) {
            cwComputeRoute();
            CW.phase = 5;
            CW.phaseTimer = 0;
            CW.routeElapsed = 0;
            CW.statusLine = u8"Навигация...";
        }
        break;
    }
    case 5: {
        CW.routeElapsed += dt * sp;
        if (CW.routeElapsed >= CW.routeTotalTime) {
            CW.routeElapsed = CW.routeTotalTime;
            CW.phase = 6;
            CW.phaseTimer = 0;
            CW.statusLine = u8"Маршрут: готов";
        }
        break;
    }
    case 6: {
        CW.phaseTimer += dt * sp;
        if (CW.phaseTimer >= 1.2f) {
            CW.phase = 7;
            CW.phaseTimer = 0;
            char buf[256];
            snprintf(buf, sizeof(buf), u8"Готово. Дистанция: %.1f, вес: %d/%d, ценность: %d",
                CW.routeDistance, CW.totalWeight, CW.capacity, CW.totalValue);
            CW.statusLine = buf;
        }
        break;
    }
    case 7: break;
    }
}

static void cwDrawButton(Rectangle r, const char* txt, bool hover, const Font& font, Color maincolor) {
    DrawRectangleRec(r, hover ? GREEN : DARKGREEN);
    DrawRectangleLinesEx(r, 1, maincolor);
    Vector2 ts = MeasureTextEx(font, txt, 16, 1);
    DrawTextEx(font, txt, { r.x + (r.width - ts.x) / 2, r.y + (r.height - ts.y) / 2 }, 16, 1, maincolor);
}

struct CWGrid {
    int cols, rows;
    float cw, ch, gap, gx, gy, fs;
};

static CWGrid cwCalcGrid(Rectangle area, int n) {
    CWGrid g;
    g.gap = 6.0f;
    if (n <= 12) g.cols = 4;
    else g.cols = (area.width >= 720.0f) ? 10 : 5;
    g.rows = (n + g.cols - 1) / g.cols;
    float maxW = (area.width - (g.cols - 1) * g.gap) / g.cols;
    float maxH = (area.height - (g.rows - 1) * g.gap) / g.rows;
    g.ch = cwClamp(min(maxH, maxW * 0.48f), 34.0f, 96.0f);
    g.cw = min(maxW, g.ch * 2.1f);
    float gridW = g.cols * g.cw + (g.cols - 1) * g.gap;
    float gridH = g.rows * g.ch + (g.rows - 1) * g.gap;
    g.gx = area.x + (area.width - gridW) / 2.0f;
    g.gy = area.y + (area.height - gridH) / 2.0f;
    g.fs = cwClamp(g.ch * 0.27f, 11.0f, 18.0f);
    return g;
}

static void cwDrawCard(Rectangle r, int cardId, CWOrder& o, float fs, const Font& font,
    Color bg, Color brd, Color tc) {
    DrawRectangleRec(r, bg);
    DrawRectangleLinesEx(r, 1, brd);
    char l1[64], l2[64];
    snprintf(l1, sizeof(l1), u8"#%d %s d:%d", cardId + 1, CITY_NAME[o.city], o.deadline);
    snprintf(l2, sizeof(l2), u8"в:%d ц:%d", o.weight, o.value);
    DrawTextEx(font, l1, { r.x + 5, r.y + 3 }, fs, 1, tc);
    DrawTextEx(font, l2, { r.x + 5, r.y + r.height * 0.5f }, fs, 1, tc);
}

static void cwDrawSort(Rectangle canvas, const Font& smallFont, AppVar& Var) {
    int n = (int)CW.orders.size();
    CWGrid g = cwCalcGrid({ canvas.x + 10, canvas.y + 10, canvas.width - 20, canvas.height - 20 }, n);
    auto slotPos = [&](int i) -> Vector2 {
        int r = i / g.cols, c = i % g.cols;
        return { g.gx + c * (g.cw + g.gap), g.gy + r * (g.ch + g.gap) };
        };
    if (CW.phase == 1) {
        char hdr[64];
        snprintf(hdr, sizeof(hdr), u8"Сортируем... %d / %d", CW.stepIdx, (int)CW.swaps.size());
        DrawTextEx(smallFont, hdr, { canvas.x + 15, canvas.y + 10 }, 18, 1, Var.maincolor);
    }
    for (int slot = 0; slot < n; slot++) {
        int cardId = CW.perm[slot];
        CWOrder& o = CW.orders[cardId];
        Vector2 pos = slotPos(slot);
        if (CW.phase == 1 && CW.animA != -1) {
            int a = CW.swaps[CW.stepIdx].a;
            int b = CW.swaps[CW.stepIdx].b;
            if (cardId == CW.animA) {
                Vector2 from = slotPos(a), to = slotPos(b);
                pos = { from.x + (to.x - from.x) * CW.animT, from.y + (to.y - from.y) * CW.animT };
            }
            else if (cardId == CW.animB) {
                Vector2 from = slotPos(b), to = slotPos(a);
                pos = { from.x + (to.x - from.x) * CW.animT, from.y + (to.y - from.y) * CW.animT };
            }
        }
        Rectangle r = { pos.x, pos.y, g.cw, g.ch };
        bool isAnim = (cardId == CW.animA || cardId == CW.animB);
        cwDrawCard(r, cardId, o, g.fs, smallFont,
            isAnim ? GREEN : DARKGREEN, Var.maincolor, Var.maincolor);
    }
}

static void cwDrawLoad(Rectangle canvas, const Font& smallFont, AppVar& Var) {
    int n = (int)CW.orders.size();
    float truckW = cwClamp(canvas.width * 0.24f, 170.0f, 290.0f);
    float truckH = cwClamp(canvas.height - 80.0f, 200.0f, 420.0f);
    float truckX = canvas.x + canvas.width - truckW - 15.0f;
    float truckY = canvas.y + 58.0f;
    Rectangle truckRect = { truckX, truckY, truckW, truckH };

    float cargoW = truckRect.width * 0.78f;
    float cargoH = truckRect.height - 24.0f;
    DrawRectangleRec({ truckX, truckY, cargoW, cargoH }, Color{ 40, 60, 50, 255 });
    DrawRectangleLinesEx({ truckX, truckY, cargoW, cargoH }, 2, Var.maincolor);
    float cabW = truckRect.width * 0.20f;
    float cabH = truckRect.height * 0.32f;
    DrawRectangleRec({ truckX + cargoW, truckY + cargoH - cabH, cabW, cabH }, Color{ 40, 60, 50, 255 });
    DrawRectangleLinesEx({ truckX + cargoW, truckY + cargoH - cabH, cabW, cabH }, 2, Var.maincolor);
    DrawCircle((int)(truckX + cargoW * 0.2f), (int)(truckY + cargoH + 10), 14, DARKGRAY);
    DrawCircle((int)(truckX + cargoW * 0.8f), (int)(truckY + cargoH + 10), 14, DARKGRAY);

    float truckFs = cwClamp(truckW * 0.065f, 12.0f, 16.0f);
    char buf[128];
    snprintf(buf, sizeof(buf), u8"Вес: %d / %d", CW.totalWeight, CW.capacity);
    DrawTextEx(smallFont, buf, { truckX + 8, truckY + 8 }, truckFs, 1, Var.maincolor);
    snprintf(buf, sizeof(buf), u8"Ценность: %d", CW.totalValue);
    DrawTextEx(smallFont, buf, { truckX + 8, truckY + 8 + truckFs + 4 }, truckFs, 1, Var.maincolor);

    int loadedCount = 0;
    for (int i = 0; i < (int)CW.orders.size(); i++) if (CW.orders[i].loaded) loadedCount++;
    float boxAreaY = truckY + 16 + truckFs * 2 + 8;
    float boxAreaH = cargoH - (boxAreaY - truckY) - 8;
    float boxAreaW = cargoW - 16;
    int boxCols = (int)cwClamp(boxAreaW / 16.0f, 4.0f, 14.0f);
    float boxW = (boxAreaW - (boxCols - 1) * 3.0f) / boxCols;
    float boxH = boxW * 0.7f;
    if (boxH < 8.0f) boxH = 8.0f;
    for (int i = 0; i < loadedCount; i++) {
        int r = i / boxCols, c = i % boxCols;
        float bx = truckX + 8 + c * (boxW + 3.0f);
        float by = boxAreaY + r * (boxH + 3.0f);
        if (by + boxH > truckY + cargoH - 4) break;
        DrawRectangleRec({ bx, by, boxW, boxH }, DARKGREEN);
        DrawRectangleLinesEx({ bx, by, boxW, boxH }, 1, Var.maincolor);
    }

    Rectangle whArea = { canvas.x + 10, canvas.y + 10, canvas.width - truckW - 40, canvas.height - 20 };
    CWGrid g = cwCalcGrid(whArea, n);
    for (int slot = 0; slot < n; slot++) {
        int cardId = CW.perm[slot];
        CWOrder& o = CW.orders[cardId];
        if (o.loaded) continue;
        Vector2 pos = { g.gx + (slot % g.cols) * (g.cw + g.gap), g.gy + (slot / g.cols) * (g.ch + g.gap) };
        bool isFlying = false;
        if (CW.phase == 3 && CW.loadIdx < (int)CW.loadSeq.size() && CW.loadSeq[CW.loadIdx] == cardId) {
            Vector2 truckPos = { truckX + cargoW * 0.5f - g.cw * 0.5f, truckY + cargoH * 0.5f - g.ch * 0.5f };
            pos = { pos.x + (truckPos.x - pos.x) * CW.loadT, pos.y + (truckPos.y - pos.y) * CW.loadT };
            isFlying = true;
        }
        Rectangle r = { pos.x, pos.y, g.cw, g.ch };
        Color bg = isFlying ? GREEN : (o.selected ? DARKGREEN : Color{ 60, 60, 60, 255 });
        Color brd = (o.selected || isFlying) ? Var.maincolor : Color{ 100, 100, 100, 255 };
        Color tc = (o.selected || isFlying) ? Var.maincolor : Color{ 150, 150, 150, 255 };
        cwDrawCard(r, cardId, o, g.fs, smallFont, bg, brd, tc);
    }
}

static void cwDrawRoute(Rectangle canvas, const Font& smallFont, AppVar& Var) {
    Vector2 cp[CW_N];
    for (int i = 0; i < CW_N; i++)
        cp[i] = { canvas.x + 15.0f + CITY_NX[i] * (canvas.width - 30.0f),
                  canvas.y + 50.0f + CITY_NY[i] * (canvas.height - 80.0f) };

    float edgeFs = cwClamp(min(canvas.width, canvas.height) * 0.018f, 11.0f, 15.0f);
    for (int e = 0; e < CW_E; e++) {
        int a = CW_EDGES[e].a, b = CW_EDGES[e].b;
        DrawLineEx(cp[a], cp[b], 2, Color{ 90, 100, 120, 255 });
        Vector2 mid = { (cp[a].x + cp[b].x) / 2, (cp[a].y + cp[b].y) / 2 };
        char wbuf[8];
        snprintf(wbuf, sizeof(wbuf), "%d", (int)CW_EDGES[e].w);
        Vector2 ts = MeasureTextEx(smallFont, wbuf, edgeFs, 1);
        DrawTextEx(smallFont, wbuf, { mid.x - ts.x / 2, mid.y - ts.y / 2 }, edgeFs, 1, Color{ 150, 150, 170, 255 });
    }

    float acc = 0;
    for (int i = 0; i + 1 < (int)CW.routePath.size(); i++) {
        int a = CW.routePath[i], b = CW.routePath[i + 1];
        if (acc < CW.routeElapsed) {
            float frac = 1.0f;
            if (i < (int)CW.edgeTimes.size() && acc + CW.edgeTimes[i] > CW.routeElapsed)
                frac = (CW.routeElapsed - acc) / CW.edgeTimes[i];
            Vector2 pa = cp[a], pb = cp[b];
            Vector2 pb2 = { pa.x + (pb.x - pa.x) * frac, pa.y + (pb.y - pa.y) * frac };
            DrawLineEx(pa, pb2, 4, GREEN);
        }
        if (i < (int)CW.edgeTimes.size()) acc += CW.edgeTimes[i];
    }

    float cr = cwClamp(min(canvas.width, canvas.height) * 0.022f, 12.0f, 20.0f);
    float cityFs = cwClamp(cr * 0.75f, 11.0f, 15.0f);
    for (int i = 0; i < CW_N; i++) {
        Color cc = (i == 0) ? BLUE : Color{ 80, 120, 80, 255 };
        DrawCircleV(cp[i], cr, cc);
        DrawCircleLines((int)cp[i].x, (int)cp[i].y, cr, Var.maincolor);
        Vector2 ts = MeasureTextEx(smallFont, CITY_NAME[i], cityFs, 1);
        DrawTextEx(smallFont, CITY_NAME[i], { cp[i].x - ts.x / 2, cp[i].y + cr + 4 }, cityFs, 1, Var.maincolor);
    }

    Vector2 carPos = cp[0];
    float acc2 = 0;
    for (int i = 0; i + 1 < (int)CW.routePath.size(); i++) {
        if (i >= (int)CW.edgeTimes.size()) break;
        if (CW.routeElapsed <= acc2 + CW.edgeTimes[i]) {
            float frac = (CW.routeElapsed - acc2) / CW.edgeTimes[i];
            if (frac < 0) frac = 0;
            if (frac > 1) frac = 1;
            int a = CW.routePath[i], b = CW.routePath[i + 1];
            carPos = { cp[a].x + (cp[b].x - cp[a].x) * frac, cp[a].y + (cp[b].y - cp[a].y) * frac };
            break;
        }
        acc2 += CW.edgeTimes[i];
    }
    if (CW.routeElapsed >= CW.routeTotalTime && CW.routePath.size() > 0)
        carPos = cp[CW.routePath.back()];

    if (!CW.carTexTried) {
        CW.carTex = LoadTexture("car.png");
        CW.carTexLoaded = (CW.carTex.width > 0);
        CW.carTexTried = true;
    }
    float carSize = cwClamp(cr * 2.3f, 28.0f, 46.0f);
    if (CW.carTexLoaded) {
        DrawTexturePro(CW.carTex, { 0, 0, (float)CW.carTex.width, (float)CW.carTex.height },
            { carPos.x - carSize / 2, carPos.y - carSize / 2, carSize, carSize }, { 0, 0 }, 0, WHITE);
    }
    else {
        DrawRectangleRec({ carPos.x - carSize / 2, carPos.y - carSize / 2, carSize, carSize }, BLUE);
        DrawRectangleLinesEx({ carPos.x - carSize / 2, carPos.y - carSize / 2, carSize, carSize }, 2, Var.maincolor);
        Vector2 ts = MeasureTextEx(smallFont, u8"М", carSize * 0.55f, 1);
        DrawTextEx(smallFont, u8"М", { carPos.x - ts.x / 2, carPos.y - ts.y / 2 }, carSize * 0.55f, 1, WHITE);
    }

    if (CW.phase == 5)
        DrawTextEx(smallFont, u8"Навигация...", { canvas.x + 15, canvas.y + 10 }, 18, 1, Var.maincolor);
    if (CW.phase >= 6) {
        char buf[256];
        snprintf(buf, sizeof(buf), u8"Дистанция: %.1f, Вес: %d/%d, Ценность: %d",
            CW.routeDistance, CW.totalWeight, CW.capacity, CW.totalValue);
        DrawTextEx(smallFont, buf, { canvas.x + 15, canvas.y + 10 }, 18, 1, Var.maincolor);
    }
}

void DrawCoursework(AppVar& Var, const Font& mainFont, const Font& smallFont) {
    if (!cwInited) cwInit();
    float wx = (float)Var.wx, wy = (float)Var.wy;
    Vector2 mp = GetMousePosition();

    DrawRectangle(0, 0, (int)wx, 70, Color{ 25, 30, 40, 255 });
    DrawLine(0, 70, (int)wx, 70, Var.maincolor);

    float titleFs = (wx >= 950.0f) ? 22.0f : 18.0f;
    const char* titleTxt = u8"Умный логистический центр";
    Vector2 titleSz = MeasureTextEx(mainFont, titleTxt, titleFs, 1);
    DrawTextEx(mainFont, titleTxt, { 15, 35.0f - titleSz.y / 2 }, titleFs, 1, Var.maincolor);

    float backW = 76.0f, testW = 56.0f, newW = 136.0f, btnH = 44.0f, gap = 8.0f;
    Rectangle backBtn = { wx - 15.0f - backW, 13.0f, backW, btnH };
    Rectangle testBtn = { backBtn.x - gap - testW, 13.0f, testW, btnH };
    Rectangle newBtn = { testBtn.x - gap - newW, 13.0f, newW, btnH };
    cwDrawButton(backBtn, u8"Назад", CheckCollisionPointRec(mp, backBtn), smallFont, Var.maincolor);
    cwDrawButton(testBtn, u8"test", CheckCollisionPointRec(mp, testBtn), smallFont, Var.maincolor);
    cwDrawButton(newBtn, u8"Новые заказы", CheckCollisionPointRec(mp, newBtn), smallFont, Var.maincolor);

    float availStart = 15.0f + titleSz.x + 12.0f;
    float availEnd = newBtn.x - 12.0f;
    float availW = availEnd - availStart;
    int pillState[3];
    if (CW.phase <= 0) { pillState[0] = 0; pillState[1] = 0; pillState[2] = 0; }
    else if (CW.phase <= 2) { pillState[0] = 1; pillState[1] = 0; pillState[2] = 0; }
    else if (CW.phase <= 4) { pillState[0] = 2; pillState[1] = 1; pillState[2] = 0; }
    else if (CW.phase <= 6) { pillState[0] = 2; pillState[1] = 2; pillState[2] = 1; }
    else { pillState[0] = 2; pillState[1] = 2; pillState[2] = 2; }
    const char* pillTxt[3] = { u8"Сортировка", u8"Погрузка", u8"Маршрут" };
    if (availW >= 170.0f) {
        float pillGap = 6.0f;
        float pillW = min(125.0f, (availW - 2 * pillGap) / 3.0f);
        float pillH = 40.0f;
        float totalW = 3 * pillW + 2 * pillGap;
        float px = availStart + (availW - totalW) / 2.0f;
        float pFs = cwClamp(pillW * 0.14f, 12.0f, 15.0f);
        for (int i = 0; i < 3; i++) {
            Rectangle r = { px + i * (pillW + pillGap), 15.0f, pillW, pillH };
            Color bg = pillState[i] == 1 ? GREEN : (pillState[i] == 2 ? DARKGREEN : Color{ 60, 60, 60, 255 });
            DrawRectangleRec(r, bg);
            DrawRectangleLinesEx(r, 1, Var.maincolor);
            Vector2 ts = MeasureTextEx(smallFont, pillTxt[i], pFs, 1);
            Color tc = pillState[i] == 0 ? Color{ 150, 150, 150, 255 } : Var.maincolor;
            DrawTextEx(smallFont, pillTxt[i], { r.x + (r.width - ts.x) / 2, r.y + (r.height - ts.y) / 2 }, pFs, 1, tc);
        }
    }

    Rectangle canvas = { 15.0f, 78.0f, wx - 30.0f, wy - 78.0f - 48.0f };
    DrawRectangleRec(canvas, Color{ 30, 35, 45, 255 });
    DrawRectangleLinesEx(canvas, 1, Var.maincolor);

    if (CW.phase == 0) {
        const char* hint = u8"Нажмите: Новые заказы";
        Vector2 ts = MeasureTextEx(smallFont, hint, 22, 1);
        DrawTextEx(smallFont, hint, { canvas.x + (canvas.width - ts.x) / 2, canvas.y + canvas.height / 2 - 20 }, 22, 1, Var.maincolor);
    }
    else if (CW.phase <= 2) {
        cwDrawSort(canvas, smallFont, Var);
    }
    else if (CW.phase <= 4) {
        cwDrawLoad(canvas, smallFont, Var);
    }
    else {
        cwDrawRoute(canvas, smallFont, Var);
    }

    if (CW.phase == 2 || CW.phase == 4 || CW.phase == 6) {
        const char* plateTxt = CW.phase == 2 ? u8"Сортировка: готово" :
            (CW.phase == 4 ? u8"Погрузка: готова" : u8"Маршрут: готов");
        float pw = cwClamp(canvas.width * 0.24f, 190.0f, 280.0f);
        float ph = 44.0f;
        Rectangle pr = { canvas.x + (canvas.width - pw) / 2, canvas.y + 8, pw, ph };
        DrawRectangleRec(pr, GREEN);
        DrawRectangleLinesEx(pr, 2, Var.maincolor);
        Vector2 ts = MeasureTextEx(smallFont, plateTxt, 20, 1);
        DrawTextEx(smallFont, plateTxt, { pr.x + (pr.width - ts.x) / 2, pr.y + (pr.height - ts.y) / 2 }, 20, 1, Var.maincolor);
    }

    DrawRectangle(0, (int)wy - 48, (int)wx, 48, Color{ 25, 30, 40, 255 });
    DrawLine(0, (int)wy - 48, (int)wx, (int)wy - 48, Var.maincolor);
    DrawTextEx(smallFont, CW.statusLine.c_str(), { 15, wy - 36 }, 18, 1, Var.maincolor);
}