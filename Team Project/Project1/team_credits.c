//Elizabeth Neo
#include "cprocessing.h"
#include <stdio.h>
#include "mainmenu.h"

CP_Font credits;
CP_Image team_logo; // <-- Store as a global image
static float totalElapsedTime = 0.0f;

void Team_Credits_Init(void)
{
    totalElapsedTime = 0.0f;

    // Load font
    credits = CP_Font_Load("Assets/Font/Exo2-Regular.ttf");
    CP_Font_Set(credits);
    CP_Settings_TextSize(40.0f);

    // Load logo ONCE here
    team_logo = CP_Image_Load("Assets/Graphics/team_logo.png");
}

void Team_Credits_Update(void)
{
    CP_Graphics_ClearBackground(CP_Color_Create(255, 255, 255, 255));
    int width = CP_System_GetWindowWidth();
    int height = CP_System_GetWindowHeight();

    float currentElapsedTime = CP_System_GetDt();
    totalElapsedTime += currentElapsedTime;

    // Draw logo (now properly loaded and persistent)
    CP_Image_Draw(team_logo, width / 2.0f, height / 2.0f, width / 2.0f, height / 1.5f, 255);

    // Draw font
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
    CP_Font_DrawText("All content \xC2\xA9 2025 DigiPen Institute of Technology Singapore. All Rights Reserved.",
        200.0f, height - 40.0f);

    // Time up? Transition to Main Menu
    if (totalElapsedTime >= 3.0f)
    {
        CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
    }
}

void Team_Credits_Exit(void)
{
    CP_Image_Free(team_logo); // <-- Clean up properly
}
