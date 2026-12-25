#include "LAB1.h"
#include <vector>
#include <string>
#include <chrono>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cmath>
using namespace std;

static const int BAR_COUNT = 50;
static const int FULL_SIZE = 200;
static const int SORT_COUNT = 8;
static const int MAX_FRAMES = 100;
static const int TABLE_COLS = 4;

static const float DUR_MIN = 2.5f;
static const float DUR_EXTRA = 7.5f;

struct SortVis {
    string name;
    vector<vector<int>> frames;
    int currentFrame = 0;
    double totalTime = 0;
    long long comparisons = 0;
    long long swaps = 0;
    bool done = false;
    float greenWave = 0.0f;
    float progress = 0.0f;
    float duration = 1.0f;
};

struct TableCell {
    double time = 0;
    long long comparisons = 0;
    long long swaps = 0;
};

static vector<SortVis> sorts;
static TableCell tableData[SORT_COUNT][TABLE_COLS];
static bool initialized = false;
static bool tableMode = false;
static float tableAnimTimer = 0.0f;
static int tableAnimIndex = 0;

static vector<vector<int>>* g_frames = nullptr;
static long long g_comps = 0;
static long long g_swaps = 0;

static void recordSnapshot(int arr[]) {
    if (!g_frames) return;
    if ((int)g_frames->size() >= 20000) return;
    vector<int> frame;
    frame.reserve(BAR_COUNT);
    for (int i = 0; i < BAR_COUNT; i++) frame.push_back(arr[i * 4]);
    g_frames->push_back(frame);
}

static void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; j++) {
            g_comps++;
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                g_swaps++;
                recordSnapshot(arr);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

static void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            g_comps++;
            if (arr[j] < arr[min_idx]) min_idx = j;
        }
        if (min_idx != i) {
            swap(arr[i], arr[min_idx]);
            g_swaps++;
            recordSnapshot(arr);
        }
    }
}

static void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0) {
            g_comps++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                g_swaps++;
                j--;
                recordSnapshot(arr);
            }
            else break;
        }
        arr[j + 1] = key;
        recordSnapshot(arr);
    }
}

static int partitionQS(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        g_comps++;
        if (arr[j] < pivot) {
            i++;
            swap(arr[i], arr[j]);
            g_swaps++;
            recordSnapshot(arr);
        }
    }
    swap(arr[i + 1], arr[high]);
    g_swaps++;
    recordSnapshot(arr);
    return i + 1;
}

static void quickSortRec(int arr[], int low, int high) {
    if (low < high) {
        int pi = partitionQS(arr, low, high);
        quickSortRec(arr, low, pi - 1);
        quickSortRec(arr, pi + 1, high);
    }
}

static void quickSort(int arr[], int n) {
    quickSortRec(arr, 0, n - 1);
}

static void binaryInsertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i], left = 0, right = i;
        while (left < right) {
            g_comps++;
            int mid = left + (right - left) / 2;
            if (arr[mid] <= key) left = mid + 1;
            else right = mid;
        }
        for (int j = i; j > left; j--) {
            arr[j] = arr[j - 1];
            g_swaps++;
        }
        arr[left] = key;
        recordSnapshot(arr);
    }
}

static void shakerSort(int arr[], int n) {
    int left = 0, right = n - 1;
    while (left < right) {
        for (int i = left; i < right; i++) {
            g_comps++;
            if (arr[i] > arr[i + 1]) {
                swap(arr[i], arr[i + 1]);
                g_swaps++;
                recordSnapshot(arr);
            }
        }
        right--;
        for (int i = right; i > left; i--) {
            g_comps++;
            if (arr[i - 1] > arr[i]) {
                swap(arr[i - 1], arr[i]);
                g_swaps++;
                recordSnapshot(arr);
            }
        }
        left++;
    }
}

static void shellSort(int arr[], int n) {
    for (int gap = n / 2; gap > 0; gap /= 2) {
        for (int i = gap; i < n; i++) {
            int key = arr[i], j = i;
            while (j >= gap) {
                g_comps++;
                if (arr[j - gap] > key) {
                    arr[j] = arr[j - gap];
                    g_swaps++;
                    j -= gap;
                    recordSnapshot(arr);
                }
                else break;
            }
            arr[j] = key;
            recordSnapshot(arr);
        }
    }
}

