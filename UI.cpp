#define _CRT_SECURE_NO_WARNINGS
#include "UI.h"
#include "Assets.h"
#include <stdio.h>

// NOTE: Unity build: iGraphics.h will be included in main.cpp before this file is included.

// main.cpp এ এটা global থাকবে:
extern AssetPack gAssets;

static bool inBox(int mx, int my, int x1, int y1, int x2, int y2){
	return (mx >= x1 && mx <= x2 && my >= y1 && my <= y2);
}

void UI_Init(UIContext& ui){
	ui.mxPos = 0;
	ui.myPos = 0;
}

void UI_GoToMenu(AppState& state){
	if (state == HOME) state = MENU1;
}

// ---------- SAFE BMP DRAW ----------
static void safeShowBMP2(int x, int y, const char* path){
	FILE* fp = fopen(path, "rb");
	if (fp){
		fclose(fp);
		iShowBMP2(x, y, (char*)path, 0);
		return;
	}

	// fallback: show error text instead of crashing
	iSetColor(255, 0, 0);
	iText(20, 20, (char*)"IMAGE NOT FOUND:", GLUT_BITMAP_HELVETICA_18);
	iText(20, 50, (char*)path, GLUT_BITMAP_HELVETICA_18);

	iSetColor(255, 255, 0);
	iText(20, 80, (char*)"Put images in: Debug\\image\\", GLUT_BITMAP_HELVETICA_18);
}

// pages (main)
static void drawHomePage(){ safeShowBMP2(0, 0, "image\\homepage.bmp"); }
static void drawMenuPage(){ safeShowBMP2(0, 0, "image\\menu.bmp"); }
static void drawPlayMenuPage(){ safeShowBMP2(0, 0, "image\\playmenu.bmp"); }

// SHOP home page image
static void drawShopHomePage(){
	safeShowBMP2(0, 0, "image\\shop.bmp");
	iSetColor(255, 255, 0);
	iText(20, 20, (char*)"ESC: Back", GLUT_BITMAP_HELVETICA_18);
}

// ABOUT
static void drawAboutPage(){
	safeShowBMP2(0, 0, "image\\aboutus.bmp");
	iSetColor(255, 255, 0);
	iText(20, 20, (char*)"ESC: Back", GLUT_BITMAP_HELVETICA_18);
}

// INSTRUCTION (Training)
static void drawInstructionPage(){
	safeShowBMP2(0, 0, "image\\Instruction.bmp");
	iSetColor(255, 255, 0);
	iText(20, 20, (char*)"ESC: Back", GLUT_BITMAP_HELVETICA_18);
}

// SHOP CHAR page
static void drawShopCharPage(){
	safeShowBMP2(0, 0, "image\\characterBg.bmp");

	const int cardW = 400, cardH = 225;
	const int gapX = 40, gapY = 30;
	const int startX = 80;
	const int startY = 320;

	for (int i = 0; i < AssetPack::CHAR_COUNT; i++){
		int col = i % 2;
		int row = i / 2;

		int x = startX + col * (cardW + gapX);
		int y = startY - row * (cardH + gapY);

		safeShowBMP2(x, y, gAssets.charThumb[i]);

		iSetColor(255, 255, 255);
		iRectangle(x, y, cardW, cardH);

		if (i == gAssets.selectedChar){
			iSetColor(0, 255, 0);
			iRectangle(x - 4, y - 4, cardW + 8, cardH + 8);
			iText(x + 10, y + cardH + 6, (char*)"SELECTED", GLUT_BITMAP_HELVETICA_18);
		}
	}

	iSetColor(255, 255, 0);
	iText(20, 20, (char*)"ESC: Back", GLUT_BITMAP_HELVETICA_18);
}

// SHOP BG page
static void drawShopBgPage(){
	safeShowBMP2(0, 0, "image\\characterBg.bmp");

	const int cardW = 400, cardH = 225;
	const int gapX = 40, gapY = 30;
	const int startX = 80;
	const int startY = 320;

	for (int i = 0; i < AssetPack::BG_COUNT; i++){
		int col = i % 2;
		int row = i / 2;

		int x = startX + col * (cardW + gapX);
		int y = startY - row * (cardH + gapY);

		safeShowBMP2(x, y, gAssets.bgThumb[i]);

		iSetColor(255, 255, 255);
		iRectangle(x, y, cardW, cardH);

		if (i == gAssets.selectedBg){
			iSetColor(0, 255, 0);
			iRectangle(x - 4, y - 4, cardW + 8, cardH + 8);
			iText(x + 10, y + cardH + 6, (char*)"SELECTED", GLUT_BITMAP_HELVETICA_18);
		}
	}

	iSetColor(255, 255, 0);
	iText(20, 20, (char*)"ESC: Back", GLUT_BITMAP_HELVETICA_18);
}

