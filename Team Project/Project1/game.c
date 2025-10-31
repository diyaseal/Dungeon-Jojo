#include "cprocessing.h"
#include "mainmenu.h"
#include "utils.h"
#include <math.h>
#include "death.h"//jo page 
#include "won.h"//jo page

// Wall structure
typedef struct {
    float x, y, width, height;
} Wall;

// Player structure
typedef struct {
    float x, y;
    float width, height;
    float speed;
} Player;

// Game state
Player player;
Wall walls[20];
int wallCount = 0;

// Image assets
CP_Image wallImage;
CP_Image heartImage;
CP_Image playerImage;
CP_Image dirtImage;

// Wall positioning values (make global so both Init and Update can use them)
float brickWidth, brickHeight;
float openingStart, openingWidth;
float rightWallStart;
float bottomY;

int facingRight = 1; // 1 = right, 0 = left

// Helper function to check rectangle overlap (AABB collision)
int RectOverlap(float x1, float y1, float w1, float h1, float x2, float y2, float w2, float h2) {
    return !(x1 + w1 <= x2 || x2 + w2 <= x1 || y1 + h1 <= y2 || y2 + h2 <= y1);
}

void Game_Init(void)
{
    float windowWidth = CP_System_GetWindowWidth();
    float windowHeight = CP_System_GetWindowHeight();

    // Load image assets - update these paths to match your asset locations
    wallImage = CP_Image_Load("Assets/Graphics/wall.png");
    heartImage = CP_Image_Load("Assets/Graphics/heartfilled.jpg");
    playerImage = CP_Image_Load("Assets/Graphics/player.jpg");
    dirtImage = CP_Image_Load("Assets/Graphics/dirt.png");

    // Initialize player
    player.x = windowWidth / 2;
    player.y = windowHeight / 2;
    player.width = 100;
    player.height = 100;
    player.speed = 5;
    wallCount = 0;

    // Setup walls - Top left corner walls (brick pattern)
    brickWidth = windowWidth * 0.13f;
    brickHeight = windowHeight * 0.08f;
    float topWallY = brickHeight;
    float visualOffset = 15.0f;
    float newTopWallY = topWallY + visualOffset;

    walls[wallCount++] = (Wall){ 0, newTopWallY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ brickWidth, newTopWallY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ brickWidth * 2, newTopWallY, brickWidth, brickHeight };

    // Top middle opening (no wall)
    openingStart = brickWidth * 3;
    openingWidth = windowWidth * 0.23f;

    // Top right corner walls
    rightWallStart = openingStart + openingWidth;
    walls[wallCount++] = (Wall){ rightWallStart, newTopWallY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ rightWallStart + brickWidth, newTopWallY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ rightWallStart + brickWidth * 2, newTopWallY, brickWidth, brickHeight };

    // Bottom left corner walls
    bottomY = windowHeight - brickHeight * 2;
    walls[wallCount++] = (Wall){ 0, bottomY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ brickWidth, bottomY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ brickWidth * 2, bottomY, brickWidth, brickHeight };

    // Bottom right corner walls
    walls[wallCount++] = (Wall){ rightWallStart, bottomY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ rightWallStart + brickWidth, bottomY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ rightWallStart + brickWidth * 2, bottomY, brickWidth, brickHeight };
}