static void heapify(int arr[], int n, int i) {
    int largest = i, left = 2 * i + 1, right = 2 * i + 2;
    if (left < n) { g_comps++; if (arr[left] > arr[largest]) largest = left; }
    if (right < n) { g_comps++; if (arr[right] > arr[largest]) largest = right; }
    if (largest != i) {
        swap(arr[i], arr[largest]);
        g_swaps++;
        recordSnapshot(arr);
        heapify(arr, n, largest);
    }
}

static void heapSort(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--) heapify(arr, n, i);
    for (int i = n - 1; i > 0; i--) {
        swap(arr[0], arr[i]);
        g_swaps++;
        recordSnapshot(arr);
        heapify(arr, i, 0);
    }
}

static void runSort(int idx, int arr[], int n) {
    switch (idx) {
    case 0: bubbleSort(arr, n); break;
    case 1: selectionSort(arr, n); break;
    case 2: insertionSort(arr, n); break;
    case 3: quickSort(arr, n); break;
    case 4: binaryInsertionSort(arr, n); break;
    case 5: shakerSort(arr, n); break;
    case 6: shellSort(arr, n); break;
    case 7: heapSort(arr, n); break;
    }
}

static void resampleFrames(vector<vector<int>>& frames) {
    if ((int)frames.size() <= MAX_FRAMES) return;
    vector<vector<int>> res;
    res.reserve(MAX_FRAMES);
    double step = (double)frames.size() / MAX_FRAMES;
    for (int i = 0; i < MAX_FRAMES; i++) {
        int idx = (int)(i * step);
        res.push_back(frames[idx]);
    }
    res.back() = frames.back();
    frames = res;
}

static void InitVisualization() {
    const char* names[SORT_COUNT] = {
        u8"Пузырьковая", u8"Выбор", u8"Вставка", u8"Быстрая",
        u8"Бинарная", u8"Шейкер", u8"Шелла", u8"Пирамидальная"
    };

    int base[FULL_SIZE];
    srand((unsigned)time(0));
    for (int i = 0; i < FULL_SIZE; i++) base[i] = rand() % 100 + 1;

    sorts.clear();
    for (int s = 0; s < SORT_COUNT; s++) {
        SortVis sv;
        sv.name = names[s];

        int arr[FULL_SIZE];
        copy(base, base + FULL_SIZE, arr);

        g_frames = nullptr;
        g_comps = 0;
        g_swaps = 0;
        auto start = chrono::high_resolution_clock::now();
        runSort(s, arr, FULL_SIZE);
        auto end = chrono::high_resolution_clock::now();
        sv.totalTime = chrono::duration<double, micro>(end - start).count();
        sv.comparisons = g_comps;
        sv.swaps = g_swaps;

        copy(base, base + FULL_SIZE, arr);
        vector<vector<int>> frames;
        {
            vector<int> frame;
            for (int i = 0; i < BAR_COUNT; i++) frame.push_back(arr[i * 4]);
            frames.push_back(frame);
        }

        g_frames = &frames;
        g_comps = 0;
        g_swaps = 0;
        runSort(s, arr, FULL_SIZE);

        {
            vector<int> frame;
            for (int i = 0; i < BAR_COUNT; i++) frame.push_back(arr[i * 4]);
            frames.push_back(frame);
        }
        g_frames = nullptr;

        resampleFrames(frames);
        sv.frames = frames;
        sv.currentFrame = 0;
        sv.progress = 0.0f;
        sv.done = false;
        sv.greenWave = 0.0f;

        sorts.push_back(sv);
    }

    float maxOps = 1.0f;
    for (int i = 0; i < SORT_COUNT; i++) {
        float ops = (float)(sorts[i].comparisons + sorts[i].swaps);
        if (ops > maxOps) maxOps = ops;
    }
    for (int i = 0; i < SORT_COUNT; i++) {
        float ops = (float)(sorts[i].comparisons + sorts[i].swaps);
        sorts[i].duration = DUR_MIN + DUR_EXTRA * (ops / maxOps);
    }
}

