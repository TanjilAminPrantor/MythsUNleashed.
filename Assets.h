#pragma once
#include <windows.h>

struct AssetPack {
	bool loaded;

	unsigned int texP1;
	unsigned int texP2;

	// Bkgrounds
	static const int BG_COUNT = 4;
	const char* bgFiles[BG_COUNT];       
	unsigned int texBG[BG_COUNT];        
	int bgIndex;                         

	//ShopBackground
	char bgThumb[BG_COUNT][60];           
	char bgFull[BG_COUNT][60];           
	bool bgUnlocked[BG_COUNT];

	//Characters
	static const int CHAR_COUNT = 4;
	char charThumb[CHAR_COUNT][60];
	char charFull[CHAR_COUNT][60];
	bool charUnlocked[CHAR_COUNT];

	int selectedBg;                     
	int selectedChar;                    

	//Paths
	char exeDir[MAX_PATH];
	char p1PathUsed[MAX_PATH];
	char p2PathUsed[MAX_PATH];
	char bgPathUsed[BG_COUNT][MAX_PATH];
};

// init/load
void Assets_Init(AssetPack& A);
void Assets_LoadOnce(AssetPack& A);

// OpenGL texture draw
void DrawTexture(int x, int y, int w, int h, unsigned int tex, bool flipY, bool mirrorX);