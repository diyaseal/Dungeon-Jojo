//Elizabeth Neo
#include "cprocessing.h"
#include <stdio.h>
#include "end_credits.h"
#include "controls.h"
#include "load.h"
#include "game.h"

// Button properties
typedef struct {
    const char* text;
    float x, y, w, h;
} Button;

Button buttons[4];

// Initializing font and audio
static CP_Font myFont;
static CP_Sound Select, Background;

// Initializing images
static CP_Image ghost;
static CP_Image spider;
static CP_Image golem;
static CP_Image sword;
static CP_Image axe;

// Helper function to check if mouse is over a button
static int Is_Mouse_Over_Button(Button b, float mouseX, float mouseY)
{
    return (mouseX > b.x - b.w / 2 &&
        mouseX < b.x + b.w / 2 &&
        mouseY > b.y - b.h / 2 &&
        mouseY < b.y + b.h / 2);
}

// Initialization
void Main_Menu_Init(void)
{
    myFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
    CP_Font_Set(myFont);
    CP_Settings_TextSize(300.0f);

    // Audio
    Select = CP_Sound_Load("Assets/Audio/Select.wav");
    Background = CP_Sound_LoadMusic("Assets/Audio/themesong.wav");
    CP_Sound_PlayAdvanced(Background, 0.05f, 1.0f, TRUE, CP_SOUND_GROUP_1);

    // --- Decorative pixel art ---
    ghost = CP_Image_Load("Assets/Graphics/MainMenu/ghost.png");
    spider = CP_Image_Load("Assets/Graphics/MainMenu/spider.png");
    golem = CP_Image_Load("Assets/Graphics/MainMenu/golem.png");

    sword = CP_Image_Load("Assets/Graphics/MainMenu/sword_big.png");
    axe = CP_Image_Load("Assets/Graphics/MainMenu/axe_big.png");

    float centerX = CP_System_GetWindowWidth() / 2.0f;
    float startY = CP_System_GetWindowHeight() / 2.0f + 30.0f;
    float gap = 110.0f;

    // Button setup (Start, Controls, Credits, Quit)
    buttons[0] = (Button){ "Start", centerX, startY, 380.0f, 90.0f };
    buttons[1] = (Button){ "Controls", centerX, startY + gap, 380.0f, 90.0f };
    buttons[2] = (Button){ "Credits", centerX, startY + gap * 2, 380.0f, 90.0f };
    buttons[3] = (Button){ "Quit", centerX, startY + gap * 3, 380.0f, 90.0f };
}

static void Draw_Menu_Button(Button b, int isHovered)
{
    CP_Color brown = CP_Color_Create(136, 79, 0, 255);
    CP_Color white = CP_Color_Create(255, 255, 255, 255);
    CP_Color black = CP_Color_Create(0, 0, 0, 255);

    // Change colors based on hover state
    CP_Color bgColor = isHovered ? white : brown;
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

// Update
void Main_Menu_Update(void)
{
    CP_Graphics_ClearBackground(CP_Color_Create(215, 155, 99, 255)); // background color

    // --- Title ---
    CP_Settings_TextSize(350.0f);
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
    CP_Font_DrawText("DUNGEON", CP_System_GetWindowWidth() / 2.0f + 20.0f, 160);

    CP_Settings_TextSize(350.0f);
    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
    CP_Font_DrawText("DUNGEON", CP_System_GetWindowWidth() / 2.0f, 150);

    CP_Settings_TextSize(330.0f);
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
    CP_Font_DrawText("JOJO", CP_System_GetWindowWidth() / 2.0f + 20.0f, 330);

    CP_Settings_TextSize(330.0f);
    CP_Settings_Fill(CP_Color_Create(140, 0, 0, 255));
    CP_Font_DrawText("JOJO", CP_System_GetWindowWidth() / 2.0f, 320);

    // --- Get mouse position ---
    float mouseX = CP_Input_GetMouseX();
    float mouseY = CP_Input_GetMouseY();

    // --- Draw all buttons with hover state ---
    CP_Settings_TextSize(50.0f);
    for (int i = 0; i < 4; i++)
    {
        int isHovered = Is_Mouse_Over_Button(buttons[i], mouseX, mouseY);
        Draw_Menu_Button(buttons[i], isHovered);
    }

    // --- Mouse interaction ---
    if (CP_Input_MouseClicked())
    {
        for (int i = 0; i < 4; i++)
        {
            if (Is_Mouse_Over_Button(buttons[i], mouseX, mouseY))
            {
                CP_Sound_Play(Select);
                if (i == 0) {
                    CP_Engine_SetNextGameState(Load_Init, Load_Update, Load_Exit);
                }
                else if (i == 1) {
                    CP_Engine_SetNextGameState(Controls_Init, Controls_Update, Controls_Exit);
                }
                else if (i == 2) {
                    CP_Engine_SetNextGameState(End_Credits_Init, End_Credits_Update, End_Credits_Exit);
                }
                else if (i == 3) {
                    CP_Engine_Terminate();
                }
            }
        }
    }

    // Draw icons
    CP_Image_Draw(ghost, 370, 220, 62, 62, 255);
    CP_Image_Draw(spider, 1000, 370, 62, 62, 255);
    CP_Image_Draw(golem, 1220, 80, 62, 62, 255);
    CP_Image_DrawAdvanced(sword, CP_System_GetWindowWidth() / 4.7f, CP_System_GetWindowHeight() / 1.6f, -800, 800, 255, 30.0f);
    CP_Image_DrawAdvanced(axe, CP_System_GetWindowWidth() / 1.2f, CP_System_GetWindowHeight() / 1.6f, 400, 400, 255, 330.0f);
}

void Main_Menu_Exit(void)
{
    CP_Sound_Free(Background);
    CP_Image_Free(ghost);
    CP_Image_Free(spider);
    CP_Image_Free(golem);
    CP_Image_Free(sword);
    CP_Image_Free(axe);
}