static void InitTable() {
    int ordered[FULL_SIZE], reversed[FULL_SIZE], randomArr[FULL_SIZE], partiallyArr[FULL_SIZE];
    srand((unsigned)time(0) + 42);
    for (int i = 0; i < FULL_SIZE; i++) {
        ordered[i] = i + 1;
        reversed[i] = FULL_SIZE - i;
        randomArr[i] = rand() % 100 + 1;
        partiallyArr[i] = i + 1;
    }
    for (int k = 0; k < 20; k++) {
        int i = rand() % FULL_SIZE;
        int j = rand() % FULL_SIZE;
        swap(partiallyArr[i], partiallyArr[j]);
    }

    int* arrays[TABLE_COLS] = { ordered, reversed, randomArr, partiallyArr };

    for (int t = 0; t < TABLE_COLS; t++) {
        for (int s = 0; s < SORT_COUNT; s++) {
            int arr[FULL_SIZE];
            copy(arrays[t], arrays[t] + FULL_SIZE, arr);
            g_frames = nullptr;
            g_comps = 0;
            g_swaps = 0;

            auto start = chrono::high_resolution_clock::now();
            runSort(s, arr, FULL_SIZE);
            auto end = chrono::high_resolution_clock::now();

            tableData[s][t].time = chrono::duration<double, micro>(end - start).count();
            tableData[s][t].comparisons = g_comps;
            tableData[s][t].swaps = g_swaps;
        }
    }
}

static Rectangle GetCellRect(int idx, int wx, int wy) {
    int margin = 20;
    int startY = 100;
    int topSpace = 28;
    int botSpace = 28;
    int bottomReserve = 80;
    int cellW = (wx - margin * 5) / 4;
    int cellH = (wy - startY - bottomReserve - margin * 3 - topSpace * 2 - botSpace * 2) / 2;
    int row = idx / 4;
    int col = idx % 4;
    int x = margin + col * (cellW + margin);
    int y = startY + row * (cellH + topSpace + botSpace + margin);
    return Rectangle{ (float)x, (float)y, (float)cellW, (float)cellH };
}

void UpdateLab1(AppVar& Var) {
    if (!initialized) {
        InitVisualization();
        InitTable();
        tableMode = false;
        tableAnimIndex = 0;
        tableAnimTimer = 0;
        initialized = true;
    }

    Rectangle backBtn = { 20, 20, 100, 40 };
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), backBtn)) {
        Var.currentScreen = 2;
        initialized = false;
        return;
    }

    if (!tableMode) {
        for (int i = 0; i < SORT_COUNT; i++) {
            if (!sorts[i].done) {
                sorts[i].progress += GetFrameTime() / sorts[i].duration;
                if (sorts[i].progress >= 1.0f) {
                    sorts[i].progress = 1.0f;
                    sorts[i].done = true;
                    sorts[i].currentFrame = (int)sorts[i].frames.size() - 1;
                }
                else {
                    sorts[i].currentFrame = (int)(sorts[i].progress * (sorts[i].frames.size() - 1));
                }
            }
            if (sorts[i].done && sorts[i].greenWave < 1.0f) {
                sorts[i].greenWave += GetFrameTime() / 1.2f;
                if (sorts[i].greenWave > 1.0f) sorts[i].greenWave = 1.0f;
            }
        }

        bool allDone = true;
        for (int i = 0; i < SORT_COUNT; i++) if (!sorts[i].done) allDone = false;

        if (allDone && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Rectangle tableBtn = { Var.wx / 2.0f - 150, Var.wy - 60.0f, 300, 40 };
            if (CheckCollisionPointRec(GetMousePosition(), tableBtn)) {
                tableMode = true;
                tableAnimTimer = 0;
                tableAnimIndex = 0;
            }
        }
    }
    else {
        int totalCells = SORT_COUNT * TABLE_COLS;
        if (tableAnimIndex < totalCells) {
            tableAnimTimer += GetFrameTime();
            if (tableAnimTimer >= 0.08f) {
                tableAnimTimer = 0;
                tableAnimIndex++;
            }
        }

        if (tableAnimIndex >= totalCells) {
            Rectangle backVisBtn = { Var.wx / 2.0f - 150, Var.wy - 50.0f, 300, 40 };
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && CheckCollisionPointRec(GetMousePosition(), backVisBtn)) {
                tableMode = false;
                for (int i = 0; i < SORT_COUNT; i++) {
                    sorts[i].progress = 0.0f;
                    sorts[i].currentFrame = 0;
                    sorts[i].done = false;
                    sorts[i].greenWave = 0.0f;
                }
            }
        }
    }
}

