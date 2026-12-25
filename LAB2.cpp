#include "LAB2.h"
#include "Utilities.h"
#include <vector>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
using namespace std;

static const int MAX_LOGS = 1000;
static const int HANOI_MAX = 7;
static const int QUEENS_MAX = 8;

struct LogLine {
	string text;
	Color color;
};

struct MaxStep {
	int index;
	int currentVal;
	bool isNewMax;
	bool isEqual;
	int prevMaxVal;
	int prevMaxIdx;
	int maxVal;
	int maxIdx;
};

struct HanoiStep {
	int disk;
	int from;
	int to;
};

struct KnightCell {
	int r;
	int c;
};

struct QueensStep {
	int type;
	int row;
	int col;
};

static vector<LogLine> logs;
static string inputBuffer;
static bool waitingInput = false;
static int currentTask = 0;
static int inputStage = 0;
static int tempCount = 0;
static int tempIndex = 0;
static vector<int> tempArray;
static int paramN = 0;
static int paramRow = 0;
static int paramCol = 0;
static bool taskReady = false;
static float scrollFromBottom = 0.0f;
static bool initialized = false;
static bool warned = false;
static bool randSeeded = false;

static vector<MaxStep> maxSteps;
static vector<bool> maxNewFlag;
static int maxStepIdx = 0;
static float maxStepTimer = 0.0f;
static int maxPhase = 0;
static float maxPhaseTimer = 0.0f;
static float maxProgressSmooth = 0.0f;
static int finalMaxVal = 0;
static int finalMaxIdx = 0;
static int gridN = 0;
static int gridRunIdx = 0;
static float gridRunTimer = 0.0f;
static float gridCellDur = 0.2f;

static vector<HanoiStep> hanoiSteps;
static int hanoiStepIdx = 0;
static float hanoiStepTimer = 0.0f;
static float hanoiStepDur = 0.4f;
static int hanoiPhase = 0;
static float hanoiWaveTimer = 0.0f;
static int hanoiWaveIdx = 0;
static float hanoiWaveDur = 0.3f;
static float hanoiProgressSmooth = 0.0f;
static vector<int> hanoiPos;
static int hanoiActiveDisk = 0;

static int knightN = 0;
static int knightStartR = 0;
static int knightStartC = 0;
static vector<KnightCell> knightTourPath;
static int knightPhase = 0;
static int knightWalkIdx = 0;
static float knightWalkTimer = 0.0f;
static float knightWalkDur = 0.25f;
static int knightNumberedCount = 0;
static float knightFlashTimer = 0.0f;
static float knightFlashDur = 0.25f;
static float knightProgressSmooth = 0.0f;
static bool knightSkipAnim = false;
static int knightLogCount = 0;

static int queensN = 0;
static vector<QueensStep> queensSteps;
static vector<vector<int>> queensSolutions;
static vector<int> queensCurrent;
static int queensStepIdx = 0;
static float queensStepTimer = 0.0f;
static float queensStepDur = 0.15f;
static int queensPhase = 0;
static float queensProgressSmooth = 0.0f;
static bool queensSkipAnim = false;
static int queensRejectedCount = 0;

static void AskNextParam();

static const Color hanoiColors[HANOI_MAX] = {
	{ 230, 41, 55, 255 },
	{ 255, 165, 0, 255 },
	{ 255, 220, 30, 255 },
	{ 60, 190, 90, 255 },
	{ 60, 160, 220, 255 },
	{ 60, 70, 200, 255 },
	{ 160, 60, 200, 255 }
};

static Color GetHanoiColor(int disk) {
	if (disk < 1) disk = 1;
	if (disk > HANOI_MAX) disk = HANOI_MAX;
	return hanoiColors[disk - 1];
}

static string BoardNotation(int r, int c, int n) {
	string s = "A";
	s[0] = (char)('A' + c);
	s += to_string(n - r);
	return s;
}

static const int knightMoveR[8] = { 2, 1, -1, -2, -2, -1, 1, 2 };
static const int knightMoveC[8] = { 1, 2, 2, 1, -1, -2, -2, -1 };

static vector<int> GenerateRandomList(int n) {
	vector<int> res;
	res.reserve(n);
	for (int i = 0; i < n; i++) res.push_back(rand() % 100 + 1);
	return res;
}

static void AddLog(const string& text, Color color) {
	logs.push_back(LogLine{ text, color });
	if ((int)logs.size() > MAX_LOGS) {
		logs.erase(logs.begin(), logs.begin() + ((int)logs.size() - MAX_LOGS));
		if (!warned) {
			warned = true;
			logs.push_back(LogLine{ u8"Внимание: слишком много операций, отображаются последние сообщения", RED });
		}
	}
}

static void AddLog(const string& text) {
	AddLog(text, LIGHTGRAY);
}

static bool ParseInt(const string& s, int& out) {
	if (s.empty()) return false;
	int i = 0;
	bool neg = false;
	if (s[0] == '-') { neg = true; i = 1; }
	if (i >= (int)s.size()) return false;
	for (; i < (int)s.size(); i++) {
		if (s[i] < '0' || s[i] > '9') return false;
	}
	int val = 0;
	for (int k = (neg ? 1 : 0); k < (int)s.size(); k++) {
		val = val * 10 + (s[k] - '0');
	}
	out = neg ? -val : val;
	return true;
}

static void BuildMaxSteps() {
	maxSteps.clear();
	maxNewFlag.clear();
	maxStepIdx = 0;
	maxStepTimer = 0.0f;
	maxPhase = 0;
	maxPhaseTimer = 0.0f;
	maxProgressSmooth = 0.0f;
	int n = (int)tempArray.size();
	if (n == 0) return;
	gridN = (int)ceil(sqrt((double)n));
	maxNewFlag.push_back(true);
	finalMaxVal = tempArray[0];
	finalMaxIdx = 0;
	if (n <= 1) return;
	int prevMaxVal = tempArray[0];
	int prevMaxIdx = 0;
	for (int i = 1; i < n; i++) {
		MaxStep step;
		step.index = i;
		step.currentVal = tempArray[i];
		step.isNewMax = tempArray[i] > prevMaxVal;
		step.isEqual = tempArray[i] == prevMaxVal;
		step.prevMaxVal = prevMaxVal;
		step.prevMaxIdx = prevMaxIdx;
		if (step.isNewMax) { prevMaxVal = tempArray[i]; prevMaxIdx = i; }
		step.maxVal = prevMaxVal;
		step.maxIdx = prevMaxIdx;
		maxSteps.push_back(step);
		maxNewFlag.push_back(step.isNewMax);
	}
	finalMaxVal = prevMaxVal;
	finalMaxIdx = prevMaxIdx;
}

static void HanoiRec(int n, int from, int to, int via, vector<HanoiStep>& out) {
	if (n == 0) return;
	HanoiRec(n - 1, from, via, to, out);
	HanoiStep st;
	st.disk = n;
	st.from = from;
	st.to = to;
	out.push_back(st);
	HanoiRec(n - 1, via, to, from, out);
}

static void BuildHanoiSteps() {
	hanoiSteps.clear();
	hanoiStepIdx = 0;
	hanoiStepTimer = 0.0f;
	hanoiPhase = 0;
	hanoiWaveTimer = 0.0f;
	hanoiWaveIdx = 0;
	hanoiProgressSmooth = 0.0f;
	hanoiActiveDisk = 0;
	int n = paramN;
	if (n < 1) n = 1;
	if (n > HANOI_MAX) n = HANOI_MAX;
	HanoiRec(n, 0, 2, 1, hanoiSteps);
	hanoiPos.assign(n + 1, 0);
	hanoiStepDur = 15.0f / (float)((int)hanoiSteps.size() > 0 ? (int)hanoiSteps.size() : 1);
	if (hanoiStepDur < 0.15f) hanoiStepDur = 0.15f;
	if (hanoiStepDur > 0.6f) hanoiStepDur = 0.6f;
}

