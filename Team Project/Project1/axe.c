#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
#include "sword.h"
#include "dagger.h"
#include "load.h"
#include "game.h"
#include <stdio.h>  // for sprintf_s / snprintf

CP_Sound Select;
CP_Font Font;
CP_Image weaponAxe, rightArrow, RAhover, leftArrow, LAhover;

// Define arrow button properties (similar to your main menu approach)
typedef struct {
    float x, y;
    float display_w, display_h;  // For drawing the image
    float hover_w, hover_h;      // For hover/click detection
} ArrowButton;
ArrowButton RarrowBtn;  // Right arrow button
ArrowButton LarrowBtn;  // Left arrow button

typedef struct {
    const char* text;
    float x, y, w, h;
} Button;

Button Axebuttons[2];

static int Is_Mouse_Over_Button(Button b, float mouseX, float mouseY)
{
    return (mouseX > b.x - b.w / 2 &&
        mouseX < b.x + b.w / 2 &&
        mouseY > b.y - b.h / 2 &&
        mouseY < b.y + b.h / 2);
}

static void Draw_Pixel_Box(float x, float y, float w, float h)
{
    float cornerSize = 16.0f; // Larger corner size for big box
    float borderThickness = 16.0f; // Thicker border

    CP_Color dark_brown = CP_Color_Create(162, 96, 45, 255);
    CP_Color light_brown = CP_Color_Create(215, 155, 99, 255);

    // Draw outer border with pixelated rounded corners
    CP_Settings_Fill(light_brown);
    CP_Settings_NoStroke();
    CP_Settings_RectMode(CP_POSITION_CENTER);

    // Main border rectangles
    CP_Graphics_DrawRect(x, y, w, h - cornerSize * 2);
    CP_Graphics_DrawRect(x, y, w - cornerSize * 2, h);

    // Draw inner rectangle with pixelated rounded corners
    CP_Settings_Fill(dark_brown);

    // Main inner rectangles
    CP_Graphics_DrawRect(x, y, w - borderThickness * 2, h - cornerSize * 2 - borderThickness * 2);
    CP_Graphics_DrawRect(x, y, w - cornerSize * 2 - borderThickness * 2, h - borderThickness * 2);
}

static void Draw_Smaller_Pixel_Box(float x, float y, float w, float h)
{
    float cornerSize = 16.0f; // Larger corner size for big box
    float borderThickness = 16.0f; // Thicker border

    CP_Color dark_brown = CP_Color_Create(162, 96, 45, 255);
    CP_Color light_brown = CP_Color_Create(215, 155, 99, 255);

    // Draw outer border with pixelated rounded corners
    CP_Settings_Fill(light_brown);
    CP_Settings_NoStroke();
    CP_Settings_RectMode(CP_POSITION_CENTER);

    // Main border rectangles
    CP_Graphics_DrawRect(x, y, w, h - cornerSize * 2);
    CP_Graphics_DrawRect(x, y, w - cornerSize * 2, h);

    // Draw inner rectangle with pixelated rounded corners
    CP_Settings_Fill(dark_brown);

    // Main inner rectangles
    CP_Graphics_DrawRect(x, y, w - borderThickness * 2, h - cornerSize * 2 - borderThickness * 2);
    CP_Graphics_DrawRect(x, y, w - cornerSize * 2 - borderThickness * 2, h - borderThickness * 2);
}

// Helper function to check if mouse is over the arrow (similar to main menu)
static int Is_Mouse_Over_Arrow(ArrowButton arrow, float mouseX, float mouseY)
{
    return (mouseX > arrow.x - arrow.hover_w / 2 &&
        mouseX < arrow.x + arrow.hover_w / 2 &&
        mouseY > arrow.y - arrow.hover_h / 2 &&
        mouseY < arrow.y + arrow.hover_h / 2);
}

void Axe_Init(void)
{
    Font = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
    weaponAxe = CP_Image_Load("Assets/Graphics/WeaponLoadout/Axe.png");

    rightArrow = CP_Image_Load("Assets/Graphics/Arrows/RA.png");
    RAhover = CP_Image_Load("Assets/Graphics/Arrows/RAhover.png");
    leftArrow = CP_Image_Load("Assets/Graphics/Arrows/LA.png");
    LAhover = CP_Image_Load("Assets/Graphics/Arrows/LAhover.png"); 

    Select = CP_Sound_Load("Assets/Audio/Select.wav");

    // Right arrow button properties
    RarrowBtn.x = 540.0f;
    RarrowBtn.y = 650.0f;
    RarrowBtn.display_w = 150.0f; 
    RarrowBtn.display_h = 150.0f;
    RarrowBtn.hover_w = 80.0f;  
    RarrowBtn.hover_h = 80.0f;

    // Left arrow button properties
    LarrowBtn.x = 420.0f;
    LarrowBtn.y = 660.0f;
    LarrowBtn.display_w = 150.0f;
    LarrowBtn.display_h = 150.0f;
    LarrowBtn.hover_w = 80.0f;
    LarrowBtn.hover_h = 80.0f;

    CP_Font_Set(Font);

    Axebuttons[0] = (Button){ "Ready", 1070.0f, 650.0f, 280.0f, 90.0f };
    Axebuttons[1] = (Button){ "Back", 770.0f, 650.0f, 280.0f, 90.0f };
}

