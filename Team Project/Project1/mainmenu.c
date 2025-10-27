#include "cprocessing.h"
#include <stdio.h>
#include "game.h"
#include "controls.h"
#include "end_credits.h"

// Button properties
typedef struct {
    const char* text;
    float x, y, w, h;
} Button;

Button buttons[4];

// Font
CP_Font myFont;

// Initialization
void Main_Menu_Init(void)
{
    myFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
    CP_Font_Set(myFont);
    CP_Settings_TextSize(300.0f);

    float centerX = CP_System_GetWindowWidth() / 2.0f;
    float startY = CP_System_GetWindowHeight() / 2.0f + 30.0f;
    float gap = 110.0f;

    // Button setup (Start, Controls, Credits, Quit)
    buttons[0] = (Button){ "Start", centerX, startY, 380.0f, 90.0f };
    buttons[1] = (Button){ "Controls", centerX, startY + gap, 380.0f, 90.0f };
    buttons[2] = (Button){ "Credits", centerX, startY + gap * 2, 380.0f, 90.0f };
    buttons[3] = (Button){ "Quit", centerX, startY + gap * 3, 380.0f, 90.0f };
}

void Draw_Menu_Button(Button b)
{
    CP_Color brown = CP_Color_Create(136, 79, 0, 255);
    CP_Color textColor = CP_Color_Create(255, 255, 255, 255);

    CP_Settings_Stroke(brown);
    CP_Settings_Fill(brown);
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

    // --- Draw all buttons ---
    CP_Settings_TextSize(50.0f);
    for (int i = 0; i < 4; i++)
    {
        Draw_Menu_Button(buttons[i]);
    }

    // --- Mouse interaction ---
    float mouseX = CP_Input_GetMouseX();
    float mouseY = CP_Input_GetMouseY();

    //if (CP_Input_MouseClicked())
    //{
    //    for (int i = 0; i < 4; i++)
    //    {
    //        if (mouseX > buttons[i].x - buttons[i].w / 2 && //main menu
    //            mouseX < buttons[i].x + buttons[i].w / 2 && //controls
    //            mouseY > buttons[i].y - buttons[i].h / 2 && //credits
    //            mouseY < buttons[i].y + buttons[i].h / 2) //quit
    //        {
    //            if (i == 0)
    //                CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
    //            else if (i == 1)
    //                CP_Engine_SetNextGameState(Controls_Init, Controls_Update, Controls_Exit);
    //            else if (i == 2)
    //                CP_Engine_SetNextGameState(End_Credits_Init, End_Credits_Update, End_Credits_Exit);
    //            else if (i == 3)
    //                CP_Engine_Terminate();
    //        }
    //    }
    //}

    // --- Decorative pixel art (optional placeholder for sword/axe sprites) ---
    //CP_Image sword = CP_Image_Load("Assets/Graphics/sword.png");
    //CP_Image axe = CP_Image_Load("Assets/Graphics/axe.png");
    CP_Image ghost = CP_Image_Load("Assets/Graphics/ghost.png");
    CP_Image spider = CP_Image_Load("Assets/Graphics/spider.png");
    CP_Image golem = CP_Image_Load("Assets/Graphics/golem.png");

    // Draw icons
    //CP_Image_Draw(sword, 250, 500, 250, 250, 255);
    //CP_Image_Draw(axe, CP_System_GetWindowWidth() - 250, 500, 250, 250, 255);
    CP_Image_Draw(ghost, 370, 220, 62, 62, 255);
    CP_Image_Draw(spider, 1000, 370, 62, 62, 255);
    CP_Image_Draw(golem, 1220, 80, 62, 62, 255);
}

void Main_Menu_Exit(void)
{
    
}