static void QueensRec(int n, int row, vector<int>& colAtRow, vector<bool>& colUsed, vector<bool>& diag1, vector<bool>& diag2, vector<QueensStep>& steps, vector<vector<int>>& solutions) {
	if (row == n) {
		solutions.push_back(colAtRow);
		return;
	}
	for (int c = 0; c < n; c++) {
		if (colUsed[c] || diag1[row + c] || diag2[row - c + n - 1]) {
			steps.push_back({ 2, row, c });
			continue;
		}
		colUsed[c] = true;
		diag1[row + c] = true;
		diag2[row - c + n - 1] = true;
		colAtRow[row] = c;
		steps.push_back({ 0, row, c });
		QueensRec(n, row + 1, colAtRow, colUsed, diag1, diag2, steps, solutions);
		steps.push_back({ 1, row, c });
		colAtRow[row] = -1;
		colUsed[c] = false;
		diag1[row + c] = false;
		diag2[row - c + n - 1] = false;
	}
}

static void StartQueens(int n) {
	queensN = n;
	queensSteps.clear();
	queensSolutions.clear();
	queensCurrent.assign(n, -1);
	queensStepIdx = 0;
	queensStepTimer = 0.0f;
	queensPhase = 0;
	queensProgressSmooth = 0.0f;
	queensSkipAnim = false;
	queensRejectedCount = 0;

	vector<int> colAtRow(n, -1);
	vector<bool> colUsed(n, false);
	vector<bool> diag1(2 * n, false);
	vector<bool> diag2(2 * n, false);
	QueensRec(n, 0, colAtRow, colUsed, diag1, diag2, queensSteps, queensSolutions);

	taskReady = true;
	waitingInput = false;

	AddLog(string(u8"Найдено решений: ") + to_string(queensSolutions.size()), GREEN);
	if (queensSolutions.empty()) {
		AddLog(u8"Для данного N решений нет", RED);
	}
	if (queensSteps.size() > 1500) queensSkipAnim = true;
	if (queensSkipAnim) {
		queensPhase = 1;
		queensStepIdx = (int)queensSteps.size();
		for (auto& st : queensSteps) if (st.type == 2) queensRejectedCount++;
		AddLog(u8"Слишком много шагов поиска (>1500), анимация отключена", LIGHTGRAY);
	}
	queensStepDur = 8.0f / (float)(queensSteps.size() > 0 ? queensSteps.size() : 1);
	if (queensStepDur < 0.03f) queensStepDur = 0.03f;
	if (queensStepDur > 0.3f) queensStepDur = 0.3f;
}

static bool KnightBacktrack(int n, int r, int c, int step, vector<vector<bool>>& vis, vector<KnightCell>& path, int& steps, bool& limitHit) {
	if (steps >= 10000) { limitHit = true; return false; }
	steps++;
	if (steps > 1000) knightSkipAnim = true;
	path.push_back(KnightCell{ r, c });
	vis[r][c] = true;
	if (step == n * n) return true;

	struct Move { int nr; int nc; int deg; };
	Move moves[8];
	int cnt = 0;
	for (int i = 0; i < 8; i++) {
		int nr = r + knightMoveR[i];
		int nc = c + knightMoveC[i];
		if (nr >= 0 && nr < n && nc >= 0 && nc < n && !vis[nr][nc]) {
			int deg = 0;
			for (int k = 0; k < 8; k++) {
				int tr = nr + knightMoveR[k];
				int tc = nc + knightMoveC[k];
				if (tr >= 0 && tr < n && tc >= 0 && tc < n && !vis[tr][tc]) deg++;
			}
			moves[cnt].nr = nr;
			moves[cnt].nc = nc;
			moves[cnt].deg = deg;
			cnt++;
		}
	}
	for (int i = 0; i < cnt; i++) {
		for (int j = i + 1; j < cnt; j++) {
			if (moves[j].deg < moves[i].deg) {
				Move tmp = moves[i];
				moves[i] = moves[j];
				moves[j] = tmp;
			}
		}
	}
	for (int i = 0; i < cnt; i++) {
		if (KnightBacktrack(n, moves[i].nr, moves[i].nc, step + 1, vis, path, steps, limitHit)) return true;
		if (limitHit) {
			vis[r][c] = false;
			path.pop_back();
			return false;
		}
		if (knightLogCount < 1000) {
			AddLog(string(u8"Возврат из ") + BoardNotation(r, c, n), LIGHTGRAY);
			knightLogCount++;
		}
	}
	vis[r][c] = false;
	path.pop_back();
	return false;
}

static void StartKnight(int n, int r, int c) {
	knightN = n;
	knightStartR = r;
	knightStartC = c;
	knightTourPath.clear();
	knightPhase = 0;
	knightWalkIdx = 0;
	knightWalkTimer = 0.0f;
	knightNumberedCount = 0;
	knightFlashTimer = 0.0f;
	knightProgressSmooth = 0.0f;
	knightSkipAnim = false;
	knightLogCount = 0;

	int searchSteps = 0;
	bool limitHit = false;
	vector<vector<bool>> vis(n, vector<bool>(n, false));
	vector<KnightCell> path;
	bool found = KnightBacktrack(n, r, c, 1, vis, path, searchSteps, limitHit);
	if (!found) {
		if (limitHit) {
			AddLog(u8"Решение не найдено за 10000 шагов. Начните ввод заново.", RED);
		}
		else {
			AddLog(u8"Тур коня невозможен для данных параметров. Начните ввод заново.", RED);
		}
		inputStage = 0;
		waitingInput = true;
		taskReady = false;
		AskNextParam();
		return;
	}
	knightTourPath = path;
	taskReady = true;
	waitingInput = false;
	AddLog(string(u8"Старт: ") + BoardNotation(r, c, n), GREEN);
	int total = (int)knightTourPath.size();
	knightWalkDur = 8.0f / (float)(total > 0 ? total : 1);
	if (knightWalkDur < 0.12f) knightWalkDur = 0.12f;
	if (knightWalkDur > 0.4f) knightWalkDur = 0.4f;
	knightFlashDur = 0.25f;
	if (knightSkipAnim) {
		knightPhase = 2;
		knightNumberedCount = total;
		AddLog(u8"Слишком много шагов поиска (>1000), анимация отключена", LIGHTGRAY);
	}
	else {
		AddLog(string(u8"Найден тур из ") + to_string(total) + u8" клеток", GREEN);
	}
}

static void ResetTaskState() {
	if (!randSeeded) { srand((unsigned)time(0)); randSeeded = true; }
	logs.clear();
	warned = false;
	inputBuffer.clear();
	waitingInput = false;
	inputStage = 0;
	tempCount = 0;
	tempIndex = 0;
	tempArray.clear();
	paramN = paramRow = paramCol = 0;
	taskReady = false;
	scrollFromBottom = 0.0f;
	maxSteps.clear();
	maxNewFlag.clear();
	maxStepIdx = 0;
	maxStepTimer = 0.0f;
	maxPhase = 0;
	maxPhaseTimer = 0.0f;
	maxProgressSmooth = 0.0f;
	finalMaxVal = 0;
	finalMaxIdx = 0;
	gridN = 0;
	gridRunIdx = 0;
	gridRunTimer = 0.0f;
	gridCellDur = 0.2f;
	hanoiSteps.clear();
	hanoiStepIdx = 0;
	hanoiStepTimer = 0.0f;
	hanoiStepDur = 0.4f;
	hanoiPhase = 0;
	hanoiWaveTimer = 0.0f;
	hanoiWaveIdx = 0;
	hanoiWaveDur = 0.3f;
	hanoiProgressSmooth = 0.0f;
	hanoiPos.clear();
	hanoiActiveDisk = 0;
	knightN = 0;
	knightStartR = 0;
	knightStartC = 0;
	knightTourPath.clear();
	knightPhase = 0;
	knightWalkIdx = 0;
	knightWalkTimer = 0.0f;
	knightWalkDur = 0.25f;
	knightNumberedCount = 0;
	knightFlashTimer = 0.0f;
	knightFlashDur = 0.25f;
	knightProgressSmooth = 0.0f;
	knightSkipAnim = false;
	knightLogCount = 0;
	queensN = 0;
	queensSteps.clear();
	queensSolutions.clear();
	queensCurrent.clear();
	queensStepIdx = 0;
	queensStepTimer = 0.0f;
	queensStepDur = 0.15f;
	queensPhase = 0;
	queensProgressSmooth = 0.0f;
	queensSkipAnim = false;
	queensRejectedCount = 0;
}

static void StartMaxWithList(const vector<int>& arr, const string& msg) {
	tempArray = arr;
	tempCount = (int)arr.size();
	taskReady = true;
	waitingInput = false;
	AddLog(msg, GREEN);
	BuildMaxSteps();
	AddLog(string(u8"Начальный максимум: ") + to_string(tempArray[0]) + u8" (индекс 0)");
	gridCellDur = 3.0f / (float)tempCount;
	if (gridCellDur > 0.3f) gridCellDur = 0.3f;
	if (gridCellDur < 0.06f) gridCellDur = 0.06f;
}

