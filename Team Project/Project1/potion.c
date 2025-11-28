//Joraye Chan
#include "cprocessing.h"
#include "potion.h"
#include "mainmenu.h"
#include "utils.h"
#include "controls.h"
#include <math.h>  // For sinf and fmodf

CP_Image bluePotion, redPotion, greenPotion, shoe, heart, player, enemy;
CP_Font font;
CP_Color dark_brown, light_brown, white;

CP_Sound select;

static float windowWidth, windowHeight;

static CP_Image swordFrames[5];

// Button structure for consistency
typedef struct {
    const char* text;
    float x, y, w, h;
} Button;

Button titleButton;
Button potionButtons[4];  // Fixed: Now 4 buttons (0-3)

// New variables for potion animations
static int animatingPotion = -1;  // -1: none, 0: red, 1: green, 2: blue
static float animationTimer = 0.0f;
static const float animationDuration = 5.0f;  // Total duration in seconds for all potions

void Potion_Init(void)
{
    windowWidth = CP_System_GetWindowWidth() / 1.0f;
    windowHeight = CP_System_GetWindowHeight() /1.0f;

    // Load potion images
    bluePotion = CP_Image_Load("Assets/Graphics/Game/blue.png");
    redPotion = CP_Image_Load("Assets/Graphics/Game/red.png");
    greenPotion = CP_Image_Load("Assets/Graphics/Game/green.png");

    shoe = CP_Image_Load("Assets/Graphics/MainMenu/shoe.png");
    heart = CP_Image_Load("Assets/Graphics/heart.png"); 

    player = CP_Image_Load("Assets/Graphics/Sword/swing0.png");
    enemy = CP_Image_Load("Assets/Graphics/Game/ghost.png");

    swordFrames[0] = CP_Image_Load("Assets/Graphics/Sword/swing0.png");
    swordFrames[1] = CP_Image_Load("Assets/Graphics/Sword/swing1.png");
    swordFrames[2] = CP_Image_Load("Assets/Graphics/Sword/swing2.png");
    swordFrames[3] = CP_Image_Load("Assets/Graphics/Sword/swing3.png");
    swordFrames[4] = CP_Image_Load("Assets/Graphics/Sword/swing4.png");

    // Load sound
    select = CP_Sound_Load("Assets/Audio/Select.wav");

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
    potionButtons[0] = (Button){ "Boost attack Speed for 3s", centerX + 80.0f, startY, 800.0f, 80.0f };
    potionButtons[1] = (Button){ "Immunity for 3s", centerX + 80.0f, startY + rowGap, 500.0f, 80.0f };
    potionButtons[2] = (Button){ "Faster movement speed 5s", centerX + 80.0f, startY + rowGap * 2, 800.0f, 80.0f };
    potionButtons[3] = (Button){ "Controls", windowWidth - 200.0f, windowHeight - 100.0f, 250.0f, 90.0f };  // Fixed: Now index 3

    // Initialize animation variables
    animatingPotion = -1;
    animationTimer = 0.0f;
}

