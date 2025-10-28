#include "cprocessing.h"
#include "utils.h"
#include "mainmenu.h"
//code for team proj
#include "death.h"
#include "won.h"
//test

float circleX, circleY;
float radius = 75.0f;
float speed = 5.0f;

// health
float health = 50.0f;
float maxHealth = 100.0f;
float healthbarWidth = 300.0f;
float healthbarHeight = 25.0f;
float healthbarX, healthbarY;

// health icons
#define max_health_icon 10
float iconWidth = 125.0f;
float iconHeight = 80.0f;
float iconSpacing = 15.0f;
float iconStartX = 100.0f, iconStartY = 245.0f;

void Game_Init(void)
{
    circleX = 800.0f;
    circleY = 550.0f;
    health = maxHealth/2;
}


void Game_Update(void)
{
    if (CP_Input_KeyTriggered(KEY_Q)) { // if user clicks on Q, return back to main menu
        CP_Engine_SetNextGameState(Main_Menu_Init, Main_Menu_Update, Main_Menu_Exit);
        return;
    }
    CP_Graphics_ClearBackground(CP_Color_Create(255, 255, 255, 255)); // clear the background and change the color
    
    // draw the damage circle
    CP_Settings_Fill(CP_Color_Create(170, 74, 68, 255));
    CP_Graphics_DrawCircle(300.0, 550.0f, 400.0f);
    CP_Settings_NoFill();
    CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
    CP_Settings_StrokeWeight(3.0f);
    CP_Graphics_DrawCircle(300.0f, 550.0f, 400.0f);

    // draw the heal circle
    CP_Settings_Fill(CP_Color_Create(135, 184, 119, 255));
    CP_Graphics_DrawCircle(1300.0f, 550.0f, 400.0f);
    CP_Settings_NoFill();
    CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
    CP_Settings_StrokeWeight(3.0f);
    CP_Graphics_DrawCircle(1300.0f, 550.0f, 400.0f);

    // configure the movement for controlled circle
    if (CP_Input_KeyDown(KEY_A)) {
        circleX -= speed;
    }
    if (CP_Input_KeyDown(KEY_D)) {
        circleX += speed;
    }
    if (CP_Input_KeyDown(KEY_W)) {
        circleY -= speed;
    }
    if (CP_Input_KeyDown(KEY_S)) {
        circleY += speed;
    }

    // keep the circle within the boundary
    if (circleX < radius) circleX = radius;
    if (circleX > 1600 - radius) circleX = 1600 - radius;
    if (circleY < radius) circleY = radius;
    if (circleY > 900 - radius) circleY = 900 - radius;

    if (AreCirclesIntersecting(circleX, circleY, 150.0f, 300.0f, 550.0f, 100.0f)) {
        health -= 10.0f;
    }
    if (AreCirclesIntersecting(circleX, circleY, 150.0f, 1300.0f, 550.0f, 100.0f)) {
        health += 10.0f;
    }

    if (health < 0.0f) health = 0.0f;
    if (health > maxHealth) health = maxHealth;

    // now draw the controlled circle
    CP_Settings_Fill(CP_Color_Create(219, 140, 196, 255));
    CP_Graphics_DrawCircle(circleX, circleY, 150.0f);
    CP_Settings_NoFill();
    CP_Settings_Stroke(CP_Color_Create(0, 0, 0, 255));
    CP_Settings_StrokeWeight(3.0f);
    CP_Graphics_DrawCircle(circleX, circleY, 150.0f);

    // draw the rectangle background aka health bar background
    CP_Settings_RectMode(CP_POSITION_CORNER);
    CP_Settings_Fill(CP_Color_Create(189, 189, 189, 255));
    CP_Graphics_DrawRect(100.0f, 100.0f, 1400.0f, 100.0f);

    float currentHealth = (health / maxHealth) * 1400.0f;
    float currentHealthX = 800.0f + 1400.0f - currentHealth;

    CP_Settings_RectMode(CP_POSITION_CORNER);
    CP_Settings_Fill(CP_Color_Create(212, 76, 76, 255));
    CP_Graphics_DrawRect(100.0f, 100.0f, currentHealth, 100.0f);
    
    CP_Settings_RectMode(CP_POSITION_CORNER);

    int icons = (int)((health / maxHealth) * max_health_icon + 0.5f);

    for (int i = 0; i < max_health_icon; i++) {
        float iconX = iconStartX + i * (iconWidth + iconSpacing);
        
        if (i < icons) {
            CP_Settings_Fill(CP_Color_Create(212, 76, 76, 255));
            CP_Graphics_DrawRect(iconX, iconStartY, iconWidth, iconHeight);
        }
    }
    if (health == 0) {
        CP_Engine_SetNextGameState(Death_Init, Death_Update, Death_Exit);
    }
    if (health == 100) {
        CP_Engine_SetNextGameState(Won_Init, Won_Update, Won_Exit);
    }
}

void Game_Exit(void)
{

}