static void StartHanoi(int n) {
	paramN = n;
	taskReady = true;
	waitingInput = false;
	BuildHanoiSteps();
	AddLog(u8"Начальное положение: все диски на колышке 1", GREEN);
	int total = (int)hanoiSteps.size();
	AddLog(string(u8"Минимальное число ходов: ") + to_string(total));
}

static void AskNextParam() {
	waitingInput = true;
	inputBuffer.clear();
	switch (currentTask) {
	case 1:
		if (inputStage == 0) {
			AddLog(u8"Введите количество элементов (1..50):");
		}
		else {
			string s = string(u8"Введите ") + to_string(tempCount) + u8" элементов через пробел:";
			AddLog(s);
		}
		break;
	case 2:
		AddLog(u8"Введите количество дисков (1..7):");
		break;
	case 3:
		if (inputStage == 0) AddLog(u8"Введите размер доски N (3..8):");
		else if (inputStage == 1) AddLog(u8"Введите начальную строку (0..N-1):");
		else AddLog(u8"Введите начальный столбец (0..N-1):");
		break;
	case 4:
		AddLog(u8"Введите размер доски N (4..8):");
		break;
	}
}

static void OnEnter() {
	if (logs.empty()) return;
	string s = inputBuffer;
	inputBuffer.clear();
	bool isListInput = (currentTask == 1 && inputStage == 1);
	if (!isListInput || s == "test") {
		logs.back().text += " " + s;
	}

	if (s == "test") {
		if (currentTask == 1) {
			if (inputStage == 0) {
				tempCount = 50;
				tempArray = GenerateRandomList(50);
				inputStage = 1;
			}
			else {
				tempArray = GenerateRandomList(tempCount);
			}
			StartMaxWithList(tempArray, string(u8"Режим test: сгенерирован список из ") + to_string(tempArray.size()) + u8" элементов");
			return;
		}
		if (currentTask == 2) {
			AddLog(u8"Режим test: 7 дисков", GREEN);
			StartHanoi(HANOI_MAX);
			return;
		}
		if (currentTask == 3) {
			AddLog(u8"Режим test: доска 8x8, старт A8", GREEN);
			StartKnight(8, 0, 0);
			return;
		}
		if (currentTask == 4) {
			AddLog(u8"Режим test: доска 8x8", GREEN);
			StartQueens(QUEENS_MAX);
			return;
		}
	}

	if (isListInput) {
		vector<int> parsed;
		bool parseOk = true;
		size_t pos = 0;
		while (pos < s.size()) {
			while (pos < s.size() && s[pos] == ' ') pos++;
			if (pos >= s.size()) break;
			size_t end = pos;
			while (end < s.size() && s[end] != ' ') end++;
			string tok = s.substr(pos, end - pos);
			int v;
			if (!ParseInt(tok, v)) { parseOk = false; break; }
			parsed.push_back(v);
			pos = end;
		}
		if (!parseOk || (int)parsed.size() != tempCount) {
			AddLog(u8"Ошибка: введите корректный список из нужного количества чисел", RED);
			AskNextParam();
			return;
		}
		bool rangeOk = true;
		for (int v : parsed) {
			if (v < -1000 || v > 1000) { rangeOk = false; break; }
		}
		if (!rangeOk) {
			AddLog(u8"Ошибка: значение вне допустимого диапазона", RED);
			AskNextParam();
			return;
		}
		StartMaxWithList(parsed, u8"Параметры приняты, запуск визуализации...");
		return;
	}

	int val;
	if (!ParseInt(s, val)) {
		AddLog(u8"Ошибка: введите целое число", RED);
		AskNextParam();
		return;
	}
	bool ok = true;
	switch (currentTask) {
	case 1:
		if (inputStage == 0) {
			if (val < 1 || val > 50) ok = false;
			else { tempCount = val; tempArray.clear(); tempIndex = 0; inputStage = 1; }
		}
		break;
	case 2:
		if (val < 1 || val > HANOI_MAX) ok = false;
		else { StartHanoi(val); return; }
		break;
	case 3:
		if (inputStage == 0) {
			if (val < 3 || val > 8) ok = false;
			else if (val < 5) {
				AddLog(string(u8"Предупреждение: для доски ") + to_string(val) + u8"x" + to_string(val) + u8" тур коня невозможен (N < 5). Введите другой размер.", RED);
				AskNextParam();
				return;
			}
			else { paramN = val; inputStage = 1; }
		}
		else if (inputStage == 1) {
			if (val < 0 || val >= paramN) ok = false;
			else { paramRow = val; inputStage = 2; }
		}
		else {
			if (val < 0 || val >= paramN) ok = false;
			else { paramCol = val; StartKnight(paramN, paramRow, paramCol); return; }
		}
		break;
	case 4:
		if (val < 4 || val > QUEENS_MAX) ok = false;
		else { StartQueens(val); return; }
		break;
	}
	if (!ok) {
		AddLog(u8"Ошибка: значение вне допустимого диапазона", RED);
		AskNextParam();
	}
	else {
		AskNextParam();
	}
}

static Rectangle GetBackBtn(const AppVar& Var) {
	return Rectangle{ 20, (float)(Var.wy - 70), 80, 50 };
}

static Rectangle GetTaskBtn(int idx, const AppVar& Var) {
	int margin = 20;
	int gap = 15;
	int backW = 80;
	int totalW = Var.wx - margin * 2;
	int btnW = (totalW - backW - gap * 4) / 4;
	int x = margin + backW + gap + idx * (btnW + gap);
	return Rectangle{ (float)x, (float)(Var.wy - 70), (float)btnW, 50 };
}

static Rectangle GetVizRect(const AppVar& Var) {
	int margin = 20;
	int top = 65;
	int bottom = Var.wy - 85;
	int totalW = Var.wx - margin * 2;
	int gap = 20;
	int leftW = (int)((totalW - gap) * 0.63f);
	return Rectangle{ (float)margin, (float)top, (float)leftW, (float)(bottom - top) };
}

static Rectangle GetLogRect(const AppVar& Var) {
	Rectangle viz = GetVizRect(Var);
	int gap = 20;
	int x = (int)(viz.x + viz.width + gap);
	int w = Var.wx - 20 - x;
	int top = 65;
	int bottom = Var.wy - 85;
	int inputH = 44;
	int gap2 = 10;
	int logH = (bottom - top) - inputH - gap2;
	return Rectangle{ (float)x, (float)top, (float)w, (float)logH };
}

static Rectangle GetInputRect(const AppVar& Var) {
	Rectangle log = GetLogRect(Var);
	return Rectangle{ log.x, log.y + log.height + 10, log.width, 44 };
}

