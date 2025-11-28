//Elizabeth Neo
#include "cprocessing.h"
#include <stdio.h>
#include "mainmenu.h"

// Font
CP_Font logoFont;
CP_Font contentFont;
static CP_Image logo;

// Scrolling variables
static float scrollY;
float scrollSpeed;
float normalScrollSpeed;
float fastScrollSpeed;
float contentHeight;
float holdTimer;
int reachedEnd;
static float centerX;


// Initialization
void End_Credits_Init(void)
{
    logoFont = CP_Font_Load("Assets/Font/BungeeInline-Regular.ttf");
    contentFont = CP_Font_Load("Assets/Font/Exo2-Regular.ttf");
    logo = CP_Image_Load("Assets/Graphics/team_logo.png");

    scrollY = CP_System_GetWindowHeight() / 1.0f; // Start at bottom of screen (top of credits)
    normalScrollSpeed = 1.5f; // Normal scroll speed
    fastScrollSpeed = 5.0f; // Fast scroll speed when key is held
    scrollSpeed = normalScrollSpeed;
    contentHeight = 2000.0f; // Total height of credits content
    holdTimer = 0.0f;
    reachedEnd = 0;
    centerX = CP_System_GetWindowWidth() / 2.0f;
}

static void Draw_Credits_Text(const char* text, float x, float y, float size, CP_Font font, CP_Color color)
{
    CP_Font_Set(font);
    CP_Settings_Fill(color);
    CP_Settings_TextSize(size);
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_CENTER, CP_TEXT_ALIGN_V_MIDDLE);
    CP_Font_DrawText(text, x, y);
}

