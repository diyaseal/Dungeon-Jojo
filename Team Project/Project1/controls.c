#include "cprocessing.h"
#include <stdio.h>
#include "mainmenu.h"
#include "utils.h"
#include "potion.h"  

// Button properties
typedef struct {
    const char* text;
    float x, y, w, h;
} Button;

// Helper function to check if mouse is over a button
static int Is_Mouse_Over_Button(Button b, float mouseX, float mouseY)
{
    return (mouseX > b.x - b.w / 2 &&
        mouseX < b.x + b.w / 2 &&
        mouseY > b.y - b.h / 2 &&
        mouseY < b.y + b.h / 2);
}

Button buttons[12]; 

CP_Sound select;

// Font
CP_Font Font;

// Initialization
void Controls_Init(void)
{
    // Load sound
    select = CP_Sound_Load("Assets/Audio/Select.wav");

    // Load font
    Font = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
    CP_Font_Set(Font);
    CP_Settings_TextSize(300.0f);

    float centerX = CP_System_GetWindowWidth() / 2.0f;
    float titleY = CP_System_GetWindowHeight() / 10.0f;
    float startY = CP_System_GetWindowHeight() / 2.5f;
    float columnGap = 160.0f;  // Distance between columns
    float rowGap = 110.0f;

    // Title (centered at top)
    buttons[0] = (Button){ "Player Controls", centerX, titleY, 700.0f, 90.0f };

    // Left column (Action labels)
    float leftX = centerX - columnGap;
    buttons[1] = (Button){ "Up", leftX, startY, 350.0f, 90.0f };
    buttons[2] = (Button){ "Down", leftX, startY + rowGap, 350.0f, 90.0f };
    buttons[3] = (Button){ "Left", leftX, startY + rowGap * 2, 350.0f, 90.0f };
    buttons[4] = (Button){ "Right", leftX, startY + rowGap * 3, 350.0f, 90.0f };
    buttons[5] = (Button){ "Attack", leftX, startY + rowGap * 4, 350.0f, 90.0f };

    // Right column (Key bindings)
    float rightX = centerX + columnGap;
    buttons[6] = (Button){ "W", rightX, startY, 200.0f, 90.0f };
    buttons[7] = (Button){ "S", rightX, startY + rowGap, 200.0f, 90.0f };
    buttons[8] = (Button){ "A", rightX, startY + rowGap * 2, 200.0f, 90.0f };
    buttons[9] = (Button){ "D", rightX, startY + rowGap * 3, 200.0f, 90.0f };
    buttons[10] = (Button){ "Space", rightX + 25.0f, startY + rowGap * 4, 250.0f, 90.0f };

    // New button in bottom right corner to go potion page 
    float windowWidth = CP_System_GetWindowWidth();
    float windowHeight = CP_System_GetWindowHeight();
    buttons[11] = (Button){ "Potions", windowWidth - 200.0f, windowHeight - 100.0f, 250.0f, 90.0f };
}

static void Draw_Controls_Button(Button b)
{
    CP_Color dark_brown = CP_Color_Create(162, 96, 45, 255);
    CP_Color light_brown = CP_Color_Create(215, 155, 99, 255);
    CP_Color textColor = CP_Color_Create(255, 255, 255, 255);

    float cornerSize = 8.0f; // Size of pixel corners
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

// Update
void Controls_Update(void)
{
    CP_Graphics_ClearBackground(CP_Color_Create(131, 73, 31, 255)); // background color

    // --- Draw all buttons ---
    CP_Settings_TextSize(50.0f);
    for (int i = 0; i < 12; i++)
    {
        Draw_Controls_Button(buttons[i]);
    }

    // -- Draw Cancel Button --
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

        // Check if the Next button is clicked
        Button nextButton = buttons[11];
        if (mouseX >= nextButton.x - nextButton.w / 2 && mouseX <= nextButton.x + nextButton.w / 2 &&
            mouseY >= nextButton.y - nextButton.h / 2 && mouseY <= nextButton.y + nextButton.h / 2)
        {
            CP_Sound_Play(select);
            /*CP_Engine_SetNextGameState(Potion_Init, Potion_Update, Potion_Exit);*/
        }
    }

    CP_Image player = CP_Image_Load("Assets/Graphics/player1.png");
    CP_Image axe = CP_Image_Load("Assets/Graphics/axe_big.png");

    float dimension = 16.0f * 8.0f;

    // Draw icons
    CP_Image_Draw(player, 750, 220, dimension, dimension, 255);
    CP_Image_DrawAdvanced(axe, 900, 220, dimension, dimension, 255, 20.0f);


}

void Controls_Exit(void)
{
    // cleanup (optional)
}