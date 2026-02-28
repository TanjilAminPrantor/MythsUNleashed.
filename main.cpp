#define _CRT_SECURE_NO_WARNINGS
#include "iGraphics.h"

#include "AppState.h"
#include "UI.h"
#include "Assets.h"
#include "Fight1v1.h"

static AppState gState = HOME;
static UIContext gUI;

AssetPack gAssets;

static Fight1v1 gFight;

static bool isUIState(AppState s){
	return (s == HOME || s == MENU1 || s == PLAYMENU ||
		s == SHOP || s == ABOUT ||
		s == SHOP_CHAR || s == SHOP_BG || s == INSTRUCTION);
}

static bool isFightState(AppState s){
	return (s == STATE_SELECT_1V1 || s == STATE_FIGHT_1V1);
}

void fixedUpdate(){
	Assets_LoadOnce(gAssets);

	AppState next = gState;
	Fight1v1_Update(gFight, gAssets, gState, next);
	gState = next;
}

static void goToMenuTimer(){
	UI_GoToMenu(gState);
}

void iDraw(){
	iClear();

	if (isUIState(gState)){
		UI_Draw(gUI, gState);
		return;
	}

	if (isFightState(gState)){
		Fight1v1_Draw(gFight, gAssets, gState);
		return;
	}
}

void iPassiveMouseMove(int mx, int my){
	UI_PassiveMouseMove(gUI, mx, my);
}

void iMouseMove(int mx, int my){
	(void)mx; (void)my;
}

void iMouse(int button, int state, int mx, int my){
	if (!isUIState(gState)) return;

	AppState before = gState;
	UI_Mouse(gUI, gState, button, state, mx, my);

	
	if (before != STATE_SELECT_1V1 && gState == STATE_SELECT_1V1){
		Fight1v1_OnEnterSelect(gFight);
	}
}

void iKeyboard(unsigned char key){
	//ESC in fight
	if (key == 27){
		if (isFightState(gState)){
			gState = MENU1;
			return;
		}
	}

	if (isUIState(gState)){
		UI_Keyboard(gUI, gState, key);
	}
}

void iSpecialKeyboard(unsigned char key){
	(void)key;
}

int main(){
	UI_Init(gUI);
	Assets_Init(gAssets);
	Fight1v1_Init(gFight);

	iSetTimer(20, fixedUpdate);
	iSetTimer(3000, goToMenuTimer);

	iInitialize(1000, 600, (char*)"MythsUNleashed");
	iStart();
	return 0;
}

//UNITY BUILD(these 3 are excluded from build, but compiled here)
#include "UI.cpp"
#include "Assets.cpp"
#include "Fight1v1.cpp"