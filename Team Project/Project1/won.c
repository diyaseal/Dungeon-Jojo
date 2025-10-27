#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
#include "game.h"
CP_Font myFont;

<<<<<<< Updated upstream:Team Project/Project1/won.c
void Won_Init(void)
=======


void Death_Init(void)
>>>>>>> Stashed changes:TeamProject/Project1/death.c
{
	myFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
}

void Won_Update(void)
{
	CP_Settings_NoStroke();
	CP_Settings_Fill(CP_Color_Create(95, 133, 117, 5));
	CP_Graphics_DrawRect(0, 0, 1600, 900);

	CP_Font_Set(myFont);
	CP_Settings_TextSize(130);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawText("Congratulations!", 480.0f, 280.0f);
	CP_Settings_TextSize(110);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawText("You have won!", 550.0f, 400.0f);

	CP_Settings_Fill(CP_Color_Create(32, 140, 36,255));
	CP_Graphics_DrawRectAdvanced(400.0f, 500.0f, 300.0f, 150.0f, 0.0f, 80.0f);
	CP_Settings_Fill(CP_Color_Create(165, 42, 42, 255));
	CP_Graphics_DrawRectAdvanced(880.0f, 500.0f, 300.0f, 150.0f, 0.0f, 80.0f);

	CP_Font_Set(myFont);
	CP_Settings_TextSize(100);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawText("Replay", 455.0f, 600.0f);
	CP_Font_DrawText("Exit", 975.0f, 600.0f);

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

void Won_Exit(void)
{
	CP_Font_Free(myFont);
}