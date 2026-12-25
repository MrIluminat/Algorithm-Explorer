#pragma once
#include "raylib.h"
struct AppVar {
	int currentScreen = 0;
	//Utilities
	float Timer = 0.0f;
	//Opening
	float OpeningDur = 2.0f;
	int ProgressBarFill = 0;
	Color LogoCol = { 255,255,255,0};
	// Launcher
	//bool runLauncher = true;
	Color lbkgcolor, lmaincolor;
	int wlx = 500;
	int wly = 500;
	int ResInd = 0;
	int FPSLimInd = 0;
	int darkModeInd = 0;
	int FPSModeInd = 0;
	// Main
	// Menu
	float WarningTimer = 1.0f;
	Vector2 MousePos;
	//bool runProgramm = false;
	Color bkgcolor = BLACK;
	Color maincolor = WHITE;
	int wx = 1280;
	int wy = 720;
	int targetFPS = 60;
	bool darkMode = true;
	//Debug
	bool debugMode = false;
	bool showCoords = false;
	bool showGrid = false;
	bool showFPS = false;
	//Console
	bool ShowConsole = false;

};
