#include "cprocessing.h"
#include "game.h"
#include "mainmenu.h"

CP_Font myFont;
CP_Sound Select;

typedef struct {
	const char* text;
	float x, y, w, h;
	CP_Color defaultColor;
	CP_Color hoverColor;
} Button;

Button buttons[2];

static int Is_Mouse_Over_Button(Button b, float mouseX, float mouseY)
{
	return (mouseX > b.x - b.w / 2 &&
		mouseX < b.x + b.w / 2 &&
		mouseY > b.y - b.h / 2 &&
		mouseY < b.y + b.h / 2);
}

void Pause_Init(void)
{
	myFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
	Select = CP_Sound_Load("Assets/Audio/Select.wav");

	buttons[0] = (Button){ "Yes", 650.0f, 550.0f, 260.0f, 70.0f };
	buttons[1] = (Button){ "No", 950.0f, 550.0f, 260.0f, 70.0f };
}

static void Draw_Menu_Button(Button b, int isHovered)
{
	CP_Color brown = CP_Color_Create(215, 155, 99, 255);
	CP_Color white = CP_Color_Create(255, 255, 255, 255);
	CP_Color black = CP_Color_Create(0, 0, 0, 255);

	// Change colors based on hover state
	CP_Color bgColor = isHovered ? white : brown;
	CP_Color textColor = isHovered ? black : white;

	CP_Settings_Stroke(bgColor);
	CP_Settings_Fill(bgColor);
	CP_Settings_RectMode(CP_POSITION_CENTER);
	CP_Graphics_DrawRectAdvanced(b.x, b.y, b.w, b.h, 0.0f, 40.0f);

	CP_Settings_Fill(textColor);
	CP_Settings_TextSize(60.0f);
	CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
	CP_Font_DrawText(b.text, b.x, b.y);
}

void Pause_Update(void)
{
	// drawing the box
	CP_Settings_NoStroke();
	CP_Settings_Fill(CP_Color_Create(136, 79, 0, 255));
	CP_Graphics_DrawRectAdvanced(800.0f, 480.0f, 800.0f, 300.0f, 0.0f, 65.0f);

	// drawing the word
	CP_Font_Set(myFont);
	CP_Settings_TextSize(60);
	CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
	CP_Font_DrawText("Are you sure you want to", 800.0f, 400.0f);
	CP_Font_DrawText("return to main menu?", 800.0f, 450.0f);

	float crossCenterX = 1150.0f;
	float crossCenterY = 380.0f;
	float size = 15.0f;

	CP_Settings_Stroke(CP_Color_Create(255, 255, 255, 255));
	CP_Settings_StrokeWeight(10.0f);

	CP_Graphics_DrawLine(crossCenterX - size, crossCenterY - size,
		crossCenterX + size, crossCenterY + size);
	CP_Graphics_DrawLine(crossCenterX + size, crossCenterY - size,
		crossCenterX - size, crossCenterY + size);

	float mouseX = CP_Input_GetMouseX();
	float mouseY = CP_Input_GetMouseY();

	CP_Settings_TextSize(50.0f);
	for (int i = 0; i < 2; i++)
	{
		int isHovered = Is_Mouse_Over_Button(buttons[i], mouseX, mouseY);
		Draw_Menu_Button(buttons[i], isHovered);
	}

	if (CP_Input_MouseClicked())
	{
		for (int i = 0; i < 2; i++)
		{
			if (Is_Mouse_Over_Button(buttons[i], mouseX, mouseY))
			{
				CP_Sound_Play(Select);
				if (i == 0) {
					CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
				}
				else if (i == 1) {
					shouldResetGame = 0;
					CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
				}
			}
		}
	}
}

void Pause_Exit(void)
{
	CP_Font_Free(myFont);
}