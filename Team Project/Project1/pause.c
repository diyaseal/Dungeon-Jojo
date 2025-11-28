//Joraye Chan
#include "cprocessing.h"
#include "game.h"
#include "mainmenu.h"
#include "axe.h"

CP_Font myFont;
CP_Sound Select;

typedef struct {
	const char* text;
	float x, y, w, h;
} Button;

Button pauseButtons[4];

static int Is_Mouse_Over_Button(Button b, float mouseX, float mouseY)
{
	return (mouseX > b.x - b.w / 2 &&
		mouseX < b.x + b.w / 2 &&
		mouseY > b.y - b.h / 2 &&
		mouseY < b.y + b.h / 2);
}

static void Draw_Pixel_Box(float x, float y, float w, float h)
{
	float cornerSize = 16.0f;
	float borderThickness = 16.0f;

	CP_Color dark_brown = CP_Color_Create(158, 114, 70, 255);
	CP_Color light_brown = CP_Color_Create(184, 148, 110, 255);

	// Draw outer border with pixelated rounded corners
	CP_Settings_Fill(light_brown);
	CP_Settings_NoStroke();
	CP_Settings_RectMode(CP_POSITION_CENTER);

	// Main border rectangles
	CP_Graphics_DrawRect(x, y, w, h - cornerSize * 2);
	CP_Graphics_DrawRect(x, y, w - cornerSize * 2, h);

	// Draw inner rectangle with pixelated rounded corners
	CP_Settings_Fill(dark_brown);

	// Main inner rectangles
	CP_Graphics_DrawRect(x, y, w - borderThickness * 2, h - cornerSize * 2 - borderThickness * 2);
	CP_Graphics_DrawRect(x, y, w - cornerSize * 2 - borderThickness * 2, h - borderThickness * 2);
}

void Pause_Init(void)
{
	myFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
	Select = CP_Sound_Load("Assets/Audio/Select.wav");

	CP_Font_Set(myFont);
	CP_Settings_TextSize(80.0f);

	float startY = CP_System_GetWindowHeight() / 2.5f;
	float columnGap = 160.0f;
	float rowGap = 110.0f;

	// Title (centered at top)
	pauseButtons[0] = (Button){ "Back to Game", 800.0f, 320.0f, 700.0f, 90.0f };
	pauseButtons[1] = (Button){ "Restart Level", 800.0f, 440.0f, 700.0f, 90.0f };
	pauseButtons[2] = (Button){ "Change Weapon", 800.0f, 560.0f, 700.0f, 90.0f };
	pauseButtons[3] = (Button){ "Quit", 800.0f, 680.0f, 700.0f, 90.0f };
}

static void Draw_Button(Button b, int isHovered)
{
	CP_Color dark_brown = CP_Color_Create(162, 96, 45, 255);
	CP_Color light_brown = CP_Color_Create(215, 155, 99, 255);
	CP_Color hover_dark_brown = CP_Color_Create(182, 116, 65, 255);  // Lighter dark brown for hover
	CP_Color hover_light_brown = CP_Color_Create(235, 175, 119, 255); // Lighter light brown for hover
	CP_Color textColor = CP_Color_Create(255, 255, 255, 255);

	float cornerSize = 8.0f; // Size of pixel corners
	float borderThickness = 8.0f;

	// Change colors based on hover state
	CP_Color current_dark_brown = isHovered ? hover_dark_brown : dark_brown;
	CP_Color current_light_brown = isHovered ? hover_light_brown : light_brown;

	// Draw outer border with pixelated rounded corners
	CP_Settings_Fill(current_light_brown);
	CP_Settings_NoStroke();
	CP_Settings_RectMode(CP_POSITION_CENTER);

	// Main border rectangle
	CP_Graphics_DrawRect(b.x, b.y, b.w, b.h - cornerSize * 2);
	CP_Graphics_DrawRect(b.x, b.y, b.w - cornerSize * 2, b.h);

	// Draw inner rectangle with pixelated rounded corners
	CP_Settings_Fill(current_dark_brown);

	// Main inner rectangle
	CP_Graphics_DrawRect(b.x, b.y, b.w - borderThickness * 2, b.h - cornerSize * 2 - borderThickness * 2);
	CP_Graphics_DrawRect(b.x, b.y, b.w - cornerSize * 2 - borderThickness * 2, b.h - borderThickness * 2);

	// Draw text
	CP_Settings_Fill(textColor);
	CP_Settings_TextSize(80.0f);
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
	CP_Font_DrawText(b.text, b.x, b.y);
}

void Pause_Update(void)
{
	float centerX = CP_System_GetWindowWidth() / 2.0f;
	float centerY = CP_System_GetWindowHeight() / 2.0f;
	Draw_Pixel_Box(centerX, centerY, 1000.0f, 650.0f);

	// drawing the word
	CP_Font_Set(myFont); //shouldresetgame = 0, if click no
	CP_Settings_TextSize(120);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawText("PAUSED", 800.0f, 200.0f);

	float mouseX = CP_Input_GetMouseX();
	float mouseY = CP_Input_GetMouseY();

	// --- Draw all buttons with hover state ---
	CP_Settings_TextSize(50.0f);
	for (int i = 0; i < 4; i++)
	{
		int isHovered = Is_Mouse_Over_Button(pauseButtons[i], mouseX, mouseY);
		Draw_Button(pauseButtons[i], isHovered);
	}

	// --- Mouse interaction ---
	if (CP_Input_MouseClicked())
	{
		for (int i = 0; i < 4; i++)
		{
			if (Is_Mouse_Over_Button(pauseButtons[i], mouseX, mouseY))
			{
				CP_Sound_Play(Select);
				if (i == 0) {
					shouldResetGame = 0;
					CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
				}
				else if (i == 1) {
					shouldResetGame = 1;
					CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
				}
				else if (i == 2) {
					CP_Engine_SetNextGameState(Axe_Init, Axe_Update, Axe_Exit);
				}
				else if (i == 3) {
					CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
				}
			}
		}
	}

	if (CP_Input_KeyTriggered(KEY_ESCAPE)) {
		shouldResetGame = 0;
		CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
	}
}

void Pause_Exit(void)
{
	CP_Font_Free(myFont);
}