#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
#include "game.h"
#include "stdlib.h"
CP_Font myFont;
//int hintNo = 2;

void Death_Init(void)
{
	myFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
	//hintNo = rand() % 5;
}

void Death_Update(void)
{
	CP_Settings_NoStroke();
	CP_Settings_Fill(CP_Color_Create(165, 42, 42, 5));
	CP_Graphics_DrawRect(0, 0, 1600, 900);

	CP_Font_Set(myFont);
	CP_Settings_TextSize(130);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawText("Player has died!", 480.0f, 280.0f);

	CP_Settings_Fill(CP_Color_Create(32, 140, 36,255));
	CP_Graphics_DrawRectAdvanced(400.0f, 400.0f, 300.0f, 150.0f, 0.0f, 80.0f);
	CP_Settings_Fill(CP_Color_Create(165, 42, 42, 255));
	CP_Graphics_DrawRectAdvanced(880.0f, 400.0f, 300.0f, 150.0f, 0.0f, 80.0f);

	CP_Settings_TextSize(100);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawText("Retry", 475.0f, 500.0f);
	CP_Font_DrawText("Exit", 975.0f, 500.0f);

	//IN GAME TIPS
	//CP_Settings_TextSize(60);
	//switch (hintNo) {
	//case 0: CP_Font_DrawText("Don't get surrounded! Keep moving and create space", 300.0f, 700.0f);
	//	break;
	//case 1: CP_Font_DrawText("Collect powerups strategically, don't risk your life for distant ones", 170.0f, 700.0f);
	//	break;
	//case 2: CP_Font_DrawText("Prioritize enemies that are cutting off your escape route", 330.0f, 700.0f);
	//	break;
	//case 3: CP_Font_DrawText("Circle around groups rather than running through them", 330.0f, 700.0f);
	//	break;
	//case 4: CP_Font_DrawText("Enemies will only come from the top or bottom, so plan wisely", 320.0f, 700.0f);
	//	break;
	//case 5: CP_Font_DrawText("Use the whole map, don't let yourself get cornered", 350.0f, 700.0f);
	//}

	if (CP_Input_MouseClicked()) {
		float mouseX = CP_Input_GetMouseX();
		float mouseY = CP_Input_GetMouseY();

		if (IsAreaClicked(475.0f, 500.0f, 300.0f, 150.0f, mouseX, mouseY)) {
			CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
		}

		if (IsAreaClicked(975.0f, 500.0f, 300.0f, 150.0f, mouseX, mouseY)) {
			CP_Engine_Terminate(); 
		}
	}
}

void Death_Exit(void)
{
	CP_Font_Free(myFont);
}