void UI_Draw(const UIContext& ui, AppState state){
	if (state == HOME) drawHomePage();
	else if (state == MENU1) drawMenuPage();
	else if (state == PLAYMENU) drawPlayMenuPage();

	// NOTE: তোমার AppState.h এ SHOP/ABOUT আছে, তাই SHOP কে shop-home ধরলাম
	else if (state == SHOP) drawShopHomePage();
	else if (state == ABOUT) drawAboutPage();

	// NEW STATES: SHOP_CHAR / SHOP_BG / INSTRUCTION
	else if (state == SHOP_CHAR) drawShopCharPage();
	else if (state == SHOP_BG) drawShopBgPage();
	else if (state == INSTRUCTION) drawInstructionPage();

	// debug mouse
	char str[64];
	sprintf(str, "mx=%d my=%d", ui.mxPos, ui.myPos);
	iSetColor(255, 255, 0);
	//iText(10, 10, str, GLUT_BITMAP_HELVETICA_18);
}

void UI_PassiveMouseMove(UIContext& ui, int mx, int my){
	ui.mxPos = mx;
	ui.myPos = my;
}

void UI_Keyboard(UIContext& ui, AppState& state, unsigned char key){
	(void)ui;

	if (key == 27){ // ESC
		// shop subpages -> shop home
		if (state == SHOP_BG || state == SHOP_CHAR) state = SHOP;

		// instruction -> playmenu
		else if (state == INSTRUCTION) state = PLAYMENU;

		// normal backs
		else if (state == PLAYMENU || state == SHOP || state == ABOUT) state = MENU1;
		else if (state == MENU1) state = HOME;
	}
}

static void handleCharClick(int mx, int my){
	const int cardW = 400, cardH = 225;
	const int gapX = 40, gapY = 30;
	const int startX = 80;
	const int startY = 320;

	for (int i = 0; i < AssetPack::CHAR_COUNT; i++){
		int col = i % 2;
		int row = i / 2;

		int x1 = startX + col * (cardW + gapX);
		int y1 = startY - row * (cardH + gapY);
		int x2 = x1 + cardW;
		int y2 = y1 + cardH;

		if (inBox(mx, my, x1, y1, x2, y2)){
			if (gAssets.charUnlocked[i]){
				gAssets.selectedChar = i;
			}
			return;
		}
	}
}

static void handleBgClick(int mx, int my){
	const int cardW = 400, cardH = 225;
	const int gapX = 40, gapY = 30;
	const int startX = 80;
	const int startY = 320;

	for (int i = 0; i < AssetPack::BG_COUNT; i++){
		int col = i % 2;
		int row = i / 2;

		int x1 = startX + col * (cardW + gapX);
		int y1 = startY - row * (cardH + gapY);
		int x2 = x1 + cardW;
		int y2 = y1 + cardH;

		if (inBox(mx, my, x1, y1, x2, y2)){
			if (gAssets.bgUnlocked[i]){
				gAssets.selectedBg = i;
				// চাইলে fight bg index এ sync করতে পারো:
				gAssets.bgIndex = gAssets.selectedBg;
			}
			return;
		}
	}
}

void UI_Mouse(UIContext& ui, AppState& state, int button, int mstate, int mx, int my){
	(void)ui;
	if (button != GLUT_LEFT_BUTTON || mstate != GLUT_DOWN) return;

	if (state == MENU1){
		int px1 = 363, py1 = 159, px2 = 637, py2 = 208; // Play
		int sx1 = 363, sy1 = 83, sx2 = 637, sy2 = 132; // Shop
		int ax1 = 363, ay1 = 13, ax2 = 637, ay2 = 59;  // About

		if (inBox(mx, my, px1, py1, px2, py2)) state = PLAYMENU;
		else if (inBox(mx, my, sx1, sy1, sx2, sy2)) state = SHOP;
		else if (inBox(mx, my, ax1, ay1, ax2, ay2)) state = ABOUT;
	}
	else if (state == PLAYMENU){
		// top option -> 1v1
		int o1x1 = 363, o1y1 = 145, o1x2 = 636, o1y2 = 213;

		// story -> back for now
		int stx1 = 363, sty1 = 93, stx2 = 637, sty2 = 145;

		// training -> instruction
		int trx1 = 363, try1 = 31, trx2 = 637, try2 = 78;

		if (inBox(mx, my, o1x1, o1y1, o1x2, o1y2)) state = STATE_SELECT_1V1;
		else if (inBox(mx, my, stx1, sty1, stx2, sty2)) state = MENU1;
		else if (inBox(mx, my, trx1, try1, trx2, try2)) state = INSTRUCTION;
	}
	else if (state == SHOP){
		// Shop page has 2 big cards: left = char, right = bg
		// (তুমি যে coordinates দিছিলা: 60..470 and 470..940)
		if (inBox(mx, my, 60, 96, 470, 456)) state = SHOP_CHAR;
		else if (inBox(mx, my, 470, 96, 940, 456)) state = SHOP_BG;
		else state = MENU1; // click outside -> back (optional)
	}
	else if (state == SHOP_BG){
		handleBgClick(mx, my);
	}
	else if (state == SHOP_CHAR){
		handleCharClick(mx, my);
	}
	else if (state == ABOUT){
		state = MENU1; // click anywhere -> back (same as your old behavior)
	}
}