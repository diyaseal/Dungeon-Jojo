#include "cprocessing.h"
#include "game.h"
#include "mainmenu.h"

static CP_Image walkFrames[2], letterY, letterO, letterU, letterL, letterS, letterE, letterEx;
static CP_Sound Select, Lose, Walk;
static CP_Font Font;
static int currentFrame = 0, frameDelay = 20, frameCounter = 0, comp = 0;
static float characterX = 100.0f, characterY = 825.0f, speed = 3.0f;

static float scale = 0.1f, targetScale = 2.0f, scaleSpeed = 0.05f;
static int loseSoundPlayed = 0;

typedef struct {
    const char* text;
    float x, y, w, h;
} Button;

Button deathButtons[2];

static int Is_Mouse_Over_Button(Button b, float mouseX, float mouseY)
{
    return (mouseX > b.x - b.w / 2 &&
        mouseX < b.x + b.w / 2 &&
        mouseY > b.y - b.h / 2 &&
        mouseY < b.y + b.h / 2);
}

static void Draw_Button(Button b, int isHovered)
{
    CP_Color dark_brown = CP_Color_Create(162, 96, 45, 255);
    CP_Color light_brown = CP_Color_Create(215, 155, 99, 255);
    CP_Color hover_dark_brown = CP_Color_Create(182, 116, 65, 255);
    CP_Color hover_light_brown = CP_Color_Create(235, 175, 119, 255);
    CP_Color textColor = CP_Color_Create(255, 255, 255, 255);

    float cornerSize = 8.0f;
    float borderThickness = 8.0f;

    CP_Color current_dark_brown = isHovered ? hover_dark_brown : dark_brown;
    CP_Color current_light_brown = isHovered ? hover_light_brown : light_brown;

    CP_Settings_Fill(current_light_brown);
    CP_Settings_NoStroke();
    CP_Settings_RectMode(CP_POSITION_CENTER);

    CP_Graphics_DrawRect(b.x, b.y, b.w, b.h - cornerSize * 2);
    CP_Graphics_DrawRect(b.x, b.y, b.w - cornerSize * 2, b.h);

    CP_Settings_Fill(current_dark_brown);

    CP_Graphics_DrawRect(b.x, b.y, b.w - borderThickness * 2, b.h - cornerSize * 2 - borderThickness * 2);
    CP_Graphics_DrawRect(b.x, b.y, b.w - cornerSize * 2 - borderThickness * 2, b.h - borderThickness * 2);

    CP_Settings_Fill(textColor);
    CP_Settings_TextSize(80.0f);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
    CP_Font_DrawText(b.text, b.x, b.y);
}

void Death_Init(void)
{
    Font = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");

    walkFrames[0] = CP_Image_Load("Assets/Graphics/Lose/walk0.png");
    walkFrames[1] = CP_Image_Load("Assets/Graphics/Lose/walk1.png");

    letterY = CP_Image_Load("Assets/Graphics/Lose/y.png");
    letterO = CP_Image_Load("Assets/Graphics/Lose/o.png");
    letterU = CP_Image_Load("Assets/Graphics/Lose/u.png");
    letterL = CP_Image_Load("Assets/Graphics/Lose/l.png");
    letterS = CP_Image_Load("Assets/Graphics/Lose/s.png");
    letterE = CP_Image_Load("Assets/Graphics/Lose/e.png");
    letterEx = CP_Image_Load("Assets/Graphics/Lose/ex.png");

    Select = CP_Sound_Load("Assets/Audio/Select.wav");
    Walk = CP_Sound_Load("Assets/Audio/Walk.wav");
    Lose = CP_Sound_Load("Assets/Audio/lose.wav");

    float centerX = CP_System_GetWindowWidth() / 2.0f;
    float centerY = CP_System_GetWindowHeight() / 2.0f;
    float spacing = 80.0f;

    deathButtons[0] = (Button){ "Try Again", 800.0f, 550.0f, 700.0f, 90.0f };
    deathButtons[1] = (Button){ "Quit to Main Menu", 800.0f, 700.0f, 700.0f, 90.0f };

    loseSoundPlayed = 0; // Initialize the flag
}

void Death_Update(void)
{
    CP_Graphics_ClearBackground(CP_Color_Create(131, 73, 31, 255));

    if (!comp) {
        characterX += speed;
        if (characterX > CP_System_GetWindowWidth() + 80.0f) {
            comp = 1;
        }

        frameCounter++;
        if (frameCounter >= frameDelay) {
            currentFrame = (currentFrame + 1) % 2;
            CP_Sound_Play(Walk);
            frameCounter = 0;
        }
    }
    CP_Image_Draw(walkFrames[currentFrame], characterX, characterY, 256.0f, 256.0f, 255);

    if (comp) {
        scale += scaleSpeed;
        if (scale >= targetScale) {
            scale = targetScale;
        }

        if (!loseSoundPlayed) {
            CP_Sound_Play(Lose);
            loseSoundPlayed = 1; // Set flag so it doesn't play again
        }

        float currentWidth, currentHeight;

        currentWidth = CP_Image_GetWidth(letterY) * scale;
        currentHeight = CP_Image_GetHeight(letterY) * scale;
        CP_Image_Draw(letterY, 210.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterO) * scale;
        currentHeight = CP_Image_GetHeight(letterO) * scale;
        CP_Image_Draw(letterO, 380.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterU) * scale;
        currentHeight = CP_Image_GetHeight(letterU) * scale;
        CP_Image_Draw(letterU, 550.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterL) * scale;
        currentHeight = CP_Image_GetHeight(letterL) * scale;
        CP_Image_Draw(letterL, 810.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterO) * scale;
        currentHeight = CP_Image_GetHeight(letterO) * scale;
        CP_Image_Draw(letterO, 970.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterS) * scale;
        currentHeight = CP_Image_GetHeight(letterS) * scale;
        CP_Image_Draw(letterS, 1140.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterE) * scale;
        currentHeight = CP_Image_GetHeight(letterE) * scale;
        CP_Image_Draw(letterE, 1310.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterEx) * scale;
        currentHeight = CP_Image_GetHeight(letterEx) * scale;
        CP_Image_Draw(letterEx, 1440.0f, 300.0f, currentWidth, currentHeight, 255);

        float mouseX = CP_Input_GetMouseX();
        float mouseY = CP_Input_GetMouseY();

        CP_Settings_TextSize(50.0f);
        for (int i = 0; i < 2; i++)
        {
            int isHovered = Is_Mouse_Over_Button(deathButtons[i], mouseX, mouseY);
            Draw_Button(deathButtons[i], isHovered);
        }

        // --- Mouse interaction ---
        if (CP_Input_MouseClicked())
        {
            for (int i = 0; i < 2; i++)
            {
                if (Is_Mouse_Over_Button(deathButtons[i], mouseX, mouseY))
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
}

void Death_Exit(void)
{
    for (int i = 0; i < 2; i++) {
        CP_Image_Free(walkFrames[i]);
    }
    CP_Image_Free(letterY);
    CP_Image_Free(letterO);
    CP_Image_Free(letterU);
    CP_Image_Free(letterL);
    CP_Image_Free(letterS);
    CP_Image_Free(letterE);
    CP_Image_Free(letterEx);
    CP_Sound_Free(Select);
    CP_Sound_Free(Walk);
    CP_Sound_Free(Lose);
    CP_Font_Free(Font);
}