static void Draw_Menu_Button(Button b, int isHovered)
{
    CP_Color green = CP_Color_Create(136, 79, 0, 255);
    CP_Color white = CP_Color_Create(255, 255, 255, 255);
    CP_Color black = CP_Color_Create(0, 0, 0, 255);

    // Change colors based on hover state
    CP_Color bgColor = isHovered ? white : green;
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

void Axe_Update(void)
{
    CP_Graphics_ClearBackground(CP_Color_Create(131, 73, 31, 255)); // background color

    float centerX = CP_System_GetWindowWidth() / 2.0f;
    float centerY = CP_System_GetWindowHeight() / 2.0f;

    // Draw a BIG box (800x600 pixels)
    Draw_Pixel_Box(centerX, centerY, 1000.0f, 650.0f);

    // Add title text
    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
    CP_Settings_TextSize(100.0f);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
    CP_Font_DrawText("SELECT YOUR WEAPON", centerX, centerY - 220.0f);

    Draw_Smaller_Pixel_Box(480.0f, 420.0f, 200.0f, 250.0f);
    CP_Image_Draw(weaponAxe, 480.0f, 410.0f, 300.0f, 300.0f, 255);

    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
    CP_Settings_TextSize(70.0f);
    CP_Font_DrawText("Axe", 485.0f, 580.0f);

    CP_Settings_TextSize(70.0f);
    CP_Font_DrawText("Attributes:", 755.0f, 320.0f);
    CP_Settings_TextSize(60.0f);
    CP_Font_DrawText("Swing Cooldown: 8s", 825.0f, 400.0f);
    CP_Font_DrawText("Range            : Large", 855.0f, 460.0f);

    // --- Get mouse position ---
    float mouseX = CP_Input_GetMouseX();
    float mouseY = CP_Input_GetMouseY();

    // --- Draw all buttons with hover state ---
    CP_Settings_TextSize(50.0f);
    for (int i = 0; i < 2; i++)
    {
        int isHovered = Is_Mouse_Over_Button(Axebuttons[i], mouseX, mouseY);
        Draw_Menu_Button(Axebuttons[i], isHovered);
    }

    // --- Mouse interaction ---
    if (CP_Input_MouseClicked())
    {
        for (int i = 0; i < 2; i++)
        {
            if (Is_Mouse_Over_Button(Axebuttons[i], mouseX, mouseY))
            {
                CP_Sound_Play(Select);
                if (i == 0) {
                    weapon = 3;  
                    CP_Sound_Play(Select);
                    // goes to diyas loading screen for 5 sec then transitions to game 
                    CP_Engine_SetNextGameState(Load_Init, Load_Update, Load_Exit);
                }
                else if (i == 1) {
                    CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
                }
            }
        }
    }

    // --- Check if mouse is over RIGHT arrow and draw appropriate image ---
    int isRArrowHovered = Is_Mouse_Over_Arrow(RarrowBtn, mouseX, mouseY);

    if (isRArrowHovered) {
        CP_Image_Draw(RAhover, RarrowBtn.x, RarrowBtn.y, RarrowBtn.display_w, RarrowBtn.display_h, 255);
    }
    else {
        CP_Image_Draw(rightArrow, RarrowBtn.x, RarrowBtn.y, RarrowBtn.display_w, RarrowBtn.display_h, 255);
    }

    // --- Check if mouse is over LEFT arrow and draw appropriate image ---
    int isLArrowHovered = Is_Mouse_Over_Arrow(LarrowBtn, mouseX, mouseY);

    if (isLArrowHovered) {
        CP_Image_Draw(LAhover, LarrowBtn.x, LarrowBtn.y, LarrowBtn.display_w, LarrowBtn.display_h, 255);
    }
    else {
        CP_Image_Draw(leftArrow, LarrowBtn.x, LarrowBtn.y, LarrowBtn.display_w, LarrowBtn.display_h, 255);
    }

    // --- Mouse interaction for arrows ---
    if (CP_Input_MouseClicked())
    {
        // Right arrow click
        if (Is_Mouse_Over_Arrow(RarrowBtn, mouseX, mouseY))
        {
            CP_Sound_Play(Select);
            CP_Engine_SetNextGameState(Sword_Init, Sword_Update, Sword_Exit);
        }

        // Left arrow click
        if (Is_Mouse_Over_Arrow(LarrowBtn, mouseX, mouseY))
        {
            CP_Sound_Play(Select);
            CP_Engine_SetNextGameState(Dagger_Init, Dagger_Update, Dagger_Exit);
        }
    }
}

void Axe_Exit(void)
{
    CP_Font_Free(Font);
    CP_Image_Free(weaponAxe);
    CP_Image_Free(rightArrow);
    CP_Image_Free(RAhover);
    CP_Image_Free(leftArrow);
    CP_Image_Free(LAhover);
}