void UpdateLab2(AppVar& Var) {
	if (!initialized) {
		ResetTaskState();
		currentTask = 0;
		initialized = true;
	}

	bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
	Vector2 mouse = GetMousePosition();

	if (clicked && CheckCollisionPointRec(mouse, GetBackBtn(Var))) {
		Var.currentScreen = 2;
		initialized = false;
		return;
	}

	for (int i = 0; i < 4; i++) {
		if (clicked && CheckCollisionPointRec(mouse, GetTaskBtn(i, Var))) {
			currentTask = i + 1;
			ResetTaskState();
			AskNextParam();
		}
	}

	Rectangle logRect = GetLogRect(Var);
	if (CheckCollisionPointRec(mouse, logRect)) {
		float wheel = GetMouseWheelMove();
		if (wheel != 0) {
			scrollFromBottom += wheel * 3.0f;
			if (scrollFromBottom < 0) scrollFromBottom = 0;
			int visible = (int)((logRect.height - 16) / 20);
			int maxScroll = (int)logs.size() - visible;
			if (maxScroll < 0) maxScroll = 0;
			if (scrollFromBottom > maxScroll) scrollFromBottom = (float)maxScroll;
		}
	}

	if (waitingInput) {
		int ch = GetCharPressed();
		while (ch > 0) {
			if (ch == '-') {
				inputBuffer.push_back((char)ch);
			}
			else if (ch >= '0' && ch <= '9') {
				inputBuffer.push_back((char)ch);
			}
			else if (ch == ' ') {
				if (!inputBuffer.empty() && inputBuffer.back() != ' ')
					inputBuffer.push_back((char)ch);
			}
			else if (ch >= 'a' && ch <= 'z') {
				inputBuffer.push_back((char)ch);
			}
			ch = GetCharPressed();
		}
		if (IsKeyPressed(KEY_BACKSPACE)) {
			if (!inputBuffer.empty()) inputBuffer.pop_back();
		}
		if (IsKeyPressed(KEY_ENTER)) {
			OnEnter();
		}
	}

	if (taskReady && currentTask == 1) {
		int total = (int)maxSteps.size();
		float target = (total == 0) ? 1.0f : (float)maxStepIdx / (float)total;
		maxProgressSmooth = LerpDT(maxProgressSmooth, target, 8.0f, GetFrameTime());

		if (maxPhase == 0) {
			if (total == 0) {
				maxPhaseTimer += GetFrameTime();
				if (maxPhaseTimer >= 1.0f) { maxPhase = 1; maxPhaseTimer = 0.0f; }
			}
			else if (maxStepIdx < total) {
				float dur = maxSteps[maxStepIdx].isNewMax ? 1.2f : (maxSteps[maxStepIdx].isEqual ? 0.9f : 0.6f);
				if (tempArray.size() > 20) dur *= 0.25f;
				maxStepTimer += GetFrameTime();
				if (maxStepTimer >= dur) {
					MaxStep& st = maxSteps[maxStepIdx];
					if (st.isNewMax) {
						AddLog(string(u8"Найден новый максимум: ") + to_string(st.currentVal) + u8" (индекс " + to_string(st.index) + ")", GREEN);
					}
					maxStepIdx++;
					maxStepTimer = 0.0f;
					if (maxStepIdx >= total) { maxPhase = 1; maxPhaseTimer = 0.0f; }
				}
			}
		}
		else if (maxPhase == 1) {
			maxPhaseTimer += GetFrameTime();
			if (maxPhaseTimer >= 0.7f) {
				maxPhase = 2;
				maxPhaseTimer = 0.0f;
				gridRunIdx = 0;
				gridRunTimer = 0.0f;
			}
		}
		else if (maxPhase == 2) {
			maxPhaseTimer += GetFrameTime();
			gridRunTimer += GetFrameTime();
			if (gridRunTimer >= gridCellDur) {
				gridRunTimer = 0.0f;
				if (gridRunIdx < (int)tempArray.size() - 1) gridRunIdx++;
				else {
					maxPhase = 3;
					AddLog(string(u8"Максимум: ") + to_string(finalMaxVal) + u8" (индекс " + to_string(finalMaxIdx) + ")", GREEN);
				}
			}
		}
	}

	if (taskReady && currentTask == 2) {
		int total = (int)hanoiSteps.size();
		float target = (total == 0) ? 1.0f : (float)hanoiStepIdx / (float)total;
		hanoiProgressSmooth = LerpDT(hanoiProgressSmooth, target, 8.0f, GetFrameTime());

		if (hanoiPhase == 0) {
			if (hanoiStepIdx < total) {
				HanoiStep& st = hanoiSteps[hanoiStepIdx];
				hanoiActiveDisk = st.disk;
				hanoiStepTimer += GetFrameTime();
				if (hanoiStepTimer >= hanoiStepDur) {
					hanoiPos[st.disk] = st.to;
					AddLog(string(u8"Диск ") + to_string(st.disk) + u8" -> колышек " + to_string(st.to + 1), GetHanoiColor(st.disk));
					hanoiStepIdx++;
					hanoiStepTimer = 0.0f;
					hanoiActiveDisk = 0;
					if (hanoiStepIdx >= total) {
						hanoiPhase = 1;
						hanoiWaveTimer = 0.0f;
						hanoiWaveIdx = 0;
						AddLog(u8"Готово. Все диски на колышке 3", GREEN);
					}
				}
			}
			else {
				hanoiPhase = 1;
				hanoiWaveTimer = 0.0f;
				hanoiWaveIdx = 0;
			}
		}
		else if (hanoiPhase == 1) {
			hanoiWaveTimer += GetFrameTime();
			if (hanoiWaveTimer >= hanoiWaveDur) {
				hanoiWaveTimer = 0.0f;
				hanoiWaveIdx++;
				if (hanoiWaveIdx >= paramN) hanoiPhase = 2;
			}
		}
	}

	if (taskReady && currentTask == 3) {
		int total = (int)knightTourPath.size();
		float target = 1.0f;
		if (total > 1) {
			if (knightPhase == 0) target = (float)knightWalkIdx / (float)(total - 1);
			else if (knightPhase == 1) target = (float)knightNumberedCount / (float)total;
			else target = 1.0f;
		}
		knightProgressSmooth = LerpDT(knightProgressSmooth, target, 8.0f, GetFrameTime());

		if (knightPhase == 0) {
			knightWalkTimer += GetFrameTime();
			if (knightWalkTimer >= knightWalkDur) {
				knightWalkTimer = 0.0f;
				if (knightWalkIdx < total - 1) {
					knightWalkIdx++;
					KnightCell kc = knightTourPath[knightWalkIdx];
					AddLog(string(u8"Ход: ") + BoardNotation(kc.r, kc.c, knightN), LIGHTGRAY);
				}
				else {
					knightPhase = 1;
					knightNumberedCount = 0;
					knightFlashTimer = 0.0f;
					AddLog(u8"Конь завершил обход. Расстановка номеров...", GREEN);
				}
			}
		}
		else if (knightPhase == 1) {
			knightFlashTimer += GetFrameTime();
			if (knightFlashTimer >= knightFlashDur) {
				knightFlashTimer = 0.0f;
				knightNumberedCount++;
				if (knightNumberedCount >= total) {
					knightPhase = 2;
					AddLog(u8"Готово", GREEN);
				}
			}
		}
	}

	if (taskReady && currentTask == 4) {
		int total = (int)queensSteps.size();
		float target = (total == 0) ? 1.0f : (float)queensStepIdx / (float)total;
		queensProgressSmooth = LerpDT(queensProgressSmooth, target, 8.0f, GetFrameTime());

		if (queensPhase == 0 && !queensSkipAnim) {
			if (queensStepIdx < total) {
				queensStepTimer += GetFrameTime();
				if (queensStepTimer >= queensStepDur) {
					queensStepTimer = 0.0f;
					QueensStep& st = queensSteps[queensStepIdx];
					if (st.type == 0) {
						queensCurrent[st.row] = st.col;
						AddLog(string(u8"Ставим ферзя: ") + BoardNotation(st.row, st.col, queensN), LIGHTGRAY);
					}
					else if (st.type == 1) {
						queensCurrent[st.row] = -1;
						AddLog(string(u8"Возврат из ") + BoardNotation(st.row, st.col, queensN), LIGHTGRAY);
					}
					else {
						AddLog(string(u8"Проверка ") + BoardNotation(st.row, st.col, queensN) + u8" - бьёт", Color{ 170, 80, 80, 255 });
						queensRejectedCount++;
					}
					queensStepIdx++;
					if (queensStepIdx >= total) {
						queensPhase = 1;
					}
				}
			}
			else {
				queensPhase = 1;
			}
		}
	}
}

