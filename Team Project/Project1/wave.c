//Diya Seal
#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
#include "game.h"
#include <stdio.h>   // sprintf_s / snprintf

// Get current wave from game.c
extern int currentWave;

// --- Assets / state ---
static CP_Font  gFont;
static CP_Image gHeartEmpty;
static CP_Image gHeartFull;

static float gTimer = 0.0f;

// Timing: how long each step (0,1,2,3 filled) lasts
static const float STEP_SECONDS = 1.0f;     // duration per stage
static const float POST_DELAY_SEC = 0.6f;   // small pause after 3 filled before switching

void Wave_Init(void)
{
    // background once (also cleared each frame)
    CP_Graphics_ClearBackground(CP_Color_Create(215, 155, 99, 255));

    // Load assets (update paths to match your project if needed)
    gFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
    gHeartEmpty = CP_Image_Load("Assets/Graphics/heartempty.png");
    gHeartFull = CP_Image_Load("Assets/Graphics/heart.png");

    gTimer = 0.0f;
}

void Wave_Update(void)
{
    float dt = CP_System_GetDt();
    gTimer += dt;

    float winW = CP_System_GetWindowWidth();
    float winH = CP_System_GetWindowHeight();

    // Clear background each frame
    CP_Graphics_ClearBackground(CP_Color_Create(215, 155, 99, 255));

    // ---------- Title ----------
    CP_Font_Set(gFont);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);

    CP_Settings_TextSize(200);
    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
    CP_Font_DrawText("NEXT LEVEL", winW * 0.5f, winH * 0.35f);

    // ---------- Loading text with animated dots ----------
    int dots = ((int)(gTimer * 2.0f)) % 4;   // 0..3
    char loadingText[32];
#ifdef _MSC_VER
    // Shows WAVE1..., WAVE2..., WAVE3... depending on currentWave
    sprintf_s(loadingText, sizeof(loadingText), "LOADING WAVE %d%.*s ", currentWave, dots, "...");
#else
    snprintf(loadingText, sizeof(loadingText), "LOADING WAVE %d%.*s ", currentWave, dots, "...");
#endif

    CP_Settings_TextSize(72);
    CP_Font_DrawText(loadingText, winW * 0.5f, winH * 0.55f);

    CP_Settings_TextSize(72);
    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
    CP_Font_DrawText("Pick up potion to get faster", winW * 0.5f, winH * 0.80f);

    // ---------- Heart sequence ----------
    // Stage 0: 0 filled (show 3 empty)
    // Stage 1: 1 filled
    // Stage 2: 2 filled
    // Stage 3: 3 filled, then switch after POST_DELAY_SEC
    int stage = (int)(gTimer / STEP_SECONDS);     // 0,1,2,3,...
    if (stage > 3) stage = 3;
    int filled = stage;                           // number of full hearts to show (0..3)

    // Layout hearts centered horizontally
    float heartSize = 96.0f;
    float spacing = 120.0f;
    float startX = winW * 0.5f - spacing;      // positions: startX, startX+spacing, startX+2*spacing
    float y = winH * 0.65f;

    CP_Settings_ImageMode(CP_POSITION_CENTER);

    // Draw 3 empty hearts first
    for (int i = 0; i < 3; ++i) {
        float x = startX + i * spacing;
        CP_Image_Draw(gHeartEmpty, x, y, heartSize, heartSize, 255);
    }

    // Overlay 'filled' hearts from left to right
    for (int i = 0; i < filled; ++i) {
        float x = startX + i * spacing;
        CP_Image_Draw(gHeartFull, x, y, heartSize, heartSize, 255);
    }

    // ---------- Transition to game ----------
    // After showing 3 filled hearts for a short moment, proceed to game
    if (gTimer >= STEP_SECONDS * 3.0f + POST_DELAY_SEC) {
        CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
    }

}

void Wave_Exit(void)
{
    CP_Font_Free(gFont);
    CP_Image_Free(gHeartEmpty);
    CP_Image_Free(gHeartFull);
}