static void Draw_Potion_Button(Button b)
{
    dark_brown = CP_Color_Create(162, 96, 45, 255);
    light_brown = CP_Color_Create(215, 155, 99, 255);
    white = CP_Color_Create(255, 255, 255, 255);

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
    CP_Settings_Fill(white);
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

    // Update animation timer if animating
    if (animatingPotion != -1) {
        animationTimer += CP_System_GetDt();
        if (animationTimer >= animationDuration) {
            animatingPotion = -1;  // Reset animation
            animationTimer = 0.0f;
        }
    }

    // Draw description buttons
    CP_Settings_TextSize(300.0f);
    Draw_Potion_Button(potionButtons[0]);
    Draw_Potion_Button(potionButtons[1]);
    Draw_Potion_Button(potionButtons[2]);
    Draw_Potion_Button(potionButtons[3]); 

    // Draw Cancel Button (same as controls)
    CP_Graphics_DrawRectAdvanced(CP_System_GetWindowWidth() - 60.0f, 60.0f, 50.0f, 8.0f, 45.0f, 0.0f);
    CP_Graphics_DrawRectAdvanced(CP_System_GetWindowWidth() - 60.0f, 60.0f, 50.0f, 8.0f, 315.0f, 0.0f);

    // Handle mouse clicks
    if (CP_Input_MouseClicked()) {
        float mouseX = CP_Input_GetMouseX();
        float mouseY = CP_Input_GetMouseY();

        // Check cancel button (unchanged)
        float cancelX = CP_System_GetWindowWidth() - 60.0f;
        float cancelY = 60.0f;
        float cancelSize = 50.0f;
        if (IsAreaClickedAdvanced(cancelX, cancelY, cancelSize, 8.0f, 45.0f, 0.0f, mouseX, mouseY) ||
            IsAreaClickedAdvanced(cancelX, cancelY, cancelSize, 8.0f, 315.0f, 0.0f, mouseX, mouseY)) {
            CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
        }

        // Check potion clicks (new: only if not already animating)
        if (animatingPotion == -1) {
            // Red potion bounding box
            if (mouseX >= imageX - imageSize / 2 && mouseX <= imageX + imageSize / 2 &&
                mouseY >= startY - imageSize / 2 && mouseY <= startY + imageSize / 2) {
                animatingPotion = 0;
                animationTimer = 0.0f;
            }
            // Green potion bounding box
            else if (mouseX >= imageX - imageSize / 2 && mouseX <= imageX + imageSize / 2 &&
                mouseY >= (startY + rowGap) - imageSize / 2 && mouseY <= (startY + rowGap) + imageSize / 2) {
                animatingPotion = 1;
                animationTimer = 0.0f;
            }
            // Blue potion bounding box
            else if (mouseX >= imageX - imageSize / 2 && mouseX <= imageX + imageSize / 2 &&
                mouseY >= (startY + rowGap * 2) - imageSize / 2 && mouseY <= (startY + rowGap * 2) + imageSize / 2) {
                animatingPotion = 2;
                animationTimer = 0.0f;
            }
        }

        // Check if the Controls button is clicked - Fixed: Now checks potionButtons[3]
        Button controlsButton = potionButtons[3];
        if (mouseX >= controlsButton.x - controlsButton.w / 2 && mouseX <= controlsButton.x + controlsButton.w / 2 &&
            mouseY >= controlsButton.y - controlsButton.h / 2 && mouseY <= controlsButton.y + controlsButton.h / 2)
        {
            CP_Sound_Play(select);
            CP_Engine_SetNextGameState(Controls_Init, Controls_Update, Controls_Exit);
        }
    }

    CP_Settings_TextSize(60.0f);
    CP_Font_DrawText("~ Click on the coloured potions for cool effects ! ~", windowWidth / 2.0f, 200.0f);
    CP_Font_DrawText("~ Activation of the potions will show icons at the left side of the screen ! ~", windowWidth / 2.0f, 650.0f);

    // Draw potion images or animations
    // Red potion   
    if (animatingPotion == 0) {
        // Sword animation: 2.5s normal (0.5s/frame), then 1s fast (0.1s/frame)
        float frameTime = (animationTimer < 2.5f) ? 0.5f : 0.1f;
        int frameIndex = (int)(fmodf(animationTimer, 5 * frameTime) / frameTime) % 5;
        CP_Image_Draw(swordFrames[frameIndex], imageX, startY, imageSize, imageSize, 255);
    }
    else {
        CP_Image_Draw(redPotion, imageX, startY, imageSize, imageSize, 255);
    }

    // Green potion
    if (animatingPotion == 1) {
        // Heart pulsing for 5s (immunity effect) 
        float scale = 1.0f + 0.3f * sinf(animationTimer * 2 * 3.14159f / 1.0f);  // Pulse every 1s
        CP_Image_Draw(heart, imageX, startY + rowGap, imageSize * scale, imageSize * scale, 255);
    }
    else {
        CP_Image_Draw(greenPotion, imageX, startY + rowGap, imageSize, imageSize, 255);
    }

    // Blue potion
    if (animatingPotion == 2) {
        // Shoe moving left-right: 2.5s normal speed, then 2.5s fast
        float moveDistance = 150.0f;  // Total horizontal movement
        float speed = (animationTimer < 2.5f) ? (moveDistance / 2.5f) : (moveDistance / 1.25f);  // Normal then double speed
        float offset = sinf(animationTimer * speed / moveDistance * 2 * 3.14159f) * (moveDistance / 2);
        CP_Image_Draw(shoe, imageX + offset, startY + rowGap * 2, imageSize, imageSize, 255);
    }
    else {
        CP_Image_Draw(bluePotion, imageX, startY + rowGap * 2, imageSize, imageSize, 255);
    }
}

void Potion_Exit(void)
{
    // Cleanup images
    CP_Image_Free(bluePotion);
    CP_Image_Free(redPotion);
    CP_Image_Free(greenPotion);
    CP_Image_Free(shoe);
    CP_Image_Free(heart);
    for (int i = 0; i < 5; i++) {
        CP_Image_Free(swordFrames[i]);
    }
}