static void DrawMaxGrid(Rectangle viz, const Font& font) {
	int n = (int)tempArray.size();
	int N = gridN;
	if (N <= 0 || n == 0) return;

	float pad = 20.0f;
	float topReserve = 55.0f;
	float bottomReserve = 40.0f;
	float availW = viz.width - pad * 2;
	float availH = viz.height - topReserve - bottomReserve;
	float cellSize = availW / N;
	if (availH / N < cellSize) cellSize = availH / N;
	float gridW = cellSize * N;
	float gridH = cellSize * N;
	float gx = viz.x + (viz.width - gridW) / 2.0f;
	float gy = viz.y + topReserve + (availH - gridH) / 2.0f;

	string title = string(u8"Таблица ") + to_string(N) + "x" + to_string(N);
	DrawTextEx(font, title.c_str(), Vector2{ viz.x + 15, viz.y + 15 }, 18, 1, WHITE);

	int scannedUpTo = (maxPhase == 3) ? (n - 1) : gridRunIdx;

	for (int i = 0; i < N * N; i++) {
		int r = i / N;
		int c = i % N;
		float x = gx + c * cellSize;
		float y = gy + r * cellSize;
		Rectangle cell = { x, y, cellSize, cellSize };

		if (i >= n) {
			DrawRectangleLinesEx(cell, 1, GRAY);
			DrawLine((int)(x + cellSize * 0.25f), (int)(y + cellSize * 0.25f), (int)(x + cellSize * 0.75f), (int)(y + cellSize * 0.75f), GRAY);
			DrawLine((int)(x + cellSize * 0.75f), (int)(y + cellSize * 0.25f), (int)(x + cellSize * 0.25f), (int)(y + cellSize * 0.75f), GRAY);
			continue;
		}

		bool isPassed = (i <= scannedUpTo);
		bool isNew = maxNewFlag[i];
		bool isFinal = (maxPhase == 3 && i == finalMaxIdx);

		Color fill = { 55, 55, 60, 255 };
		Color border = WHITE;
		if (isPassed) {
			if (isFinal) {
				fill = { 30, 130, 50, 255 };
				border = GREEN;
			}
			else if (isNew) {
				fill = { 170, 150, 30, 255 };
				border = YELLOW;
			}
			else {
				fill = { 130, 40, 40, 255 };
				border = RED;
			}
		}

		DrawRectangleRec(cell, fill);
		DrawRectangleLinesEx(cell, 1, border);

		string num = to_string(tempArray[i]);
		float fsz = cellSize * 0.42f;
		if (fsz > 26.0f) fsz = 26.0f;
		if (fsz < 12.0f) fsz = 12.0f;
		Vector2 ns = MeasureTextEx(font, num.c_str(), fsz, 1);
		DrawTextEx(font, num.c_str(), Vector2{ x + (cellSize - ns.x) / 2.0f, y + (cellSize - ns.y) / 2.0f }, fsz, 1, WHITE);

		if (maxPhase == 2 && i == gridRunIdx) {
			DrawRectangleLinesEx(cell, 3, BLUE);
		}
	}

	if (maxPhase == 3) {
		string res = string(u8"Максимум: ") + to_string(finalMaxVal) + u8" (индекс " + to_string(finalMaxIdx) + ")";
		Vector2 rs = MeasureTextEx(font, res.c_str(), 20, 1);
		DrawTextEx(font, res.c_str(), Vector2{ viz.x + (viz.width - rs.x) / 2.0f, viz.y + viz.height - 34.0f }, 20, 1, GREEN);
	}
}

static void DrawMaxViz(Rectangle viz, const Font& font) {
	if (!taskReady) {
		string s = string(u8"Задание ") + to_string(currentTask) + u8": введите параметры";
		DrawTextEx(font, s.c_str(), Vector2{ viz.x + 15, viz.y + 15 }, 20, 1, WHITE);
		return;
	}

	int n = (int)tempArray.size();
	if (n == 0) return;

	if (maxPhase == 0) {
		int total = (int)maxSteps.size();
		int passed = 0, left = 0;
		int curIdx = 0, curVal = tempArray[0], rightVal = tempArray[0];
		bool isNewMax = false;
		bool isEqual = false;
		if (total == 0) {
			curIdx = 0; curVal = tempArray[0]; rightVal = tempArray[0];
		}
		else if (maxStepIdx < total) {
			MaxStep& st = maxSteps[maxStepIdx];
			curIdx = st.index;
			curVal = st.currentVal;
			rightVal = st.maxVal;
			isNewMax = st.isNewMax;
			isEqual = st.isEqual;
			passed = maxStepIdx;
			left = total - maxStepIdx;
		}
		else {
			MaxStep& st = maxSteps.back();
			curIdx = st.maxIdx;
			curVal = st.maxVal;
			rightVal = st.maxVal;
			passed = total;
			left = 0;
		}

		int stepNum = (maxStepIdx < total) ? maxStepIdx + 1 : total;
		string title = (total == 0) ? string(u8"Единственный элемент") : (string(u8"Шаг ") + to_string(stepNum) + u8" / " + to_string(total));
		DrawTextEx(font, title.c_str(), Vector2{ viz.x + 15, viz.y + 15 }, 18, 1, WHITE);
		string counts = string(u8"Пройдено: ") + to_string(passed) + u8"   Осталось: " + to_string(left);
		DrawTextEx(font, counts.c_str(), Vector2{ viz.x + 15, viz.y + 40 }, 16, 1, LIGHTGRAY);

		float cx = viz.x + viz.width / 2.0f;
		float cy = viz.y + viz.height / 2.0f;

		if (total == 0) {
			int sq = 100;
			Rectangle only = { cx - sq / 2.0f, cy - sq / 2.0f, (float)sq, (float)sq };
			string lbl = u8"Индекс 0";
			Vector2 ls = MeasureTextEx(font, lbl.c_str(), 16, 1);
			DrawTextEx(font, lbl.c_str(), Vector2{ only.x + (sq - ls.x) / 2, only.y - 24 }, 16, 1, WHITE);
			DrawRectangleLinesEx(only, 3, WHITE);
			string vstr = to_string(tempArray[0]);
			Vector2 vs = MeasureTextEx(font, vstr.c_str(), 32, 1);
			DrawTextEx(font, vstr.c_str(), Vector2{ only.x + (sq - vs.x) / 2, only.y + (sq - vs.y) / 2 }, 32, 1, WHITE);
		}
		else {
			int sq = 90;
			int gapMid = 60;
			Rectangle leftSq = { cx - gapMid / 2.0f - sq, cy - sq / 2.0f, (float)sq, (float)sq };
			Rectangle rightSq = { cx + gapMid / 2.0f, cy - sq / 2.0f, (float)sq, (float)sq };

			float pulse = 0.5f + 0.5f * sinf((float)GetTime() * 9.0f);
			Color pulseRed = { 255, (unsigned char)(50 + pulse * 140), (unsigned char)(50 + pulse * 140), 255 };
			Color pulseYellow = { 255, (unsigned char)(190 + pulse * 65), (unsigned char)(20 + pulse * 60), 255 };
			float pulseThick = 3.0f + pulse * 3.0f;

			Color borderColor = GREEN;
			float thick = 3.0f;
			if (isNewMax) {
				borderColor = pulseRed;
				thick = pulseThick;
			}
			else if (isEqual) {
				borderColor = pulseYellow;
				thick = pulseThick;
			}

			string leftLabel = string(u8"Индекс ") + to_string(curIdx);
			string rightLabel = u8"Максимум";
			Vector2 lls = MeasureTextEx(font, leftLabel.c_str(), 16, 1);
			DrawTextEx(font, leftLabel.c_str(), Vector2{ leftSq.x + (sq - lls.x) / 2, leftSq.y - 24 }, 16, 1, WHITE);
			Vector2 rls = MeasureTextEx(font, rightLabel.c_str(), 16, 1);
			DrawTextEx(font, rightLabel.c_str(), Vector2{ rightSq.x + (sq - rls.x) / 2, rightSq.y - 24 }, 16, 1, WHITE);

			const char* sign = isNewMax ? ">" : (isEqual ? "=" : "<");
			Vector2 lts = MeasureTextEx(font, sign, 36, 1);
			DrawTextEx(font, sign, Vector2{ cx - lts.x / 2, cy - lts.y / 2 }, 36, 1, WHITE);

			if (isNewMax) {
				DrawRectangleRec(rightSq, Color{ 30, 130, 50, 255 });
			}
			else if (isEqual) {
				DrawRectangleRec(rightSq, Color{ 130, 110, 20, 255 });
			}
			DrawRectangleLinesEx(leftSq, thick, borderColor);
			DrawRectangleLinesEx(rightSq, thick, borderColor);

			string leftValStr = to_string(curVal);
			string rightValStr = to_string(rightVal);
			Vector2 lvs = MeasureTextEx(font, leftValStr.c_str(), 32, 1);
			DrawTextEx(font, leftValStr.c_str(), Vector2{ leftSq.x + (sq - lvs.x) / 2, leftSq.y + (sq - lvs.y) / 2 }, 32, 1, WHITE);
			Vector2 rvs = MeasureTextEx(font, rightValStr.c_str(), 32, 1);
			DrawTextEx(font, rightValStr.c_str(), Vector2{ rightSq.x + (sq - rvs.x) / 2, rightSq.y + (sq - rvs.y) / 2 }, 32, 1, WHITE);
		}

		int pbW = (int)viz.width - 40;
		int pbH = 8;
		int pbX = (int)viz.x + 20;
		int pbY = (int)(viz.y + viz.height - 30);
		DrawRectangle(pbX, pbY, pbW, pbH, Color{ 60, 60, 60, 255 });
		DrawRectangle(pbX, pbY, (int)(pbW * maxProgressSmooth), pbH, GREEN);
	}
	else if (maxPhase == 1) {
		float t = maxPhaseTimer / 0.7f;
		if (t > 1.0f) t = 1.0f;
		float alpha = sinf(t * PI);
		if (alpha < 0) alpha = 0;
		unsigned char a = (unsigned char)(alpha * 255);
		DrawRectangle((int)viz.x + 2, (int)viz.y + 2, (int)viz.width - 4, (int)viz.height - 4, Color{ 255, 255, 255, a });
	}
	else {
		DrawMaxGrid(viz, font);
	}
}

