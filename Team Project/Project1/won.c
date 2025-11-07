#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
#include "game.h"
#include "stdlib.h"

CP_Font myFont;
static float centerX;
static float startY;


typedef struct {
    const char* text;
    float x, y, w, h;
    CP_Color defaultColor;
    CP_Color hoverColor;
} Button;

Button buttons[2];

CP_Sound Select, Win;

static int Is_Mouse_Over_Button(Button b, float mouseX, float mouseY)
{
    return (mouseX > b.x - b.w / 2 &&
        mouseX < b.x + b.w / 2 &&
        mouseY > b.y - b.h / 2 &&
        mouseY < b.y + b.h / 2);
}

void Won_Init(void)
{
    myFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
    Select = CP_Sound_Load("Assets/Audio/Select.wav");
    Win = CP_Sound_Load("Assets/Audio/victory.wav");
    CP_Sound_Play(Win);

    centerX = CP_System_GetWindowWidth() / 2.0f;
    startY = CP_System_GetWindowHeight() / 2.0f + 30.0f;
    float gap = 130.0f;

    buttons[0] = (Button){ "Replay", centerX, startY, 380.0f, 90.0f,
                          CP_Color_Create(69, 75, 27, 255),
                          CP_Color_Create(255, 255, 255, 255) };

    buttons[1] = (Button){ "Quit", centerX, startY + gap, 380.0f, 90.0f,
                          CP_Color_Create(128, 0, 32, 255),
                          CP_Color_Create(255, 255, 255, 255) };
}

static void Draw_Menu_Button(Button b, int isHovered)
{
    CP_Color white = CP_Color_Create(255, 255, 255, 255);
    CP_Color black = CP_Color_Create(0, 0, 0, 255);

    CP_Color bgColor = isHovered ? b.hoverColor : b.defaultColor;
    CP_Color textColor = isHovered ? black : white;

    CP_Settings_Stroke(bgColor);
    CP_Settings_Fill(bgColor);
    CP_Settings_RectMode(CP_POSITION_CENTER);
    CP_Graphics_DrawRectAdvanced(b.x, b.y, b.w, b.h, 0.0f, 50.0f);

    CP_Settings_Fill(textColor);
    CP_Settings_TextSize(80.0f);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
    CP_Font_DrawText(b.text, b.x, b.y);
}

void Won_Update(void)
{
    CP_Settings_NoStroke();
    CP_Settings_Fill(CP_Color_Create(79, 121, 66, 2));
    CP_Graphics_DrawRect(0, 0, 4000, 2000);

    CP_Font_Set(myFont);
    CP_Settings_TextSize(150);
    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
    CP_Font_DrawText("Congratulations!", 810.0f, 250.0f);
    CP_Settings_TextSize(120);
    CP_Font_DrawText("You have won!", 810.0f, 350.0f);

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
                    CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
                }
                else if (i == 1) {
                    CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
                }
            }
        }
    }
}

void Won_Exit(void)
{
    CP_Font_Free(myFont);
    CP_Sound_Free(Win);

}