#include "cprocessing.h"
#include "potion.h"
#include "mainmenu.h"
#include "utils.h"

CP_Image bluePotion, redPotion, greenPotion;
CP_Font font;


// Button structure for consistency
typedef struct {
    const char* text;
    float x, y, w, h;
} Button;

Button titleButton;
Button potionButtons[3];

void Potion_Init(void)
{
    // Load potion images
    bluePotion = CP_Image_Load("Assets/Graphics/blue.png");
    redPotion = CP_Image_Load("Assets/Graphics/red.png");
    greenPotion = CP_Image_Load("Assets/Graphics/green.png");

    // Load font
    font = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
    CP_Font_Set(font);

 

    float centerX = CP_System_GetWindowWidth() / 2.0f;
    float titleY = CP_System_GetWindowHeight() / 10.0f;
    float startY = CP_System_GetWindowHeight() / 3.0f;
    float rowGap = 120.0f;

    // Title button
    titleButton = (Button){ "Potion Effects", centerX, titleY, 600.0f, 90.0f };

    // Potion description buttons
    potionButtons[0] = (Button){ "Red: Speeds up player", centerX + 80.0f, startY, 700.0f, 80.0f };
    potionButtons[1] = (Button){ "Green: Enemy hit with effect", centerX + 80.0f, startY + rowGap, 800.0f, 80.0f };
    potionButtons[2] = (Button){ "Blue: Faster cooldown speed", centerX + 80.0f, startY + rowGap * 2, 800.0f, 80.0f };
}

static void Draw_Potion_Button(Button b)
{
    CP_Color dark_brown = CP_Color_Create(162, 96, 45, 255);
    CP_Color light_brown = CP_Color_Create(215, 155, 99, 255);
    CP_Color textColor = CP_Color_Create(255, 255, 255, 255);

    float cornerSize = 8.0f;
    float borderThickness = 8.0f;

    // Draw outer border with pixelated rounded corners
    CP_Settings_Fill(light_brown);
    CP_Settings_NoStroke();
    CP_Settings_RectMode(CP_POSITION_CENTER);

    // Main border rectangle
    CP_Graphics_DrawRect(b.x, b.y, b.w, b.h - cornerSize * 2);
    CP_Graphics_DrawRect(b.x, b.y, b.w - cornerSize * 2, b.h);

    // Draw inner rectangle with pixelated rounded corners
    CP_Settings_Fill(dark_brown);

    // Main inner rectangle
    CP_Graphics_DrawRect(b.x, b.y, b.w - borderThickness * 2, b.h - cornerSize * 2 - borderThickness * 2);
    CP_Graphics_DrawRect(b.x, b.y, b.w - cornerSize * 2 - borderThickness * 2, b.h - borderThickness * 2);

    // Draw text
    CP_Settings_Fill(textColor);
    CP_Settings_TextSize(80.0f);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
    CP_Font_DrawText(b.text, b.x, b.y);
}

void Potion_Update(void)
{
    // Same background color as controls
    CP_Graphics_ClearBackground(CP_Color_Create(131, 73, 31, 255));

    float centerX = CP_System_GetWindowWidth() / 2.0f;
    float imageX = centerX - 450.0f;
    float startY = CP_System_GetWindowHeight() / 3.0f;
    float rowGap = 120.0f;
    float imageSize = 120.0f;

    // Draw title button
    CP_Settings_TextSize(300.0f);
    Draw_Potion_Button(titleButton);

    // Draw potion images and description buttons
    CP_Image_Draw(redPotion, imageX, startY, imageSize, imageSize, 255);
    CP_Settings_TextSize(300.0f);
    Draw_Potion_Button(potionButtons[0]);

    CP_Image_Draw(greenPotion, imageX, startY + rowGap, imageSize, imageSize, 255);
    Draw_Potion_Button(potionButtons[1]);

    CP_Image_Draw(bluePotion, imageX, startY + rowGap * 2, imageSize, imageSize, 255);
    Draw_Potion_Button(potionButtons[2]);

    // Draw Cancel Button (same as controls)
    CP_Graphics_DrawRectAdvanced(CP_System_GetWindowWidth() - 60.0f, 60.0f, 50.0f, 8.0f, 45.0f, 0.0f);
    CP_Graphics_DrawRectAdvanced(CP_System_GetWindowWidth() - 60.0f, 60.0f, 50.0f, 8.0f, 315.0f, 0.0f);

    if (CP_Input_MouseClicked())
    {
        float mouseX = CP_Input_GetMouseX();
        float mouseY = CP_Input_GetMouseY();
        float cancelX = CP_System_GetWindowWidth() - 60.0f;
        float cancelY = 60.0f;
        float cancelSize = 50.0f;

        // Check if either diagonal of the X is clicked
        if (IsAreaClickedAdvanced(cancelX, cancelY, cancelSize, 8.0f, 45.0f, 0.0f, mouseX, mouseY) ||
            IsAreaClickedAdvanced(cancelX, cancelY, cancelSize, 8.0f, 315.0f, 0.0f, mouseX, mouseY))
        {
            CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
        }
    }
}

void Potion_Exit(void)
{
    // Cleanup images
    CP_Image_Free(&bluePotion);
    CP_Image_Free(&redPotion);
    CP_Image_Free(&greenPotion);
}