static void DrawHanoiViz(Rectangle viz, const Font& font) {
	if (!taskReady) {
		string s = string(u8"Задание ") + to_string(currentTask) + u8": введите параметры";
		DrawTextEx(font, s.c_str(), Vector2{ viz.x + 15, viz.y + 15 }, 20, 1, WHITE);
		return;
	}
	int n = paramN;
	if (n < 1) return;

	int total = (int)hanoiSteps.size();
	string title = string(u8"Ход ") + to_string(hanoiStepIdx) + u8" / " + to_string(total);
	DrawTextEx(font, title.c_str(), Vector2{ viz.x + 15, viz.y + 15 }, 18, 1, WHITE);

	float standX1 = viz.x + 40.0f;
	float standX2 = viz.x + viz.width - 40.0f;
	float standY = viz.y + viz.height - 75.0f;
	float standThick = 10.0f;
	float pegThick = 5.0f;
	float pegTopY = viz.y + 90.0f;
	float diskH = 24.0f;
	float diskGap = 2.0f;
	float pegXs[3];
	for (int i = 0; i < 3; i++) {
		pegXs[i] = standX1 + (standX2 - standX1) * (i + 0.5f) / 3.0f;
	}

	for (int i = 0; i < 3; i++) {
		DrawRectangle((int)(pegXs[i] - pegThick / 2.0f), (int)pegTopY, (int)pegThick, (int)(standY - pegTopY), GRAY);
		string lbl = to_string(i + 1);
		Vector2 ls = MeasureTextEx(font, lbl.c_str(), 18, 1);
		DrawTextEx(font, lbl.c_str(), Vector2{ pegXs[i] - ls.x / 2.0f, standY + 12.0f }, 18, 1, WHITE);
	}
	DrawRectangle((int)standX1, (int)(standY), (int)(standX2 - standX1), (int)standThick, GRAY);

	float maxDiskW = 170.0f;
	float minDiskW = 40.0f;
	float diskWStep = (n > 1) ? (maxDiskW - minDiskW) / (float)(n - 1) : 0.0f;

	int layer[3] = { 0, 0, 0 };
	for (int disk = n; disk >= 1; disk--) {
		int col = (disk < (int)hanoiPos.size()) ? hanoiPos[disk] : 0;
		if (col < 0) col = 0;
		if (col > 2) col = 2;
		int l = layer[col];
		float w = minDiskW + (disk - 1) * diskWStep;
		float x = pegXs[col] - w / 2.0f;
		float y = standY - (l + 1) * (diskH + diskGap);

		bool isActive = (hanoiPhase == 0 && hanoiActiveDisk == disk);
		bool isWave = false;
		if (hanoiPhase == 1 && hanoiWaveIdx < n) {
			int waveDisk = n - hanoiWaveIdx;
			if (disk == waveDisk) isWave = true;
		}

		Color fill = GetHanoiColor(disk);
		if (isWave) fill = GREEN;

		Rectangle drect = { x, y, w, diskH };
		DrawRectangleRec(drect, fill);
		Color outline = isActive ? BLUE : BLACK;
		DrawRectangleLinesEx(drect, 1.0f, outline);

		string ds = to_string(disk);
		Vector2 dsz = MeasureTextEx(font, ds.c_str(), 14, 1);
		DrawTextEx(font, ds.c_str(), Vector2{ x + (w - dsz.x) / 2.0f, y + (diskH - dsz.y) / 2.0f }, 14, 1, WHITE);

		layer[col]++;
	}

	int pbW = (int)viz.width - 40;
	int pbH = 8;
	int pbX = (int)viz.x + 20;
	int pbY = (int)(viz.y + viz.height - 25);
	DrawRectangle(pbX, pbY, pbW, pbH, Color{ 60, 60, 60, 255 });
	DrawRectangle(pbX, pbY, (int)(pbW * hanoiProgressSmooth), pbH, GREEN);

	string counts = string(u8"Перемещений: ") + to_string(hanoiStepIdx) + u8" / " + to_string(total);
	DrawTextEx(font, counts.c_str(), Vector2{ viz.x + 15, viz.y + 40 }, 16, 1, LIGHTGRAY);

	if (hanoiPhase == 2) {
		string res = u8"Готово";
		Vector2 rs = MeasureTextEx(font, res.c_str(), 20, 1);
		DrawTextEx(font, res.c_str(), Vector2{ viz.x + viz.width - rs.x - 15.0f, viz.y + 15.0f }, 20, 1, GREEN);
	}
}

