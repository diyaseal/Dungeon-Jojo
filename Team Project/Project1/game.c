#include "cprocessing.h"
#include "mainmenu.h"
#include "utils.h"
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include "death.h"   // jo page
#include "won.h"     // jo page

// ----------------------------------------------------------
//  STRUCTS
// ----------------------------------------------------------
typedef struct {
    float x, y, width, height;
} Wall;

typedef struct {
    float x, y;
    float width, height;
    float speed;
} Player;

typedef struct {
    float x, y, w, h;
    float speed;
    int dirY;     // +1 = down (from top), -1 = up (from bottom)
    int active;
} Enemy;

// ----------------------------------------------------------
//  GLOBALS
// ----------------------------------------------------------
Player player;
Wall walls[20];
int wallCount = 0;

// Images
CP_Image wallImage;
CP_Image heartImage;
CP_Image playerImage;
CP_Image dirtImage;
CP_Image enemyImage;

// Layout values for walls
float brickWidth, brickHeight;
float openingStart, openingWidth;
float rightWallStart;
float bottomY;

// Player state
int facingRight = 1;  // 1 = right, 0 = left
int lives = 3;
float iframes = 0.0f; // seconds of invulnerability after a hit

// Enemy system
#define MAX_ENEMIES 24
Enemy enemies[MAX_ENEMIES];
float enemySpawnTimer = 0.0f;     // seconds since last spawn
float enemySpawnEvery = 1.2f;     // seconds between spawns
int   spawnFromTopNext = 1;       // alternate top/bottom

// ---- Melee attack (SPACE) ----
float attackTimer = 0.0f;     // time left in the active swing
float attackCooldown = 0.30f;   // delay between swings
float attackCDTimer = 0.0f;     // cooldown timer
float attackRange = 90.0f;    // reach in front of player
float attackHeight = 60.0f;    // hitbox height
int   wasSpaceDown = 0;        // edge detector for SPACE

// ----------------------------------------------------------
//  HELPERS
// ----------------------------------------------------------
static int RectOverlap(float x1, float y1, float w1, float h1,
    float x2, float y2, float w2, float h2)
{
    return !(x1 + w1 <= x2 || x2 + w2 <= x1 || y1 + h1 <= y2 || y2 + h2 <= y1);
}

static void SpawnEnemy(float windowWidth, float windowHeight)
{
    // Size of enemy sprite + collider (tune to your art)
    float ew = 72.0f, eh = 72.0f;

    // find a free slot
    int idx = -1;
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) { idx = i; break; }
    }
    if (idx < 0) return; // pool full

    // spawn lane is the opening between the top/bottom walls
    float minX = openingStart + 8.0f;
    float maxX = rightWallStart - ew - 8.0f;
    if (maxX < minX) { // guard if layout values change
        minX = openingStart;
        maxX = openingStart + openingWidth - ew;
    }

    float x = minX + (float)rand() / (float)RAND_MAX * (maxX - minX);
    int fromTop = spawnFromTopNext;         // 1=top, 0=bottom
    spawnFromTopNext = !spawnFromTopNext;   // alternate

    enemies[idx].x = x;
    enemies[idx].y = fromTop ? -eh : windowHeight + eh;
    enemies[idx].w = ew;
    enemies[idx].h = eh;
    enemies[idx].speed = 2.5f + (float)rand() / (float)RAND_MAX * 2.0f; // 2.5..4.5 px/frame
    enemies[idx].dirY = fromTop ? +1 : -1;
    enemies[idx].active = 1;
}

// ----------------------------------------------------------
//  GAME LIFECYCLE
// ----------------------------------------------------------
void Game_Init(void)
{
    float windowWidth = CP_System_GetWindowWidth();
    float windowHeight = CP_System_GetWindowHeight();

    // Load image assets (adjust paths if yours differ)
    wallImage = CP_Image_Load("Assets/Graphics/wall.png");
    heartImage = CP_Image_Load("Assets/Graphics/heartfilled.png");
    playerImage = CP_Image_Load("Assets/Graphics/player.png");
    dirtImage = CP_Image_Load("Assets/Graphics/dirt.png");
    enemyImage = CP_Image_Load("Assets/Graphics/enemy.png"); // <- add enemy sprite

    // Initialize player
    player.x = windowWidth / 2.0f;
    player.y = windowHeight / 2.0f;
    player.width = 100.0f;
    player.height = 100.0f;
    player.speed = 5.0f;

    wallCount = 0;

    // Setup walls - Top left corner walls (brick pattern)
    brickWidth = windowWidth * 0.13f;
    brickHeight = windowHeight * 0.08f;
    float topWallY = brickHeight;
    float visualOffset = 15.0f;
    float newTopWallY = topWallY + visualOffset;

    walls[wallCount++] = (Wall){ 0,               newTopWallY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ brickWidth,      newTopWallY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ brickWidth * 2,  newTopWallY, brickWidth, brickHeight };

    // Top middle opening (no wall)
    openingStart = brickWidth * 3.0f;
    openingWidth = windowWidth * 0.23f;

    // Top right corner walls
    rightWallStart = openingStart + openingWidth;
    walls[wallCount++] = (Wall){ rightWallStart,                     newTopWallY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ rightWallStart + brickWidth,        newTopWallY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ rightWallStart + brickWidth * 2.0f, newTopWallY, brickWidth, brickHeight };

    // Bottom left corner walls
    bottomY = windowHeight - brickHeight * 2.0f;
    walls[wallCount++] = (Wall){ 0,               bottomY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ brickWidth,      bottomY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ brickWidth * 2,  bottomY, brickWidth, brickHeight };

    // Bottom right corner walls
    walls[wallCount++] = (Wall){ rightWallStart,                     bottomY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ rightWallStart + brickWidth,        bottomY, brickWidth, brickHeight };
    walls[wallCount++] = (Wall){ rightWallStart + brickWidth * 2.0f, bottomY, brickWidth, brickHeight };

    // Enemies / lives init
    for (int i = 0; i < MAX_ENEMIES; i++) enemies[i].active = 0;
    enemySpawnTimer = 0.0f;
    spawnFromTopNext = 1;
    lives = 3;
    iframes = 0.0f;

    // Attack state
    attackTimer = 0.0f;
    attackCDTimer = 0.0f;
    wasSpaceDown = 0;

    srand((unsigned)time(NULL));
}

