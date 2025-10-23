#include "cprocessing.h"
#include "utils.h"
#include "game.h"
CP_Font myFont;

void Main_Menu_Init(void)
{
	myFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
}

void Main_Menu_Update(void)
{
	// set the background
	CP_Graphics_ClearBackground(CP_Color_Create(50, 50, 50, 255));
	// draw the rectangle with colors and add the outline
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Settings_Fill(CP_Color_Create(153, 175, 215, 255));
	CP_Graphics_DrawRect(800.0f, 250.0f, 300.0f, 200.0f);
	CP_Settings_NoFill();
	CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
	CP_Settings_StrokeWeight(3.0f);
	CP_Settings_Fill(CP_Color_Create(153, 175, 215, 255));
	CP_Graphics_DrawRect(800.0f, 650.0f, 300.0f, 200.0f);
	CP_Settings_NoFill();
	CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
	CP_Settings_StrokeWeight(3.0f);

	// draw the font
	CP_Font_Set(myFont); // set the font
	CP_Settings_TextSize(130);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawText("Play", 690.0f, 285.0f);
	CP_Font_DrawText("Exit", 705.0f, 685.0f);

	if (CP_Input_MouseClicked()) {
		float mouseX = CP_Input_GetMouseX();
		float mouseY = CP_Input_GetMouseY();

		if (IsAreaClicked(800.0f, 250.0f, 300.0f, 200.0f, mouseX, mouseY)) {
			CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
		}

		if (IsAreaClicked(800.0f, 650.0f, 300.0f, 200.0f, mouseX, mouseY)) {
			CP_Engine_Terminate();
		}
	}
}

void Main_Menu_Exit(void)
{
	CP_Font_Free(myFont);
}