//Joraye Chan
#include "cprocessing.h"
#include "game.h"
#include "mainmenu.h"
#include "end_credits.h"

static CP_Image walkFrames[2], letterY, letterO, letterU, letterW, letterI, letterN, letterEx;
static CP_Sound Select, Win, Walk;
static CP_Font Font;
static int currentFrame = 0, frameDelay = 20, frameCounter = 0, wCompleted = 0;
static float characterX = 100.0f, characterY = 825.0f, speed = 6.0f;

int finishCount = 0;

static float scale = 0.1f, targetScale = 2.0f, scaleSpeed = 0.05f;
static int winSoundPlayed = 0;

typedef struct {
    const char* text;
    float x, y, w, h;
} Button;

Button victoryButtons[2];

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

void Won_Init(void)
{
    Font = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
    walkFrames[0] = CP_Image_Load("Assets/Graphics/Victory/walk0.png");
    walkFrames[1] = CP_Image_Load("Assets/Graphics/Victory/walk1.png");

    letterY = CP_Image_Load("Assets/Graphics/Victory/y.png");
    letterO = CP_Image_Load("Assets/Graphics/Victory/o.png");
    letterU = CP_Image_Load("Assets/Graphics/Victory/u.png");
    letterW = CP_Image_Load("Assets/Graphics/Victory/w.png");
    letterI = CP_Image_Load("Assets/Graphics/Victory/i.png");
    letterN = CP_Image_Load("Assets/Graphics/Victory/n.png");
    letterEx = CP_Image_Load("Assets/Graphics/Victory/ex.png");

    Select = CP_Sound_Load("Assets/Audio/Select.wav");
    Walk = CP_Sound_Load("Assets/Audio/Walk.wav");
    Win = CP_Sound_Load("Assets/Audio/victory.wav");

    float centerX = CP_System_GetWindowWidth() / 2.0f;

    // Setup buttons based on finishCount
    if (finishCount == 0) {
        // Single button: Continue (to credits)
        victoryButtons[0] = (Button){ "Continue", centerX, 600.0f, 700.0f, 90.0f };
    }
    else {
        // Two buttons: Replay and Quit to Main Menu
        victoryButtons[0] = (Button){ "Replay", centerX, 550.0f, 700.0f, 90.0f };
        victoryButtons[1] = (Button){ "Quit to Main Menu", centerX, 680.0f, 700.0f, 90.0f };
    }

    wCompleted = 0;
    characterX = 100.0f;
    currentFrame = 0;
    frameCounter = 0;
    scale = 0.1f;
    winSoundPlayed = 0;
}

void Won_Update(void)
{
    CP_Graphics_ClearBackground(CP_Color_Create(131, 73, 31, 255));

    if (!wCompleted) {
        characterX += speed;
        if (characterX > CP_System_GetWindowWidth() + 80.0f) {
            wCompleted = 1;
        }

        frameCounter++;
        if (frameCounter >= frameDelay) {
            currentFrame = (currentFrame + 1) % 2;
            CP_Sound_Play(Walk);
            frameCounter = 0;
        }
    }
    CP_Image_Draw(walkFrames[currentFrame], characterX, characterY, 256.0f, 256.0f, 255);

    if (wCompleted) {
        scale += scaleSpeed;
        if (scale >= targetScale) {
            scale = targetScale;
        }

        if (!winSoundPlayed) {
            CP_Sound_Play(Win);
            winSoundPlayed = 1;
        }

        float currentWidth, currentHeight;

        currentWidth = CP_Image_GetWidth(letterY) * scale;
        currentHeight = CP_Image_GetHeight(letterY) * scale;
        CP_Image_Draw(letterY, 270.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterO) * scale;
        currentHeight = CP_Image_GetHeight(letterO) * scale;
        CP_Image_Draw(letterO, 460.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterU) * scale;
        currentHeight = CP_Image_GetHeight(letterU) * scale;
        CP_Image_Draw(letterU, 650.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterW) * scale;
        currentHeight = CP_Image_GetHeight(letterW) * scale;
        CP_Image_Draw(letterW, 910.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterI) * scale;
        currentHeight = CP_Image_GetHeight(letterI) * scale;
        CP_Image_Draw(letterI, 1090.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterN) * scale;
        currentHeight = CP_Image_GetHeight(letterN) * scale;
        CP_Image_Draw(letterN, 1250.0f, 300.0f, currentWidth, currentHeight, 255);

        currentWidth = CP_Image_GetWidth(letterEx) * scale;
        currentHeight = CP_Image_GetHeight(letterEx) * scale;
        CP_Image_Draw(letterEx, 1400.0f, 300.0f, currentWidth, currentHeight, 255);

        float mouseX = CP_Input_GetMouseX();
        float mouseY = CP_Input_GetMouseY();

        CP_Settings_TextSize(50.0f);

        // Draw buttons based on finishCount
        int buttonCount = (finishCount == 0) ? 1 : 2;
        for (int i = 0; i < buttonCount; i++)
        {
            int isHovered = Is_Mouse_Over_Button(victoryButtons[i], mouseX, mouseY);
            Draw_Button(victoryButtons[i], isHovered);
        }

        // --- Mouse interaction ---
        if (CP_Input_MouseClicked())
        {
            if (finishCount == 0) {
                // Single button: Continue to credits
                if (Is_Mouse_Over_Button(victoryButtons[0], mouseX, mouseY))
                {
                    CP_Sound_Play(Select);
                    finishCount++; // Increment so next time shows replay options
                    CP_Engine_SetNextGameState(End_Credits_Init, End_Credits_Update, End_Credits_Exit);
                }
            }
            else {
                // Two buttons: Replay and Quit to Main Menu
                for (int i = 0; i < 2; i++)
                {
                    if (Is_Mouse_Over_Button(victoryButtons[i], mouseX, mouseY))
                    {
                        CP_Sound_Play(Select);
                        if (i == 0) {
                            // Replay button
                            shouldResetGame = 1;
                            CP_Engine_SetNextGameState(Game_Init, Game_Update, Game_Exit);
                        }
                        else if (i == 1) {
                            // Quit to Main Menu button
                            CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
                        }
                    }
                }
            }
        }
    }
}


void Won_Exit(void)
{
    for (int i = 0; i < 2; i++) {
        CP_Image_Free(walkFrames[i]);
    }
    CP_Image_Free(letterY);
    CP_Image_Free(letterO);
    CP_Image_Free(letterU);
    CP_Image_Free(letterW);
    CP_Image_Free(letterI);
    CP_Image_Free(letterN);
    CP_Image_Free(letterEx);
    CP_Sound_Free(Win);
}