#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
#include "game.h"
#include <stdio.h>  

CP_Font myFont;
float loadTimer = 0.0f;

void Load_Init(void)
{
    CP_Graphics_ClearBackground(CP_Color_Create(215, 155, 99, 255)); // sand background
    myFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
    loadTimer = 0.0f;
}

void Load_Update(void)
{
    float dt = CP_System_GetDt();
    loadTimer += dt;

    float winW = CP_System_GetWindowWidth();
    float winH = CP_System_GetWindowHeight();

    // --- Background ---
    CP_Graphics_ClearBackground(CP_Color_Create(215, 155, 99, 255));

    // --- Text setup ---
    CP_Font_Set(myFont);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));

    // --- "START GAME" Title ---
    CP_Settings_TextSize(200);
    CP_Font_DrawText("START GAME", winW / 2.0f, winH / 2.0f - 100.0f);

    // --- "LOADING..." subtitle with animated dots ---
    int dots = ((int)(loadTimer * 2)) % 4; // cycles 0–3
    char loadingText[16];
#ifdef _MSC_VER
    sprintf_s(loadingText, sizeof(loadingText), "LOADING%.*s", dots, "...");
#else
    snprintf(loadingText, sizeof(loadingText), "LOADING%.*s", dots, "...");
#endif

    CP_Settings_TextSize(72);
    CP_Font_DrawText(loadingText, winW / 2.0f, winH / 2.0f + 60.0f);

    // --- Transition after 5 seconds ---
    if (loadTimer >= 5.0f)
    {
        CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
    }
}

void Load_Exit(void)
{
    CP_Font_Free(myFont);
}
