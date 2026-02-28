#pragma once
#include "AppState.h"

struct UIContext {
	int mxPos;
	int myPos;
};

void UI_Init(UIContext& ui);
void UI_Draw(const UIContext& ui, AppState state);
void UI_PassiveMouseMove(UIContext& ui, int mx, int my);
void UI_Mouse(UIContext& ui, AppState& state, int button, int mstate, int mx, int my);
void UI_Keyboard(UIContext& ui, AppState& state, unsigned char key);
void UI_GoToMenu(AppState& state);

//Shop/About/Instruction extra pages
void UI_DrawShopHome(const UIContext& ui);
void UI_DrawShopChar(const UIContext& ui);
void UI_DrawShopBg(const UIContext& ui);
void UI_DrawAbout(const UIContext& ui);
void UI_DrawInstruction(const UIContext& ui);

//Shop select
void UI_HandleCharClick(int mx, int my);
void UI_HandleBgClick(int mx, int my);