static void DrawKnightViz(Rectangle viz, const Font& font) {
	if (!taskReady) {
		string s = string(u8"Задание ") + to_string(currentTask) + u8": введите параметры";
		DrawTextEx(font, s.c_str(), Vector2{ viz.x + 15, viz.y + 15 }, 20, 1, WHITE);
		return;
	}
	int n = knightN;
	if (n < 1) return;
	int total = (int)knightTourPath.size();

	static Texture2D knightTex = { 0 };
	static bool knightTexTried = false;
	static bool knightTexLoaded = false;
	if (!knightTexTried) {
		knightTexTried = true;
		if (FileExists("knight.png")) {
			knightTex = LoadTexture("knight.png");
			knightTexLoaded = (knightTex.id != 0);
		}
	}

	float side = viz.width - 40.0f;
	if (viz.height - 100.0f < side) side = viz.height - 100.0f;
	float bx = viz.x + (viz.width - side) / 2.0f;
	float by = viz.y + 50.0f + (viz.height - 80.0f - side) / 2.0f;
	Rectangle backing = { bx, by, side, side };
	DrawRectangleRec(backing, Color{ 80, 80, 90, 255 });
	DrawRectangleLinesEx(backing, 2, WHITE);

	float margin = 26.0f;
	float boardSize = side - 2.0f * margin;
	float cell = boardSize / (float)n;
	float ox = bx + margin;
	float oy = by + margin;

	for (int c = 0; c < n; c++) {
		char lbl[2] = { (char)('A' + c), 0 };
		Vector2 ts = MeasureTextEx(font, lbl, 16, 1);
		float tx = ox + c * cell + (cell - ts.x) / 2.0f;
		DrawTextEx(font, lbl, Vector2{ tx, by + 5.0f }, 16, 1, WHITE);
		DrawTextEx(font, lbl, Vector2{ tx, oy + boardSize + 5.0f }, 16, 1, WHITE);
	}
	for (int r = 0; r < n; r++) {
		string lbl = to_string(n - r);
		Vector2 ts = MeasureTextEx(font, lbl.c_str(), 16, 1);
		float ty = oy + r * cell + (cell - ts.y) / 2.0f;
		DrawTextEx(font, lbl.c_str(), Vector2{ bx + 5.0f, ty }, 16, 1, WHITE);
		DrawTextEx(font, lbl.c_str(), Vector2{ ox + boardSize + 5.0f, ty }, 16, 1, WHITE);
	}

	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			Rectangle cr = { ox + c * cell, oy + r * cell, cell, cell };
			bool light = ((r + c) % 2 == 0);
			Color fill = light ? Color{ 235, 235, 235, 255 } : Color{ 50, 50, 50, 255 };
			DrawRectangleRec(cr, fill);
			DrawRectangleLinesEx(cr, 1.0f, Color{ 20, 20, 20, 255 });
		}
	}

	if (knightPhase == 0) {
		KnightCell kc = knightTourPath[knightWalkIdx];
		Rectangle kr = { ox + kc.c * cell, oy + kc.r * cell, cell, cell };
		if (knightTexLoaded) {
			Rectangle src = { 0, 0, (float)knightTex.width, (float)knightTex.height };
			Rectangle dst = { kr.x + 2, kr.y + 2, kr.width - 4, kr.height - 4 };
			DrawTexturePro(knightTex, src, dst, Vector2{ 0, 0 }, 0.0f, WHITE);
		}
		else {
			DrawRectangleRec(kr, BLUE);
			Vector2 ks = MeasureTextEx(font, u8"К", 24, 1);
			DrawTextEx(font, u8"К", Vector2{ kr.x + (kr.width - ks.x) / 2, kr.y + (kr.height - ks.y) / 2 }, 24, 1, WHITE);
		}
	}
	else {
		int numbered = knightNumberedCount;
		if (knightPhase == 1 && knightNumberedCount < total) {
			KnightCell fc = knightTourPath[knightNumberedCount];
			Rectangle fr = { ox + fc.c * cell, oy + fc.r * cell, cell, cell };
			DrawRectangleRec(fr, Color{ 100, 220, 100, 255 });
		}
		for (int i = 0; i < numbered && i < total; i++) {
			KnightCell kc = knightTourPath[i];
			Rectangle kr = { ox + kc.c * cell, oy + kc.r * cell, cell, cell };
			bool light = ((kc.r + kc.c) % 2 == 0);
			Color fill = light ? Color{ 235, 235, 235, 255 } : Color{ 50, 50, 50, 255 };
			DrawRectangleRec(kr, fill);
			DrawRectangleLinesEx(kr, 1.0f, Color{ 20, 20, 20, 255 });
			string num = to_string(i + 1);
			float fsz = cell * 0.45f;
			if (fsz > 22.0f) fsz = 22.0f;
			if (fsz < 12.0f) fsz = 12.0f;
			Vector2 ns = MeasureTextEx(font, num.c_str(), fsz, 1);
			Color tc = light ? BLACK : WHITE;
			DrawTextEx(font, num.c_str(), Vector2{ kr.x + (kr.width - ns.x) / 2, kr.y + (kr.height - ns.y) / 2 }, fsz, 1, tc);
		}
	}

	string title = string(u8"Ход ") + to_string(knightPhase == 0 ? knightWalkIdx + 1 : total) + u8" / " + to_string(total);
	DrawTextEx(font, title.c_str(), Vector2{ viz.x + 15, viz.y + 15 }, 18, 1, WHITE);

	int curIdx = (knightPhase == 0) ? knightWalkIdx : (total - 1);
	if (knightPhase == 0) {
		string cur = string(u8"Текущая клетка: ") + BoardNotation(knightTourPath[curIdx].r, knightTourPath[curIdx].c, n);
		DrawTextEx(font, cur.c_str(), Vector2{ viz.x + 15, viz.y + 40 }, 16, 1, LIGHTGRAY);
	}

	int pbW = (int)viz.width - 40;
	int pbH = 8;
	int pbX = (int)viz.x + 20;
	int pbY = (int)(viz.y + viz.height - 25);
	DrawRectangle(pbX, pbY, pbW, pbH, Color{ 60, 60, 60, 255 });
	DrawRectangle(pbX, pbY, (int)(pbW * knightProgressSmooth), pbH, GREEN);

	if (knightPhase == 2) {
		string res = u8"Готово";
		Vector2 rs = MeasureTextEx(font, res.c_str(), 20, 1);
		DrawTextEx(font, res.c_str(), Vector2{ viz.x + viz.width - rs.x - 15.0f, viz.y + 15.0f }, 20, 1, GREEN);
	}
}

static void DrawQueensViz(Rectangle viz, const Font& font) {
	if (!taskReady) {
		string s = string(u8"Задание ") + to_string(currentTask) + u8": введите параметры";
		DrawTextEx(font, s.c_str(), Vector2{ viz.x + 15, viz.y + 15 }, 20, 1, WHITE);
		return;
	}
	int n = queensN;
	if (n < 1) return;
	int total = (int)queensSteps.size();

	static Texture2D queenTex = { 0 };
	static bool queenTexTried = false;
	static bool queenTexLoaded = false;
	if (!queenTexTried) {
		queenTexTried = true;
		if (FileExists("queen.png")) {
			queenTex = LoadTexture("queen.png");
			queenTexLoaded = (queenTex.id != 0);
		}
	}

	float side = viz.width - 40.0f;
	if (viz.height - 100.0f < side) side = viz.height - 100.0f;
	float bx = viz.x + (viz.width - side) / 2.0f;
	float by = viz.y + 50.0f + (viz.height - 80.0f - side) / 2.0f;
	Rectangle backing = { bx, by, side, side };
	DrawRectangleRec(backing, Color{ 80, 80, 90, 255 });
	DrawRectangleLinesEx(backing, 2, WHITE);

	float margin = 26.0f;
	float boardSize = side - 2.0f * margin;
	float cell = boardSize / (float)n;
	float ox = bx + margin;
	float oy = by + margin;

	for (int c = 0; c < n; c++) {
		char lbl[2] = { (char)('A' + c), 0 };
		Vector2 ts = MeasureTextEx(font, lbl, 16, 1);
		float tx = ox + c * cell + (cell - ts.x) / 2.0f;
		DrawTextEx(font, lbl, Vector2{ tx, by + 5.0f }, 16, 1, WHITE);
		DrawTextEx(font, lbl, Vector2{ tx, oy + boardSize + 5.0f }, 16, 1, WHITE);
	}
	for (int r = 0; r < n; r++) {
		string lbl = to_string(n - r);
		Vector2 ts = MeasureTextEx(font, lbl.c_str(), 16, 1);
		float ty = oy + r * cell + (cell - ts.y) / 2.0f;
		DrawTextEx(font, lbl.c_str(), Vector2{ bx + 5.0f, ty }, 16, 1, WHITE);
		DrawTextEx(font, lbl.c_str(), Vector2{ ox + boardSize + 5.0f, ty }, 16, 1, WHITE);
	}

	for (int r = 0; r < n; r++) {
		for (int c = 0; c < n; c++) {
			Rectangle cr = { ox + c * cell, oy + r * cell, cell, cell };
			bool light = ((r + c) % 2 == 0);
			Color fill = light ? Color{ 235, 235, 235, 255 } : Color{ 50, 50, 50, 255 };
			DrawRectangleRec(cr, fill);
			DrawRectangleLinesEx(cr, 1.0f, Color{ 20, 20, 20, 255 });
		}
	}

	if (queensPhase == 0) {
		int candRow = -1, candCol = -1;
		if (!queensSkipAnim && queensStepIdx < (int)queensSteps.size()) {
			QueensStep& cst = queensSteps[queensStepIdx];
			if (cst.type == 2) {
				candRow = cst.row;
				candCol = cst.col;
			}
		}
		float pulse = 0.5f + 0.5f * sinf((float)GetTime() * 9.0f);
		Color pulseRed = { 255, (unsigned char)(50 + pulse * 140), (unsigned char)(50 + pulse * 140), 255 };
		float pulseThick = 2.5f + pulse * 2.5f;

		for (int r = 0; r < n; r++) {
			int c = queensCurrent[r];
			if (c < 0) continue;
			Rectangle cr = { ox + c * cell, oy + r * cell, cell, cell };
			if (queenTexLoaded) {
				Rectangle src = { 0, 0, (float)queenTex.width, (float)queenTex.height };
				Rectangle dst = { cr.x + 2, cr.y + 2, cr.width - 4, cr.height - 4 };
				DrawTexturePro(queenTex, src, dst, Vector2{ 0, 0 }, 0.0f, WHITE);
			}
			else {
				DrawRectangleRec(cr, Color{ 50, 70, 180, 255 });
				Vector2 ks = MeasureTextEx(font, u8"Ф", 24, 1);
				DrawTextEx(font, u8"Ф", Vector2{ cr.x + (cr.width - ks.x) / 2, cr.y + (cr.height - ks.y) / 2 }, 24, 1, WHITE);
			}
			if (candRow >= 0) {
				bool attacks = (c == candCol) || (abs(r - candRow) == abs(c - candCol));
				if (attacks) {
					DrawRectangleLinesEx(cr, pulseThick, pulseRed);
				}
			}
		}

		if (candRow >= 0) {
			Rectangle cand = { ox + candCol * cell, oy + candRow * cell, cell, cell };
			DrawRectangleRec(cand, Color{ 200, 40, 40, 90 });
			DrawRectangleLinesEx(cand, pulseThick, pulseRed);
			Vector2 ks = MeasureTextEx(font, u8"Ф", 24, 1);
			DrawTextEx(font, u8"Ф", Vector2{ cand.x + (cand.width - ks.x) / 2, cand.y + (cand.height - ks.y) / 2 }, 24, 1, Color{ 255, 200, 200, 220 });
			Vector2 candCenter = { cand.x + cell / 2.0f, cand.y + cell / 2.0f };
			for (int r = 0; r < n; r++) {
				int c = queensCurrent[r];
				if (c < 0) continue;
				bool attacks = (c == candCol) || (abs(r - candRow) == abs(c - candCol));
				if (attacks) {
					Vector2 qc = { ox + c * cell + cell / 2.0f, oy + r * cell + cell / 2.0f };
					DrawLineEx(candCenter, qc, 2.5f, Color{ 255, 70, 70, 200 });
				}
			}
		}
	}
	else {
		if (!queensSolutions.empty()) {
			vector<int>& sol = queensSolutions.back();
			for (int r = 0; r < n; r++) {
				int c = sol[r];
				if (c < 0 || c >= n) continue;
				Rectangle cr = { ox + c * cell, oy + r * cell, cell, cell };
				if (queenTexLoaded) {
					Rectangle src = { 0, 0, (float)queenTex.width, (float)queenTex.height };
					Rectangle dst = { cr.x + 2, cr.y + 2, cr.width - 4, cr.height - 4 };
					DrawTexturePro(queenTex, src, dst, Vector2{ 0, 0 }, 0.0f, WHITE);
				}
				else {
					DrawRectangleRec(cr, Color{ 30, 130, 50, 255 });
					Vector2 ks = MeasureTextEx(font, u8"Ф", 24, 1);
					DrawTextEx(font, u8"Ф", Vector2{ cr.x + (cr.width - ks.x) / 2, cr.y + (cr.height - ks.y) / 2 }, 24, 1, WHITE);
				}
			}
		}
	}

	string title = string(u8"Решений: ") + to_string(queensSolutions.size());
	if (queensPhase == 0 && !queensSkipAnim && total > 0) {
		title += u8"   Ход: " + to_string(queensStepIdx) + u8"/" + to_string(total);
		title += u8"   Бьёт: " + to_string(queensRejectedCount);
	}
	if (queensSkipAnim) title += u8" (анимация отключена)";
	DrawTextEx(font, title.c_str(), Vector2{ viz.x + 15, viz.y + 15 }, 18, 1, WHITE);

	if (queensPhase == 1) {
		string res = u8"Готово";
		Vector2 rs = MeasureTextEx(font, res.c_str(), 20, 1);
		DrawTextEx(font, res.c_str(), Vector2{ viz.x + viz.width - rs.x - 15.0f, viz.y + 15.0f }, 20, 1, GREEN);
	}

	int pbW = (int)viz.width - 40;
	int pbH = 8;
	int pbX = (int)viz.x + 20;
	int pbY = (int)(viz.y + viz.height - 25);
	DrawRectangle(pbX, pbY, pbW, pbH, Color{ 60, 60, 60, 255 });
	DrawRectangle(pbX, pbY, (int)(pbW * queensProgressSmooth), pbH, GREEN);
}