void Game_Update(void)
{
    float windowWidth = CP_System_GetWindowWidth();
    float windowHeight = CP_System_GetWindowHeight();

    // Clear background with sandy color
    CP_Graphics_ClearBackground(CP_Color_Create(0xD7, 0x9B, 0x63, 255));

    // Reset movement each frame
    float moveX = 0.0f, moveY = 0.0f;

    // Handle input
    if (CP_Input_KeyDown(KEY_W) || CP_Input_KeyDown(KEY_UP))    moveY -= player.speed;
    if (CP_Input_KeyDown(KEY_S) || CP_Input_KeyDown(KEY_DOWN))  moveY += player.speed;
    if (CP_Input_KeyDown(KEY_A) || CP_Input_KeyDown(KEY_LEFT)) { moveX -= player.speed; facingRight = 0; }
    if (CP_Input_KeyDown(KEY_D) || CP_Input_KeyDown(KEY_RIGHT)) { moveX += player.speed; facingRight = 1; }

    // Proposed new positions
    float newX = player.x + moveX;
    float newY = player.y + moveY;

    // Clamp to screen
    if (newX < 0) newX = 0;
    if (newX + player.width > windowWidth) newX = windowWidth - player.width;
    if (newY < 0) newY = 0;
    if (newY + player.height > windowHeight) newY = windowHeight - player.height;

    // Collision X
    int canMoveX = 1;
    for (int i = 0; i < wallCount; i++) {
        if (RectOverlap(newX, player.y, player.width, player.height,
            walls[i].x, walls[i].y, walls[i].width + 1, walls[i].height + 1)) {
            canMoveX = 0; break;
        }
    }
    if (canMoveX) player.x = newX;

    // Collision Y
    int canMoveY = 1;
    for (int i = 0; i < wallCount; i++) {
        if (RectOverlap(player.x, newY, player.width, player.height,
            walls[i].x, walls[i].y, walls[i].width + 1, walls[i].height + 1)) {
            canMoveY = 0; break;
        }
    }
    if (canMoveY) player.y = newY;

    // Values for rendering
    float visualOffset = 15.0f;
    float newTopWallY = brickHeight + visualOffset;
    float bottomWallY = windowHeight - brickHeight * 2.0f;

    // ---- Dirt behind TOP-LEFT corner walls
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    for (int i = 0; i < wallCount; i++) {
        if (fabs(walls[i].y - newTopWallY) < 1.0f && walls[i].x < openingStart) {
            float dirtHeight = walls[i].height * 2.2f;
            float dirtY = walls[i].y - (dirtHeight - walls[i].height) - 15;
            CP_Image_Draw(dirtImage, walls[i].x, dirtY, walls[i].width, dirtHeight, 255);
        }
    }
    // ---- Dirt behind TOP-RIGHT corner walls
    for (int i = 0; i < wallCount; i++) {
        if (fabs(walls[i].y - newTopWallY) < 1.0f && walls[i].x >= rightWallStart) {
            float dirtHeight = walls[i].height * 2.2f;
            float dirtY = walls[i].y - (dirtHeight - walls[i].height) - 15;
            CP_Image_Draw(dirtImage, walls[i].x, dirtY, walls[i].width, dirtHeight, 255);
        }
    }
    // ---- Dirt behind BOTTOM-LEFT corner walls
    for (int i = 0; i < wallCount; i++) {
        if (fabs(walls[i].y - bottomWallY) < 1.0f && walls[i].x < openingStart) {
            float dirtHeight = walls[i].height * 2.2f;
            float dirtY = walls[i].y + walls[i].height - 60;
            CP_Image_Draw(dirtImage, walls[i].x, dirtY, walls[i].width, dirtHeight, 255);
        }
    }
    // ---- Dirt behind BOTTOM-RIGHT corner walls
    for (int i = 0; i < wallCount; i++) {
        if (fabs(walls[i].y - bottomWallY) < 1.0f && walls[i].x >= rightWallStart) {
            float dirtHeight = walls[i].height * 2.2f;
            float dirtY = walls[i].y + walls[i].height - 60;
            CP_Image_Draw(dirtImage, walls[i].x, dirtY, walls[i].width, dirtHeight, 255);
        }
    }

    // ---- Draw walls
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    for (int i = 0; i < wallCount; i++) {
        CP_Image_Draw(wallImage, walls[i].x, walls[i].y, walls[i].width + 1, walls[i].height + 1, 255);
    }

    // ---- ENEMY SPAWN/UPDATE/COLLISION
    float dt = CP_System_GetDt();
    if (dt < 0.0f) dt = 0.0f;

    // Attack timers
    if (attackTimer > 0.0f) attackTimer -= dt;
    if (attackCDTimer > 0.0f) attackCDTimer -= dt;

    // SPACE rising-edge detection (portable alternative to KeyTriggered)
    int spaceDownNow = CP_Input_KeyDown(KEY_SPACE);
    if (spaceDownNow && !wasSpaceDown && attackCDTimer <= 0.0f) {
        attackTimer = 0.12f;         // active frames
        attackCDTimer = attackCooldown;
    }
    wasSpaceDown = spaceDownNow;

    enemySpawnTimer += dt;
    if (enemySpawnTimer >= enemySpawnEvery) {
        SpawnEnemy(windowWidth, windowHeight);
        enemySpawnTimer = 0.0f;
    }
    if (iframes > 0.0f) iframes -= dt;

    float playerCenterX = player.x + player.width / 2.0f;
    float playerCenterY = player.y + player.height / 2.0f;
    float attackRadius = 190.0f; // Circle radius

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) continue;

        // move
        enemies[i].y += enemies[i].speed * enemies[i].dirY;

        // despawn when far offscreen
        if (enemies[i].y > windowHeight + enemies[i].h * 2 ||
            enemies[i].y < -enemies[i].h * 2) {
            enemies[i].active = 0;
            continue;
        }

        // ---- MELEE HIT CHECK (kill enemy if inside attack hitbox)
        if (attackTimer > 0.0f) {
            // Enemy center point
            float enemyCenterX = enemies[i].x + enemies[i].w / 2.0f;
            float enemyCenterY = enemies[i].y + enemies[i].h / 2.0f;

            // Distance from player to enemy
            float dx = enemyCenterX - playerCenterX;
            float dy = enemyCenterY - playerCenterY;
            float distance = sqrtf(dx * dx + dy * dy);

            if (distance <= attackRadius) {
                enemies[i].active = 0;  // kill enemy
                continue;
            }
        }
        // ---- Visualize circular attack range
        if (attackTimer > 0.0f) {
            int alpha = (int)(180.0f * (attackTimer / 0.12f));
            CP_Settings_Fill(CP_Color_Create(255, 200, 100, alpha));
            CP_Graphics_DrawCircle(playerCenterX, playerCenterY, attackRadius);
        }

        // draw
        CP_Image_Draw(enemyImage, enemies[i].x, enemies[i].y, enemies[i].w, enemies[i].h, 255);

        // ---- PLAYER DAMAGE CHECK (AABB)
        if (iframes <= 0.0f &&
            RectOverlap(player.x, player.y, player.width, player.height,
                enemies[i].x, enemies[i].y, enemies[i].w, enemies[i].h)) {
            lives -= 1;
            iframes = 0.9f;         // brief invulnerability
            enemies[i].active = 0;  // remove the one that hit
            if (lives <= 0) {
                // Hook up your death screen here if desired
                CP_Engine_SetNextGameState(Death_Init, Death_Update, Death_Exit);
            }
        }
    }

    // ---- Hearts UI (reflect lives)
    float heartSize = 70.0f;
    for (int i = 0; i < lives; i++) {
        float heartX = 40.0f + i * 80.0f;
        float heartY = 40.0f;
        CP_Image_Draw(heartImage, heartX - heartSize / 2.0f, heartY - heartSize / 2.0f, heartSize, heartSize, 255);
    }

    // ---- (Optional) visualize the attack hitbox for debugging
    // if (attackTimer > 0.0f) {
    //     CP_Settings_Fill(CP_Color_Create(255, 255, 255, 60));
    //     CP_Graphics_DrawRect(ax, ay, aw, ah);
    // }

    // ---- Draw player (flip by negative width when facing left)
    float drawX = player.x;
    float drawY = player.y;
    float drawW = player.width;
    float drawH = player.height;
    if (!facingRight) { drawX += player.width; drawW = -player.width; }
    CP_Image_Draw(playerImage, drawX, drawY, drawW, drawH, 255);
}

void Game_Exit(void)
{
    CP_Image_Free(wallImage);
    CP_Image_Free(heartImage);
    CP_Image_Free(playerImage);
    CP_Image_Free(dirtImage);
    CP_Image_Free(enemyImage);
}
