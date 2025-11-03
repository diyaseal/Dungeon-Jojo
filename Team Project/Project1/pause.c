#include "cprocessing.h"
#include "game.h"

CP_Font myFont;

void Pause_Init(void) 
{
	myFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
}

void Pause_Update(void) 
{
	// drawing the box
	CP_Settings_NoStroke();
	CP_Settings_Fill(CP_Color_Create(136, 79, 0, 255));
	CP_Graphics_DrawRectAdvanced(800.0f, 480.0f, 800.0f, 300.0f, 0.0f, 70.0f);

	// drawing the word
	CP_Font_Set(myFont);
	CP_Settings_TextSize(65);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawText("Are you sure you want to quit?", 750.0f, 400.0f);
}

void Pause_Exit(void) 
{

}