void DrawLab2(AppVar& Var, const Font& mainFont) {
	if (!initialized) return;

	Color frameColor = Var.darkMode ? WHITE : GRAY;

	const char* title = u8"Рекурсивные методы";
	Vector2 tsize = MeasureTextEx(mainFont, title, 30, 1);
	DrawTextEx(mainFont, title, Vector2{ (Var.wx - tsize.x) / 2, 15 }, 30, 1, Var.maincolor);

	Rectangle backBtn = GetBackBtn(Var);
	DrawRectangleRec(backBtn, CheckCollisionPointRec(GetMousePosition(), backBtn) ? GREEN : DARKGREEN);
	DrawRectangleLinesEx(backBtn, 2, Var.maincolor);
	Vector2 btsize = MeasureTextEx(mainFont, u8"Назад", 18, 1);
	DrawTextEx(mainFont, u8"Назад", Vector2{ backBtn.x + (backBtn.width - btsize.x) / 2, backBtn.y + (backBtn.height - btsize.y) / 2 }, 18, 1, Var.maincolor);

	const char* taskNames[4] = {
		u8"Поиск максимума", u8"Ханойские башни", u8"Ход коня", u8"Расстановка ферзей"
	};
	for (int i = 0; i < 4; i++) {
		Rectangle btn = GetTaskBtn(i, Var);
		DrawRectangleRec(btn, CheckCollisionPointRec(GetMousePosition(), btn) ? GREEN : DARKGREEN);
		DrawRectangleLinesEx(btn, 2, Var.maincolor);
		Vector2 ts = MeasureTextEx(mainFont, taskNames[i], 18, 1);
		DrawTextEx(mainFont, taskNames[i], Vector2{ btn.x + (btn.width - ts.x) / 2, btn.y + (btn.height - ts.y) / 2 }, 18, 1, Var.maincolor);
	}

	Rectangle viz = GetVizRect(Var);
	DrawRectangleRec(viz, DARKGRAY);
	DrawRectangleLinesEx(viz, 2, frameColor);

	if (currentTask == 0) {
		const char* hint = u8"Выберите задание";
		Vector2 hs = MeasureTextEx(mainFont, hint, 24, 1);
		DrawTextEx(mainFont, hint, Vector2{ viz.x + (viz.width - hs.x) / 2, viz.y + (viz.height - hs.y) / 2 }, 24, 1, WHITE);
	}
	else if (currentTask == 1) {
		DrawMaxViz(viz, mainFont);
	}
	else if (currentTask == 2) {
		DrawHanoiViz(viz, mainFont);
	}
	else if (currentTask == 3) {
		DrawKnightViz(viz, mainFont);
	}
	else if (currentTask == 4) {
		DrawQueensViz(viz, mainFont);
	}
	else if (taskReady) {
		string s = string(u8"Задание ") + to_string(currentTask) + u8": визуализация будет добавлена позже";
		DrawTextEx(mainFont, s.c_str(), Vector2{ viz.x + 15, viz.y + 15 }, 20, 1, WHITE);
	}
	else {
		string s = string(u8"Задание ") + to_string(currentTask) + u8": введите параметры";
		DrawTextEx(mainFont, s.c_str(), Vector2{ viz.x + 15, viz.y + 15 }, 20, 1, WHITE);
	}

	Rectangle logRect = GetLogRect(Var);
	DrawRectangleRec(logRect, BLACK);
	DrawRectangleLinesEx(logRect, 2, frameColor);

	BeginScissorMode((int)logRect.x + 2, (int)logRect.y + 2, (int)logRect.width - 4, (int)logRect.height - 4);
	int lineH = 20;
	int pad = 8;
	int visible = (int)((logRect.height - pad * 2) / lineH);
	if (visible < 1) visible = 1;
	int totalLogs = (int)logs.size();
	int start = totalLogs - visible - (int)scrollFromBottom;
	if (start > totalLogs - visible) start = totalLogs - visible;
	if (start < 0) start = 0;
	float ly = logRect.y + pad;
	for (int i = start; i < totalLogs && i < start + visible; i++) {
		DrawTextEx(mainFont, logs[i].text.c_str(), Vector2{ logRect.x + pad, ly }, 16, 1, logs[i].color);
		ly += lineH;
	}
	EndScissorMode();

	Rectangle inputRect = GetInputRect(Var);
	DrawRectangleRec(inputRect, BLACK);
	DrawRectangleLinesEx(inputRect, 2, frameColor);

	BeginScissorMode((int)inputRect.x + 2, (int)inputRect.y + 2, (int)inputRect.width - 4, (int)inputRect.height - 4);
	string inText = inputBuffer;
	if (waitingInput) {
		if (((int)((float)GetTime() * 2.0f)) % 2 == 0) inText += "_";
	}
	float maxW = inputRect.width - 20;
	while (inText.size() > 1 && MeasureTextEx(mainFont, inText.c_str(), 18, 1).x > maxW) {
		inText.erase(0, 1);
	}
	Vector2 its = MeasureTextEx(mainFont, inText.c_str(), 18, 1);
	DrawTextEx(mainFont, inText.c_str(), Vector2{ inputRect.x + 10, inputRect.y + (inputRect.height - its.y) / 2 }, 18, 1, WHITE);
	EndScissorMode();
}