void DrawLab1(AppVar& Var, const Font& mainFont) {
    if (!initialized) return;

    Rectangle backBtn = { 20, 20, 100, 40 };
    DrawRectangleRec(backBtn, CheckCollisionPointRec(GetMousePosition(), backBtn) ? GREEN : DARKGREEN);
    DrawRectangleLinesEx(backBtn, 2, Var.maincolor);
    DrawTextEx(mainFont, u8"Назад", Vector2{ 35, 30 }, 20, 1, Var.maincolor);

    if (!tableMode) {
        DrawTextEx(mainFont, u8"ЛР1: Сортировки", Vector2{ 150, 25 }, 30, 1, Var.maincolor);

        bool allDone = true;
        for (int i = 0; i < SORT_COUNT; i++) if (!sorts[i].done) allDone = false;

        for (int i = 0; i < SORT_COUNT; i++) {
            Rectangle cell = GetCellRect(i, Var.wx, Var.wy);

            DrawTextEx(mainFont, sorts[i].name.c_str(), Vector2{ cell.x, cell.y - 24 }, 18, 1, Var.maincolor);

            DrawRectangleRec(cell, DARKGRAY);
            Color borderColor = Var.maincolor;
            float borderThick = 2.0f;
            if (sorts[i].done) {
                if (sorts[i].greenWave < 1.0f) {
                    float pulse = 0.5f + 0.5f * sinf(GetTime() * 9.0f);
                    borderThick = 2.0f + pulse * 2.5f;
                    borderColor = Color{ (unsigned char)(0 + pulse * 120), (unsigned char)(150 + pulse * 105), (unsigned char)(40 + pulse * 40), 255 };
                }
                else {
                    borderColor = GREEN;
                    borderThick = 2.0f;
                }
            }
            DrawRectangleLinesEx(cell, borderThick, borderColor);

            const vector<int>& frame = sorts[i].frames[sorts[i].currentFrame];
            int barAreaH = (int)cell.height - 30;
            int barAreaW = (int)cell.width - 20;
            float barWidth = (float)barAreaW / BAR_COUNT;

            const int WAVE_WIDTH = 8;
            float front = sorts[i].greenWave * (BAR_COUNT + WAVE_WIDTH);
            for (int b = 0; b < BAR_COUNT; b++) {
                int val = frame[b];
                float barHeight = (float)val / 100.0f * barAreaH;
                Color barColor = BLUE;
                if (sorts[i].done) {
                    float t = (front - b) / (float)WAVE_WIDTH;
                    if (t < 0.0f) t = 0.0f;
                    if (t > 1.0f) t = 1.0f;
                    unsigned char r = (unsigned char)(BLUE.r + (GREEN.r - BLUE.r) * t);
                    unsigned char g = (unsigned char)(BLUE.g + (GREEN.g - BLUE.g) * t);
                    unsigned char bl = (unsigned char)(BLUE.b + (GREEN.b - BLUE.b) * t);
                    unsigned char a = (unsigned char)(BLUE.a + (GREEN.a - BLUE.a) * t);
                    barColor = Color{ r, g, bl, a };
                }
                DrawRectangle((int)(cell.x + 10 + b * barWidth),
                    (int)(cell.y + 10 + barAreaH - barHeight),
                    (int)max(1.0f, barWidth),
                    (int)barHeight,
                    barColor);
            }

            float progress = (float)sorts[i].currentFrame / (sorts[i].frames.size() - 1);
            int progY = (int)cell.y + (int)cell.height - 16;
            int progW = (int)cell.width - 20;
            DrawRectangle((int)cell.x + 10, progY, progW, 4, WHITE);
            DrawRectangle((int)cell.x + 10, progY, (int)(progW * progress), 4, GREEN);

            if (sorts[i].done) {
                const char* tStr = TextFormat(u8"%i мкс", (int)round(sorts[i].totalTime));
                DrawTextEx(mainFont, tStr, Vector2{ cell.x + 4, cell.y + cell.height + 4 }, 16, 1, Var.maincolor);
            }
        }

        if (allDone) {
            Rectangle tableBtn = { Var.wx / 2.0f - 150, Var.wy - 60.0f, 300, 40 };
            DrawRectangleRec(tableBtn, CheckCollisionPointRec(GetMousePosition(), tableBtn) ? GREEN : DARKGREEN);
            DrawRectangleLinesEx(tableBtn, 2, Var.maincolor);
            Vector2 ts = MeasureTextEx(mainFont, u8"Показать сводную таблицу", 18, 1);
            DrawTextEx(mainFont, u8"Показать сводную таблицу", Vector2{ tableBtn.x + (tableBtn.width - ts.x) / 2, tableBtn.y + 10 }, 18, 1, Var.maincolor);
        }
    }
    else {
        int rowH = 55;
        int colW = 200;
        int nameColW = 170;
        int marginTop = 100;
        int totalTableW = nameColW + colW * TABLE_COLS;
        int marginLeft = (Var.wx - totalTableW) / 2;
        int totalCells = SORT_COUNT * TABLE_COLS;

        const char* colNames[TABLE_COLS] = {
            u8"Упорядоченный", u8"Обратный", u8"Случайный", u8"Частично упор."
        };

        Vector2 titleSize = MeasureTextEx(mainFont, u8"Сводная таблица", 32, 1);
        DrawTextEx(mainFont, u8"Сводная таблица", Vector2{ (Var.wx - titleSize.x) / 2, 30 }, 32, 1, Var.maincolor);

        for (int t = 0; t < TABLE_COLS; t++) {
            Rectangle hdr = { (float)(marginLeft + nameColW + t * colW), (float)marginTop, (float)colW, (float)rowH };
            DrawRectangleRec(hdr, { 60, 60, 80, 255 });
            DrawRectangleLinesEx(hdr, 2, Var.maincolor);
            Vector2 ts = MeasureTextEx(mainFont, colNames[t], 16, 1);
            DrawTextEx(mainFont, colNames[t], Vector2{ hdr.x + (hdr.width - ts.x) / 2, hdr.y + 17 }, 16, 1, Var.maincolor);
        }

        int cellsDrawn = 0;
        for (int s = 0; s < SORT_COUNT; s++) {
            int rowY = marginTop + rowH + s * rowH;

            Rectangle nameCell = { (float)marginLeft, (float)rowY, (float)nameColW, (float)rowH };
            DrawRectangleRec(nameCell, { 60, 60, 80, 255 });
            DrawRectangleLinesEx(nameCell, 2, Var.maincolor);
            DrawTextEx(mainFont, sorts[s].name.c_str(), Vector2{ nameCell.x + 10, nameCell.y + 15 }, 18, 1, Var.maincolor);

            for (int t = 0; t < TABLE_COLS; t++) {
                Rectangle cell = { (float)(marginLeft + nameColW + t * colW), (float)rowY, (float)colW, (float)rowH };

                if (cellsDrawn < tableAnimIndex) {
                    DrawRectangleRec(cell, { 40, 50, 60, 255 });
                }
                else if (cellsDrawn == tableAnimIndex && tableAnimIndex < totalCells) {
                    DrawRectangleRec(cell, { 40, 180, 60, 255 });
                }
                DrawRectangleLinesEx(cell, 2, Var.maincolor);

                if (cellsDrawn < tableAnimIndex) {
                    const char* tStr = TextFormat(u8"%i мкс", (int)round(tableData[s][t].time));
                    DrawTextEx(mainFont, tStr, Vector2{ cell.x + 10, cell.y + 5 }, 16, 1, GREEN);
                    const char* cStr = TextFormat(u8"Ср: %i  Пер: %i", (int)tableData[s][t].comparisons, (int)tableData[s][t].swaps);
                    DrawTextEx(mainFont, cStr, Vector2{ cell.x + 10, cell.y + 28 }, 14, 1, Var.maincolor);
                }
                cellsDrawn++;
            }
        }

        if (tableAnimIndex >= totalCells) {
            Rectangle backVisBtn = { Var.wx / 2.0f - 150, Var.wy - 50.0f, 300, 40 };
            DrawRectangleRec(backVisBtn, CheckCollisionPointRec(GetMousePosition(), backVisBtn) ? GREEN : DARKGREEN);
            DrawRectangleLinesEx(backVisBtn, 2, Var.maincolor);
            Vector2 ts = MeasureTextEx(mainFont, u8"К визуализации", 18, 1);
            DrawTextEx(mainFont, u8"К визуализации", Vector2{ backVisBtn.x + (backVisBtn.width - ts.x) / 2, backVisBtn.y + 10 }, 18, 1, Var.maincolor);
        }
    }
}