// Update
void End_Credits_Update(void)
{
    CP_Graphics_ClearBackground(CP_Color_Create(0, 0, 0, 255)); // Black background

    float currentY = scrollY;
    float lineHeight = 35.0f;

    CP_Color white = CP_Color_Create(255, 255, 255, 255);
    CP_Color gray = CP_Color_Create(200, 200, 200, 255);


    // Digipen Link
    Draw_Credits_Text("WWW.DIGIPEN.EDU",
        centerX, currentY, 20.0f, contentFont, gray);
    currentY += 30.0f;
    // Digipen Copyright
    Draw_Credits_Text("All content \xC2\xA9 2025 Digipen Institute of Technology Singapore. All Rights Reserved.",
        centerX, currentY, 20.0f, contentFont, white);
    currentY += 100.0f;

    // Team Name
    Draw_Credits_Text("JOSQUAD", centerX, currentY - 20.0f, 60.0f, logoFont, white);
    currentY += 60.0f;

    // Team Logo
    CP_Image_Draw(logo, centerX, currentY + 100.0f, 300, 300, 255);
    currentY += 300.0f;

    // Our Team Section
    Draw_Credits_Text("~ OUR TEAM ~", centerX, currentY, 40.0f, contentFont, white);
    currentY += 60.0f;

    // Director
    Draw_Credits_Text("PROJECT LEAD", centerX - 150.0f, currentY, 25.0f, contentFont, gray);
    Draw_Credits_Text("JORAYE", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += lineHeight;

    // Programmer
    Draw_Credits_Text("UI/UX PROGRAMMER", centerX - 150.0f, currentY, 25.0f, contentFont, gray);
    Draw_Credits_Text("ELIZABETH", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += 50.0f;

    // Audio Lead
    Draw_Credits_Text("AUDIO LEAD", centerX - 150.0f, currentY, 25.0f, contentFont, gray);
    Draw_Credits_Text("JORAYE", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += 50.0f;

    // Level Designer
    Draw_Credits_Text("GAMEPLAY PROGRAMMER", centerX - 150.0f, currentY, 25.0f, contentFont, gray);
    Draw_Credits_Text("YUEJUN", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += lineHeight;
    Draw_Credits_Text("DIYA", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += 50.0f;

    // Level Designer
    Draw_Credits_Text("LEVEL PROGRAMMER", centerX - 150.0f, currentY, 25.0f, contentFont, gray);
    Draw_Credits_Text("YUEJUN", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += lineHeight;
    Draw_Credits_Text("DIYA", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += 50.0f;

    // Health & Damage Designer
    Draw_Credits_Text("GRAPHICS PROGRAMMER", centerX - 150.0f, currentY, 25.0f, contentFont, gray);
    Draw_Credits_Text("YUEJUN", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += lineHeight;
    Draw_Credits_Text("DIYA", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += 50.0f;

    // Powerup Programmer
    Draw_Credits_Text("POWERUP PROGRAMMER", centerX - 150.0f, currentY, 25.0f, contentFont, gray);
    Draw_Credits_Text("ELIZABETH", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += 50.0f;

    // Health & Damage Designer
    Draw_Credits_Text("HEALTH & DAMAGE PROGRAMMER", centerX - 150.0f, currentY, 25.0f, contentFont, gray);
    Draw_Credits_Text("JORAYE", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += 50.0f;

    // Animator
    Draw_Credits_Text("ANIMATOR", centerX - 150.0f, currentY, 25.0f, contentFont, gray);
    Draw_Credits_Text("JORAYE", centerX + 150.0f, currentY, 25.0f, contentFont, white);
    currentY += 80.0f;

    // Faculty and Advisors
    Draw_Credits_Text("~ GAME INSTRUCTORS ~", centerX, currentY, 40.0f, contentFont, white);
    currentY += 60.0f;
    Draw_Credits_Text("GERALD WONG", centerX, currentY, 25.0f, contentFont, white);
    currentY += lineHeight;
    Draw_Credits_Text("DR. SOHOOR MALEKI MOHAMMADI FARADOUNBEH", centerX, currentY, 25.0f, contentFont, white);
    currentY += lineHeight;
    Draw_Credits_Text("TOMMY TAN", centerX, currentY, 25.0f, contentFont, white);
    currentY += 80.0f;

    // Created at
    Draw_Credits_Text("~ Created at ~", centerX, currentY, 30.0f, contentFont, white);
    currentY += 50.0f;
    Draw_Credits_Text("Digipen Institute of Technology Singapore", centerX, currentY, 25.0f, contentFont, white);
    currentY += 80.0f;

    // President
    Draw_Credits_Text("~ PRESIDENT ~", centerX, currentY, 40.0f, contentFont, white);
    currentY += 60.0f;
    Draw_Credits_Text("CLAUDE COMAIR", centerX, currentY, 25.0f, contentFont, white);
    currentY += 80.0f;

    // Executives
    Draw_Credits_Text("~ EXECUTIVES ~", centerX, currentY, 40.0f, contentFont, white);
    currentY += 60.0f;
    Draw_Credits_Text("JASON CHU    SAMIR ABOU SAMRA    MICHELE COMAIR", centerX, currentY, 22.0f, contentFont, white);
    currentY += lineHeight;
    Draw_Credits_Text("ANGELA KUGLER    ERIK MOHRMANN    BENJAMIN ELLINGER", centerX, currentY, 22.0f, contentFont, white);
    currentY += lineHeight;
    Draw_Credits_Text("MELVIN GONSALVEZ", centerX, currentY, 22.0f, contentFont, white);
    currentY += 80.0f;

    // Special Thanks
    Draw_Credits_Text("~ SPECIAL THANKS ~", centerX, currentY, 40.0f, contentFont, white);
    currentY += 60.0f;
    Draw_Credits_Text("ALL PLAY TESTERS", centerX, currentY, 25.0f, contentFont, gray);
    currentY += 80.0f;

    // Copyright
    Draw_Credits_Text("~ COPYRIGHT/ASSETS ~", centerX, currentY, 40.0f, contentFont, white);
    currentY += 60.0f;
    Draw_Credits_Text("https://fonts.google.com/specimen/Micro+5", centerX, currentY, 25.0f, contentFont, gray);
    currentY += 30.0f;
    Draw_Credits_Text("https://fonts.google.com/specimen/Bungee+Inline", centerX, currentY, 25.0f, contentFont, gray);
    currentY += 30.0f;
    Draw_Credits_Text("https://fonts.google.com/specimen/Exo+2", centerX, currentY, 25.0f, contentFont, gray);
    currentY += 30.0f;
    Draw_Credits_Text("https://kenney.nl/assets/tiny-dungeon", centerX, currentY, 25.0f, contentFont, gray);
    currentY += 80.0f;

    // Software used
    Draw_Credits_Text("~ SOFTWARE ~", centerX, currentY, 40.0f, contentFont, white);
    currentY += 60.0f;
    Draw_Credits_Text("https://www.bfxr.net/", centerX, currentY, 25.0f, contentFont, gray);
    currentY += 30.0f;
    Draw_Credits_Text("https://www.piskelapp.com/", centerX, currentY, 25.0f, contentFont, gray);
    currentY += 30.0f;
    Draw_Credits_Text("https://fonts.google.com/specimen/Exo+2", centerX, currentY, 25.0f, contentFont, gray);
    currentY += 30.0f;
    Draw_Credits_Text("https://kenney.nl/assets/tiny-dungeon", centerX, currentY, 25.0f, contentFont, gray);
    currentY += 30.0f;


    // Check if DOWN or S key is held for fast scrolling
    if (CP_Input_KeyDown(KEY_DOWN) || CP_Input_KeyDown(KEY_S))
    {
        scrollSpeed = fastScrollSpeed;
    }
    else
    {
        scrollSpeed = normalScrollSpeed;
    }

    // Update scroll position
    if (!reachedEnd)
    {
        scrollY -= scrollSpeed;

        // Check if reached the end
        if (scrollY + contentHeight <= CP_System_GetWindowHeight() / 2.0f)
        {
            reachedEnd = 1;
            scrollY = CP_System_GetWindowHeight() / 2.0f - contentHeight;
        }
    }
    else
    {
        // Hold for 2 seconds
        holdTimer += CP_System_GetDt();
        if (holdTimer >= 2.0f)
        {
            CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
        }
    }

    // Skip credits with ESC key
    if (CP_Input_KeyTriggered(KEY_ESCAPE))
    {
        CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
    }
}

void End_Credits_Exit(void)
{
    // cleanup
    CP_Image_Free(logo);
}