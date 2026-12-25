#pragma once
#include "raylib.h"
struct AppVar {
	int currentScreen = 0;
	//Opening
	float OpeningTimer = 0.0f;
	int ProgressBarFill = 1;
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
	//bool runProgramm = false;
	Color bkgcolor = BLACK;
	Color maincolor = WHITE;
	int wx = 1280;
	int wy = 720;
	int targetFPS = 60;
	bool darkMode = true;
	bool debugMode = false;
	bool showCoords = false;
	bool showGrid = false;
	bool showFPS = false;

};