void Game_Update(void)
{
    float windowWidth = CP_System_GetWindowWidth();
    float windowHeight = CP_System_GetWindowHeight();

    // Clear background with sandy color
    CP_Graphics_ClearBackground(CP_Color_Create(0xD7, 0x9B, 0x63, 255));

    // Reset movement each frame (IMPORTANT!)
    float moveX = 0;
    float moveY = 0;

    // Handle input
    if (CP_Input_KeyDown(KEY_W) || CP_Input_KeyDown(KEY_UP))
    {
        moveY -= player.speed;
    }
    if (CP_Input_KeyDown(KEY_S) || CP_Input_KeyDown(KEY_DOWN))
    {
        moveY += player.speed;
    }
    if (CP_Input_KeyDown(KEY_A) || CP_Input_KeyDown(KEY_LEFT))
    {
        moveX -= player.speed;
        facingRight = 0;
    }
    if (CP_Input_KeyDown(KEY_D) || CP_Input_KeyDown(KEY_RIGHT))
    {
        moveX += player.speed;
        facingRight = 1;
    }

    // Calculate proposed new positions
    float newX = player.x + moveX;
    float newY = player.y + moveY;

    // Clamp to screen boundaries
    if (newX < 0) newX = 0;
    if (newX + player.width > windowWidth) newX = windowWidth - player.width;
    if (newY < 0) newY = 0;
    if (newY + player.height > windowHeight) newY = windowHeight - player.height;

    // Check collision for X movement (use drawn wall size for collision to match visuals)
    int canMoveX = 1;
    for (int i = 0; i < wallCount; i++) {
        if (RectOverlap(newX, player.y, player.width, player.height, walls[i].x, walls[i].y, walls[i].width + 1, walls[i].height + 1)) {
            canMoveX = 0;
            break;
        }
    }
    if (canMoveX) {
        player.x = newX;
    }

    // Check collision for Y movement (use drawn wall size for collision to match visuals)
    int canMoveY = 1;
    for (int i = 0; i < wallCount; i++) {
        if (RectOverlap(player.x, newY, player.width, player.height, walls[i].x, walls[i].y, walls[i].width + 1, walls[i].height + 1)) {
            canMoveY = 0;
            break;
        }
    }
    if (canMoveY) {
        player.y = newY;
    }

    // Recalculate values for rendering
    float visualOffset = 15.0f;
    float newTopWallY = brickHeight + visualOffset;
    float bottomWallY = windowHeight - brickHeight * 2;

    // Draw dirt behind TOP-LEFT corner walls
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    for (int i = 0; i < wallCount; i++)
    {
        if (fabs(walls[i].y - newTopWallY) < 1.0f && walls[i].x < openingStart)
        {
            float dirtHeight = walls[i].height * 2.2f;
            float dirtY = walls[i].y - (dirtHeight - walls[i].height) - 15;
            CP_Image_Draw(dirtImage, walls[i].x, dirtY, walls[i].width, dirtHeight, 255);
        }
    }

    // Draw dirt behind TOP-RIGHT corner walls
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    for (int i = 0; i < wallCount; i++)
    {
        if (fabs(walls[i].y - newTopWallY) < 1.0f && walls[i].x >= rightWallStart)
        {
            float dirtHeight = walls[i].height * 2.2f;
            float dirtY = walls[i].y - (dirtHeight - walls[i].height) - 15;
            CP_Image_Draw(dirtImage, walls[i].x, dirtY, walls[i].width, dirtHeight, 255);
        }
    }

    // Dirt behind BOTTOM-LEFT corner walls
    for (int i = 0; i < wallCount; i++)
    {
        if (fabs(walls[i].y - bottomWallY) < 1.0f && walls[i].x < openingStart)
        {
            float dirtHeight = walls[i].height * 2.2f;
            float dirtY = walls[i].y + walls[i].height - 60;
            CP_Image_Draw(dirtImage, walls[i].x, dirtY, walls[i].width, dirtHeight, 255);
        }
    }

    // Dirt behind BOTTOM-RIGHT corner walls
    for (int i = 0; i < wallCount; i++)
    {
        if (fabs(walls[i].y - bottomWallY) < 1.0f && walls[i].x >= rightWallStart)
        {
            float dirtHeight = walls[i].height * 2.2f;
            float dirtY = walls[i].y + walls[i].height - 60;
            CP_Image_Draw(dirtImage, walls[i].x, dirtY, walls[i].width, dirtHeight, 255);
        }
    }

    // Draw walls with slight overlap to prevent gaps
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    for (int i = 0; i < wallCount; i++)
    {
        CP_Image_Draw(wallImage, walls[i].x, walls[i].y, walls[i].width + 1, walls[i].height + 1, 255);
    }

    // Draw hearts (top left)
    float heartSize = 35;
    for (int i = 0; i < 3; i++)
    {
        float heartX = 30 + i * 45;
        float heartY = 35;
        CP_Image_Draw(heartImage, heartX - heartSize / 2, heartY - heartSize / 2, heartSize, heartSize, 255);
    }

    // Draw player
    float drawX = player.x;
    float drawY = player.y;
    float drawWidth = player.width;
    float drawHeight = player.height;

    // Flip horizontally by making width negative when facing left
    if (!facingRight)
    {
        drawX += player.width;  // Shift position to flip from right edge
        drawWidth = -player.width;
    }

    CP_Image_Draw(playerImage, drawX, drawY, drawWidth, drawHeight, 255);
}

void Game_Exit(void)
{
    // Free image assets
    CP_Image_Free(wallImage);
    CP_Image_Free(heartImage);
    CP_Image_Free(playerImage);
    CP_Image_Free(dirtImage);
}
void Game_Exit(void)
{
}