#include "cprocessing.h"
#include "utils.h"
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>
#include "death.h"   // jo page
#include "won.h"     // jo page
#include "pause.h"   // jo page
#include "load.h"    //loading screen
#include "wave.h"    //next-wave 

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
    int type;       // 0 = ghost, 1 = golem, 2 = spider
    int health;
} Enemy;

typedef struct {
    float x, y, w, h;
    int type;     // 0 = red, 1 = blue, 2 = green
    int active;
    float duration; // Time remaining before despawn
    float timer;
} Potion;

typedef struct {
    int totalFrames;
    int currentFrame;
    float frameTimer;
    float frameDuration;
    int isPlaying;
} Animation; // struct for animation

// Weapon stats struct
typedef struct {
    float attackRadius;
    float attackCooldown;
    float attackDuration;
} WeaponStats;

// Dirt collider struct
typedef struct {
    float x, y, w, h;
} Dirt;

// ----------------------------------------------------------
//  GLOBALS
// ----------------------------------------------------------
static float windowWidth;
static float windowHeight;

static CP_Font myFont;

Player player;
Wall walls[20];
int wallCount = 0;
int shouldResetGame = 0, weapon = 0;

int currentWave = 1;     // <-- START wave 1

// Dirt colliders
Dirt dirts[20];
int dirtCount = 0;

float topWallY;
float visualOffset;
float newTopWallY;

// Images
static CP_Image gameWallImage;
static CP_Image gameHeartImage;
static CP_Image gameDirtImage;
static CP_Image gameEnemyImage;
static CP_Image gameEnemyImage1;
static CP_Image gameEnemyImage2;
static CP_Image red_pot, blue_pot, green_pot;
static CP_Image sword_icon;

// Player animation frames for different weapons
static CP_Image swordHurtFrame[2];
static CP_Image daggerHurtFrame[2];
static CP_Image axeHurtFrame[2];
static CP_Image swordFrames[5];
static CP_Image daggerFrames[5];
static CP_Image axeFrames[5];
static CP_Image* currentWeaponFrames;

static int isHurt = 0;
static float hurtTimer = 0.0f;
static float hurtDuration = 0.3f;

// Audio
CP_Sound Hurt;
CP_Sound Hit;

// Weapon stats
WeaponStats currentWeaponStats;
static float baseAtkCD;
static float atkBoost;

// Player animation
Animation playerAnimation;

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
#define MAX_ENEMIES 3
Enemy enemies[MAX_ENEMIES];
float enemySpawnTimer = 0.0f;     // seconds since last spawn
float enemySpawnEvery = 1.2f;     // seconds between spawns (time between spawns)
int   spawnFromTopNext = 1;       // alternate top/bottom spawns

// Potion system
#define MAX_POTIONS 10
Potion potions[MAX_POTIONS];
float PotionActiveTimer = 0.0f;

// Potion Icon Colour
static CP_Color pIconCol;
static CP_Color pIconStrk;

// Powerup timers
float redPotionTimer = 0.0f;    // Red potion: decreased attack cooldown for 5 seconds
float greenPotionTimer = 0.0f;  // Green potion: increased immunity for 3 seconds
float bluePotionTimer = 0.0f;   // Blue potion: increased speed for 5 seconds

// ---- Melee attack (SPACE) ----// malee means combat fight 
float attackTimer = 0.0f;     // time left in the active swing
float attackCDTimer = 0.0f;   // cooldown timer
int   wasSpaceDown = 0;       // edge detector for SPACE

// --- Wave system: 3 waves (5, then 10, then 15 kills) --- 
int enemiesKilledThisWave = 0;    // kills in the current wave
int waveTargetKills = 5;          // target for current wave (5 -> 10 -> 15)
int waveDone = 0;                 // 1 once that wave is finished

static CP_Image bar[6];

// ----------------------------------------------------------
//  HELPERS
// ----------------------------------------------------------
static float RectOverlap(float x1, float y1, float w1, float h1,
    float x2, float y2, float w2, float h2)
{
    return !(x1 + w1 <= x2 || x2 + w2 <= x1 || y1 + h1 <= y2 || y2 + h2 <= y1);
}

static void ApplyWaveDifficulty(Enemy* enemy, int wave)
{
    // Base speed: 180-300 (from original: 180 + rand 0-120)
    float baseSpeed = 180.0f + (float)rand() / (float)RAND_MAX * 120.0f;

    // Scale speed by wave (Wave 1: 1.0x, Wave 2: 1.3x, Wave 3: 1.6x)
    float speedMultiplier = 1.0f + (wave - 1) * 0.3f;
    enemy->speed = baseSpeed * speedMultiplier;

    // Optional: Make enemies slightly larger in later waves (more threatening)
    float sizeMultiplier = 1.0f + (wave - 1) * 0.1f; // Wave 1: 1.0x, Wave 2: 1.1x, Wave 3: 1.2x
    enemy->w *= sizeMultiplier;
    enemy->h *= sizeMultiplier;

    // Set health based on wave (Wave 1: 1 hit, Wave 2: 2 hits, Wave 3: 3 hits)
    enemy->health = wave;
}

static void SpawnEnemy(float windowWidth, float windowHeight)
{
    // Stop spawning once the current wave is marked done
    if (waveDone)
        return;

    const float ew = 72.0f, eh = 72.0f;

    // Find a free enemy slot (cap by MAX_ENEMIES)
    int idx = -1;
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) { idx = i; break; }
    }
    if (idx < 0) return; // no free slot now

    // Spawn position within the lane
    float minX = openingStart + 8.0f;
    float maxX = rightWallStart - ew - 8.0f;
    if (maxX < minX) {
        minX = openingStart;
        maxX = openingStart + openingWidth - ew;
    }
    float x = minX + (float)rand() / (float)RAND_MAX * (maxX - minX);

    // Alternate top/bottom
    int fromTop = spawnFromTopNext;
    spawnFromTopNext = !spawnFromTopNext;

    enemies[idx].x = x;
    enemies[idx].y = fromTop ? -ew : windowHeight + eh;
    enemies[idx].w = ew;
    enemies[idx].h = eh;
    enemies[idx].speed = 180.0f + (float)rand() / (float)RAND_MAX * 120.0f;
    enemies[idx].type = rand() % 3;
    enemies[idx].active = 1;

    // Apply wave-based difficulty scaling
    ApplyWaveDifficulty(&enemies[idx], currentWave);
}

static void SpawnPotion(float x, float y)
{
    // 20% chance to drop a potion
    if ((rand() % 100) >= 20) return;

    // Find a free potion slot
    int idx = -1;
    for (int i = 0; i < MAX_POTIONS; i++) {
        if (!potions[i].active) { idx = i; break; }
    }
    if (idx < 0) return; // pool full

    // Randomly choose potion type (0=red, 1=blue, 2=green)
    int potionType = rand() % 3;

    potions[idx].x = x;
    potions[idx].y = y;
    potions[idx].w = 50.0f;
    potions[idx].h = 50.0f;
    potions[idx].type = potionType;
    potions[idx].active = 1;
    potions[idx].duration = 10.0f; // 10 seconds before despawn
}

static void DrawPotionIcons(float redPotionTimer, float bluePotionTimer, float greenPotionTimer)
{
    float iconX = 50.0f;
    float iconY = 200.0f;
    float iconSize = 64.0f;
    float iconPadding = 20.0f;
    int blinkSpeed = 10; // lower = faster blink

    // Array of potion data: {timer, image}
    struct {
        float timer;
        CP_Image image;
    } potions[] = {
        {redPotionTimer, red_pot},
        {bluePotionTimer, blue_pot},
        {greenPotionTimer, green_pot}
    };

    // Draw each active potion icon
    for (int i = 0; i < 3; i++) {
        if (potions[i].timer > 0.0f) {
            // Calculate blink alpha
            int blinkAlpha = (potions[i].timer <= 1.0f && (CP_System_GetFrameCount() / blinkSpeed) % 2 != 0)
                ? 0 : 255;

            // Draw background circle
            CP_Settings_Fill(pIconCol);
            CP_Settings_Stroke(pIconStrk);
            CP_Graphics_DrawCircle(iconX + 30.0f, iconY + 32.0f, 75.0f);

            // Draw potion image
            CP_Image_Draw(potions[i].image, iconX, iconY, iconSize, iconSize, blinkAlpha);
            //if (i = 0) {
            //    CP_Image_Draw(sword_icon, iconX + 30.0f, iconY - 30.0f, iconSize, iconSize, blinkAlpha);
            //}
            //else if (i = 1) {
            //    CP_Image_Draw(sword_icon, iconX + 30.0f, iconY - 30.0f, iconSize, iconSize, blinkAlpha);
            //}
            //else if (i = 2) {
            //    CP_Image_Draw(gameHeartImage, iconX + 30.0f, iconY - 30.0f, iconSize, iconSize, blinkAlpha);
            //}

            // Move Y position for next icon
            iconY += iconSize + iconPadding;
        }
    }
}

// Player animation helpers
static void StartPlayerAttack(void)
{
    playerAnimation.currentFrame = 1; // Start at frame 1 (skip idle frame 0)
    playerAnimation.frameTimer = 0.0f;
    playerAnimation.isPlaying = 1;
}

static void UpdatePlayerAnimation(void)
{
    if (!playerAnimation.isPlaying) {
        // when not attacking, show idle frame (frame 0)
        playerAnimation.currentFrame = 0;
        return;
    }

    float dt = CP_System_GetDt();
    playerAnimation.frameTimer += dt;

    if (playerAnimation.frameTimer >= playerAnimation.frameDuration) {
        playerAnimation.frameTimer = 0.0f;
        playerAnimation.currentFrame++;

        if (playerAnimation.currentFrame >= playerAnimation.totalFrames) {
            playerAnimation.currentFrame = 0; // Return to idle
            playerAnimation.isPlaying = 0; // Animation finished
        }
    }
}

static void DrawPlayer(void)
{
    float drawX = player.x;
    float drawY = player.y;
    float drawW = player.width;
    float drawH = player.height;

    if (!facingRight) {
        drawX += player.width;
        drawW = -player.width;
    }

    CP_Image* framesToUse = currentWeaponFrames;

    // If hurt, use hurt frames instead of normal frames
    if (isHurt) {
        if (weapon == 1) { // Sword
            framesToUse = swordHurtFrame;
        }
        else if (weapon == 2) { // Dagger
            framesToUse = daggerHurtFrame;
        }
        else if (weapon == 3) { // Axe
            framesToUse = axeHurtFrame;
        }

        // For hurt animation, alternate between frame 0 and 1 for flashing effect
        int frameIndex = ((int)(hurtTimer * 10.0f) % 2); // Flips between 0 and 1
        CP_Image_Draw(framesToUse[frameIndex], drawX, drawY, drawW, drawH, 255);
    }
    else {
        // Normal animation
        CP_Image_Draw(framesToUse[playerAnimation.currentFrame], drawX, drawY, drawW, drawH, 255);
    }
}

static int CollidesWithWalls(float x, float y, float w, float h)
{
    for (int i = 0; i < wallCount; i++)
    {
        if (RectOverlap(x, y, w, h,
            walls[i].x, walls[i].y,
            walls[i].width + 1, walls[i].height + 1))
        {
            return 1; // yes, collision
        }
    }
    return 0; // no collision
}

static int CollidesWithDirt(float x, float y, float w, float h)
{
    for (int i = 0; i < dirtCount; i++)
    {
        if (RectOverlap(x, y, w, h,
            dirts[i].x, dirts[i].y,
            dirts[i].w, dirts[i].h))
        {
            return 1; // yes, dirt collision
        }
    }
    return 0; // no collision
}

static int Blocked(float x, float y, float w, float h)
{
    return CollidesWithWalls(x, y, w, h) ||
        CollidesWithDirt(x, y, w, h);
}

static void DrawCooldownBar(void)
{
    if (attackCDTimer <= 0.0f) return; // No cooldown active

    // Calculate cooldown progress (0.0 to 1.0)
    float progress = 1.0f - (attackCDTimer / currentWeaponStats.attackCooldown);

    // Determine which frame to show based on progress
    int frameIndex = (int)(progress * 5.0f);
    if (frameIndex > 5) frameIndex = 5;
    if (frameIndex < 0) frameIndex = 0;

    // Position bar at player's feet (centered)
    float barWidth = 80.0f;
    float barHeight = 80.0f;
    float barX = player.x + (player.width - barWidth) / 2.0f;
    float barY = player.y + 90.0f;

    CP_Image_Draw(bar[frameIndex], barX, barY, barWidth, barHeight, 255);
}

// ----------------------------------------------------------
//  GAME LIFECYCLE
// ----------------------------------------------------------
void Game_Init(void)
{
    myFont = CP_Font_Load("Assets/Font/Micro5-Regular.ttf");
    CP_Font_Set(myFont);

    windowWidth = CP_System_GetWindowWidth() / 1.0f;
    windowHeight = CP_System_GetWindowHeight() / 1.0f;

    // Load image assets
    gameWallImage = CP_Image_Load("Assets/Graphics/Game/wall.png");
    gameHeartImage = CP_Image_Load("Assets/Graphics/Game/heart.png");
    gameDirtImage = CP_Image_Load("Assets/Graphics/Game/dirt.png");
    gameEnemyImage = CP_Image_Load("Assets/Graphics/Game/ghost.png");
    gameEnemyImage1 = CP_Image_Load("Assets/Graphics/Game/golem.png");
    gameEnemyImage2 = CP_Image_Load("Assets/Graphics/Game/spider.png");
    red_pot = CP_Image_Load("Assets/Graphics/Game/red.png");
    blue_pot = CP_Image_Load("Assets/Graphics/Game/blue.png");
    green_pot = CP_Image_Load("Assets/Graphics/Game/green.png");
    sword_icon = CP_Image_Load("Assets/Graphics/Game/Sword.png");


    // Audio
    Hurt = CP_Sound_Load("Assets/Audio/Hurt.wav");
    Hit = CP_Sound_Load("Assets/Audio/Hit.wav");

    // sword frames
    swordFrames[0] = CP_Image_Load("Assets/Graphics/Sword/swing0.png");
    swordFrames[1] = CP_Image_Load("Assets/Graphics/Sword/swing1.png");
    swordFrames[2] = CP_Image_Load("Assets/Graphics/Sword/swing2.png");
    swordFrames[3] = CP_Image_Load("Assets/Graphics/Sword/swing3.png");
    swordFrames[4] = CP_Image_Load("Assets/Graphics/Sword/swing4.png");

    // dagger frames
    daggerFrames[0] = CP_Image_Load("Assets/Graphics/Dagger/daggerSwing0.png");
    daggerFrames[1] = CP_Image_Load("Assets/Graphics/Dagger/daggerSwing1.png");
    daggerFrames[2] = CP_Image_Load("Assets/Graphics/Dagger/daggerSwing2.png");
    daggerFrames[3] = CP_Image_Load("Assets/Graphics/Dagger/daggerSwing3.png");
    daggerFrames[4] = CP_Image_Load("Assets/Graphics/Dagger/daggerSwing4.png");

    // axe frames
    axeFrames[0] = CP_Image_Load("Assets/Graphics/Axe/axeSwing0.png");
    axeFrames[1] = CP_Image_Load("Assets/Graphics/Axe/axeSwing1.png");
    axeFrames[2] = CP_Image_Load("Assets/Graphics/Axe/axeSwing2.png");
    axeFrames[3] = CP_Image_Load("Assets/Graphics/Axe/axeSwing3.png");
    axeFrames[4] = CP_Image_Load("Assets/Graphics/Axe/axeSwing4.png");

    // hurt frames
    axeHurtFrame[0] = CP_Image_Load("Assets/Graphics/Axe/axeSwing0.png");
    axeHurtFrame[1] = CP_Image_Load("Assets/Graphics/Axe/axeHurt.png");
    swordHurtFrame[0] = CP_Image_Load("Assets/Graphics/Sword/swing0.png");
    swordHurtFrame[1] = CP_Image_Load("Assets/Graphics/Sword/swordHurt.png");
    daggerHurtFrame[0] = CP_Image_Load("Assets/Graphics/Dagger/daggerSwing0.png");
    daggerHurtFrame[1] = CP_Image_Load("Assets/Graphics/Dagger/daggerHurt.png");

    bar[0] = CP_Image_Load("Assets/Graphics/Game/bar0.png");
    bar[1] = CP_Image_Load("Assets/Graphics/Game/bar1.png");
    bar[2] = CP_Image_Load("Assets/Graphics/Game/bar2.png");
    bar[3] = CP_Image_Load("Assets/Graphics/Game/bar3.png");
    bar[4] = CP_Image_Load("Assets/Graphics/Game/bar4.png");
    bar[5] = CP_Image_Load("Assets/Graphics/Game/bar5.png");

    // Set powerup icons
    pIconCol = CP_Color_Create(255, 255, 255, 150);
    pIconStrk = CP_Color_Create(0, 0, 0, 150);

    // Set weapon stats based on selected weapon
    if (weapon == 1) { // Sword
        currentWeaponStats.attackRadius = 190.0f;
        currentWeaponStats.attackCooldown = 0.5f;
        // for attack speed potion
        baseAtkCD = 0.5f;
        currentWeaponStats.attackDuration = 0.12f;
        currentWeaponFrames = swordFrames;
    }
    else if (weapon == 2) { // Dagger
        currentWeaponStats.attackRadius = 165.0f;  // Shorter range
        currentWeaponStats.attackCooldown = 0.4f; // Faster attacks
        // for attack speed potion
        baseAtkCD = 0.4f;
        currentWeaponStats.attackDuration = 0.08f; // Quicker animation
        currentWeaponFrames = daggerFrames;
    }
    else if (weapon == 3) { // Axe
        currentWeaponStats.attackRadius = 200.0f;  // Longer range
        currentWeaponStats.attackCooldown = 0.60f; // Slower attacks
        // for attack speed potion
        baseAtkCD = 0.60f;
        currentWeaponStats.attackDuration = 0.15f; // Slower animation
        currentWeaponFrames = axeFrames;
    }
    else { // Default to sword if weapon is not set
        currentWeaponStats.attackRadius = 200.0f;
        currentWeaponStats.attackCooldown = 0.40f;
        // for attack speed potion
        baseAtkCD = 0.40f;
        currentWeaponStats.attackDuration = 0.12f;
        currentWeaponFrames = swordFrames;
    }

    // buffer for red rotion
    atkBoost = baseAtkCD * 0.3f;

    // Initialize player animation
    playerAnimation.totalFrames = 5;
    playerAnimation.currentFrame = 0; // Start with idle frame
    playerAnimation.frameDuration = currentWeaponStats.attackDuration / 4.0f;
    playerAnimation.isPlaying = 0;

    static int firstTime = 1;
    if (firstTime || shouldResetGame) {
        firstTime = 0;

        // Initialize player - SCALED 2x (assuming original swing0.png is 80x80)
        player.x = windowWidth / 2.0f;
        player.y = windowHeight / 2.0f;
        player.width = 160.0f;  // 2x scale (80 * 2)
        player.height = 160.0f; // 2x scale (80 * 2)
        player.speed = 5.0f;
        wallCount = 0;
        dirtCount = 0;

        // Setup walls - Top left corner walls (brick pattern)
        brickWidth = windowWidth * 0.13f;
        brickHeight = windowHeight * 0.08f;
        topWallY = brickHeight;
        visualOffset = 15.0f;
        newTopWallY = topWallY + visualOffset;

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

        // Powerup timers
        redPotionTimer = 0.0f;
        greenPotionTimer = 0.0f;
        bluePotionTimer = 0.0f;

        // Wave system setup (depends on currentWave)
        enemiesKilledThisWave = 0;
        waveDone = 0;
        if (currentWave == 1) {
            waveTargetKills = 5;
            enemySpawnEvery = 1.2f;  // Original spawn rate
        }
        else if (currentWave == 2) {
            waveTargetKills = 10;
            enemySpawnEvery = 0.9f;  // 25% faster spawns
        }
        else {
            waveTargetKills = 15;
            enemySpawnEvery = 0.7f;  // 42% faster spawns
        }

        srand((unsigned)time(NULL));

        isHurt = 0;
        hurtTimer = 0.0f;
    }
    shouldResetGame = 1;
}

void Game_Update(void)
{
    CP_Settings_Stroke(CP_Color_Create(136, 79, 0, 255));
    CP_Settings_StrokeWeight(5.0f);

    //esc popup
    if (CP_Input_KeyTriggered(KEY_ESCAPE)) {
        CP_Engine_SetNextGameState(Pause_Init, Pause_Update, Pause_Exit);
    }

    //test for win game state (debug)
    if (CP_Input_KeyTriggered('M')) {
        CP_Engine_SetNextGameState(Won_Init, Won_Update, Won_Exit);
    }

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

    // Use Blocked() to check both walls and dirt
    if (!Blocked(newX, player.y, player.width, player.height))
        player.x = newX;

    if (!Blocked(player.x, newY, player.width, player.height))
        player.y = newY;

    // Create dirt colliders for the corner walls (so dirt is both drawn and collidable)
    for (int i = 0; i < wallCount; i++) {
        // top-left and top-right dirt
        if (fabs(walls[i].y - newTopWallY) < 1.0f && (walls[i].x < openingStart || walls[i].x >= rightWallStart)) {
            float dirtHeight = walls[i].height * 2.2f;
            float dirtY = walls[i].y - (dirtHeight - walls[i].height) - 15;
            if (dirtCount < 20) {
                dirts[dirtCount++] = (Dirt){ walls[i].x, dirtY, walls[i].width, dirtHeight };
            }
        }
        // bottom-left and bottom-right dirt
        if (fabs(walls[i].y - bottomY) < 1.0f && (walls[i].x < openingStart || walls[i].x >= rightWallStart)) {
            float dirtHeight = walls[i].height * 2.2f;
            float dirtY = walls[i].y + walls[i].height - 60;
            if (dirtCount < 20) {
                dirts[dirtCount++] = (Dirt){ walls[i].x, dirtY, walls[i].width, dirtHeight };
            }
        }
    }
    // Values for rendering
    float visualOffset = 15.0f;
    float newTopWallY = brickHeight + visualOffset;
    float bottomWallY = windowHeight - brickHeight * 2.0f;

    // ---- Draw dirt (now stored in dirts[] so dirt has colliders)
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    for (int i = 0; i < dirtCount; i++) {
        CP_Image_Draw(gameDirtImage, dirts[i].x, dirts[i].y, dirts[i].w, dirts[i].h, 255);
    }

    // ---- Draw walls
    CP_Settings_ImageMode(CP_POSITION_CORNER);
    for (int i = 0; i < wallCount; i++) {
        CP_Image_Draw(gameWallImage, walls[i].x, walls[i].y, walls[i].width + 1, walls[i].height + 1, 255);
    }

    // ---- ENEMY SPAWN/UPDATE/COLLISION
    float dt = CP_System_GetDt();
    if (dt < 0.0f) dt = 0.0f;

    // Attack timers - use weapon-specific values
    if (attackTimer > 0.0f) attackTimer -= dt;
    if (attackCDTimer > 0.0f) attackCDTimer -= dt;

    // SPACE rising-edge detection (portable alternative to KeyTriggered)
    int spaceDownNow = CP_Input_KeyDown(KEY_SPACE);
    if (spaceDownNow && !wasSpaceDown && attackCDTimer <= 0.0f) {
        attackTimer = currentWeaponStats.attackDuration;         // Use weapon-specific duration
        attackCDTimer = currentWeaponStats.attackCooldown;       // Use weapon-specific cooldown
        StartPlayerAttack();         // Start the player attack animation
        CP_Sound_Play(Hit);
    }
    wasSpaceDown = spaceDownNow;

    // Update Powerup Timers
    if (redPotionTimer > 0.0f) {
        redPotionTimer -= dt;
        if (redPotionTimer <= 0.0f) {
            currentWeaponStats.attackDuration = baseAtkCD;
            /*attackCDTimer = baseAtkCD;*/ // Reeset to nomal attack cooldown
        }
    }

    if (greenPotionTimer > 0.0f) {
        greenPotionTimer -= dt;
    }

    if (bluePotionTimer > 0.0f) {
        bluePotionTimer -= dt;
        if (bluePotionTimer <= 0.0f) {
            player.speed = 5.0f; // Reset to normal speed
        }
    }

    // potion update & collision
    for (int i = 0; i < MAX_POTIONS; i++) {
        if (!potions[i].active) continue;

        // Countdown lifetime
        potions[i].duration -= dt;
        if (potions[i].duration <= 0.0f) {
            potions[i].active = 0; // Despawn potion
            continue;
        }

        // Draw potion based on type
        CP_Image potionImage;
        if (potions[i].type == 0) potionImage = red_pot;
        else if (potions[i].type == 1) potionImage = blue_pot;
        else potionImage = green_pot;

        CP_Image_Draw(potionImage, potions[i].x, potions[i].y, potions[i].w, potions[i].h, 255);

        // Check collision with player
        if (RectOverlap(player.x, player.y, player.width, player.height,
            potions[i].x, potions[i].y, potions[i].w, potions[i].h)) {

            // Apply potion effect based on type
            if (potions[i].type == 0) { // Red potion - decreased attack cooldown for 5 seconds
                redPotionTimer = 3.0f;
                // currentWeaponStats.attackCooldown = baseAtkCD;
                currentWeaponStats.attackDuration = atkBoost; // 20% faster attacks
            }
            else if (potions[i].type == 1) { // Blue potion - increased speed for 5 seconds
                bluePotionTimer = 5.0f;
                player.speed = 6.5f; // 30% faster movement
            }
            else if (potions[i].type == 2) { // Green potion - immunity for 3 seconds
                greenPotionTimer = 3.0f;
            }

            potions[i].active = 0; // Remove potion
        }
    }

    // Update player animation with weapon-specific timing
    playerAnimation.frameDuration = currentWeaponStats.attackDuration / 4.0f;
    UpdatePlayerAnimation();

    enemySpawnTimer += dt;
    if (enemySpawnTimer >= enemySpawnEvery) {
        SpawnEnemy(windowWidth, windowHeight);
        enemySpawnTimer = 0.0f;
    }

    // Update iframes (use green potion timer if active for extended immunity)
    if (greenPotionTimer > 0.0f) {
        iframes = 0.1f; // Keep immunity active while green potion is active
    }
    else if (iframes > 0.0f) {
        iframes -= dt;
    }

    float playerCenterX = player.x + player.width / 2.0f;
    float playerCenterY = player.y + player.height / 2.0f;

    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (!enemies[i].active) continue;

        // Calculate direction to player
        float ex = enemies[i].x + enemies[i].w * 0.5f;
        float ey = enemies[i].y + enemies[i].h * 0.5f;
        float px = player.x + player.width * 0.5f;
        float py = player.y + player.height * 0.5f;

        // Direction to player
        float dx = px - ex;
        float dy = py - ey;
        float len = sqrtf(dx * dx + dy * dy);

        if (len > 0.0001f) {
            dx /= len;   // normalize
            dy /= len;

            // Calculate proposed new position
            float newEnemyX = enemies[i].x + dx * enemies[i].speed * dt;
            float newEnemyY = enemies[i].y + dy * enemies[i].speed * dt;

            if (!Blocked(newEnemyX, enemies[i].y, enemies[i].w, enemies[i].h))
                enemies[i].x = newEnemyX;

            if (!Blocked(enemies[i].x, newEnemyY, enemies[i].w, enemies[i].h))
                enemies[i].y = newEnemyY;
        }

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
            distance += 70.0f;

            // Use weapon-specific attack radius
            if (distance <= currentWeaponStats.attackRadius) {
                enemies[i].health--;  //reduce health instd of instant kill

                if (enemies[i].health <= 0) {
                    enemies[i].active = 0;          // kill enemy
                    enemiesKilledThisWave++;        // count kill

                    // --- Wave progression ---
                    if (!waveDone && enemiesKilledThisWave >= waveTargetKills) {
                        // Finished the current wave
                        if (currentWave < 3) {
                            // Wave 1 -> 2 or Wave 2 -> 3:
                            currentWave++;
                            waveDone = 1;
                            CP_Engine_SetNextGameState(Wave_Init, Wave_Update, Wave_Exit);
                            return; // stop Game_Update this frame
                        }
                        else {
                            // Finished Wave 3: go to Won
                            waveDone = 1;
                            CP_Engine_SetNextGameState(Won_Init, Won_Update, Won_Exit);
                            currentWave = 1;
                            return; // stop Game_Update this frame
                        }
                    }
                    SpawnPotion(enemies[i].x + enemies[i].w / 2.0f - 25.0f,
                        enemies[i].y + enemies[i].h / 2.0f - 25.0f);

                }

                continue;
            }
        }

        // ---- Visualize circular attack range with weapon-specific radius
        if (attackTimer > 0.0f) {
            int alpha = (int)(180.0f * (attackTimer / currentWeaponStats.attackDuration));
            CP_Settings_Fill(CP_Color_Create(255, 200, 100, alpha));
            CP_Graphics_DrawCircle(playerCenterX, playerCenterY, currentWeaponStats.attackRadius);
        }

        // draw enemy based on type
        CP_Image currentEnemyImage = gameEnemyImage;
        if (enemies[i].type == 0) {
            currentEnemyImage = gameEnemyImage;
        }
        else if (enemies[i].type == 1) {
            currentEnemyImage = gameEnemyImage1;
        }
        else {
            currentEnemyImage = gameEnemyImage2;
        }
        CP_Image_Draw(currentEnemyImage, enemies[i].x, enemies[i].y, enemies[i].w, enemies[i].h, 255);

        // ---- PLAYER DAMAGE CHECK (AABB)

        float shrink = 40.0f;
        if (iframes <= 0.0f &&
            RectOverlap(player.x + shrink, player.y + shrink,
                player.width - shrink * 2, player.height - shrink * 2.5,
                enemies[i].x, enemies[i].y,
                enemies[i].w, enemies[i].h)) {
            lives -= 1;
            iframes = 0.9f;         // brief invulnerability
            isHurt = 1;
            hurtTimer = hurtDuration;
            enemies[i].active = 0;  // remove the one that hit
            CP_Sound_Play(Hurt);
            if (lives <= 0) {
                CP_Engine_SetNextGameState(Death_Init, Death_Update, Death_Exit);
            }
        }
    }

    if (isHurt) {
        hurtTimer -= dt;
        if (hurtTimer <= 0.0f) {
            isHurt = 0; // End hurt animation
        }
    }

    // ---- Hearts UI (reflect lives)
    float heartSize = 70.0f;
    for (int i = 0; i < lives; i++) {
        float heartX = 40.0f + i * 80.0f;
        float heartY = 40.0f;
        CP_Image_Draw(gameHeartImage, heartX - heartSize / 2.0f, heartY - heartSize / 2.0f, heartSize, heartSize, 255);
    }

    // ---- Enemy Kill Counter & Wave Info (near hearts)
    char killText[64];
    snprintf(killText, sizeof(killText), "%d/%d Enemies", enemiesKilledThisWave, waveTargetKills);

    // Set text alignment and size
    CP_Settings_TextAlignment(CP_TEXT_ALIGN_H_LEFT, CP_TEXT_ALIGN_V_TOP);
    CP_Settings_TextSize(50.0f);

    // Draw black outline for better visibility
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
    CP_Font_DrawText(killText, 302.0f, 38.0f);

    // Draw white text on top
    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
    CP_Font_DrawText(killText, 300.0f, 40.0f);

    // ---- Wave Indicator (below kill counter)
    char waveText[32];
    snprintf(waveText, sizeof(waveText), "Wave %d", currentWave);

    CP_Settings_TextSize(40.0f);  // Slightly smaller text

    // Draw black outline
    CP_Settings_Fill(CP_Color_Create(0, 0, 0, 255));
    CP_Font_DrawText(waveText, 302.0f, -0.5f);

    // Draw white text on top
    CP_Settings_Fill(CP_Color_Create(255, 255, 255, 255));
    CP_Font_DrawText(waveText, 300.0f, -1.0f);

    // ---- Draw Powerup Icons
    DrawPotionIcons(redPotionTimer, bluePotionTimer, greenPotionTimer);

    // ---- Draw player
    DrawCooldownBar();
    DrawPlayer();
}

void Game_Exit(void)
{
    CP_Image_Free(gameWallImage);
    CP_Image_Free(gameHeartImage);
    CP_Image_Free(gameDirtImage);
    CP_Image_Free(gameEnemyImage);
    CP_Image_Free(gameEnemyImage1);
    CP_Image_Free(gameEnemyImage2);
    CP_Image_Free(sword_icon);
    CP_Image_Free(red_pot);
    CP_Image_Free(blue_pot);
    CP_Image_Free(green_pot);

    for (int i = 0; i < MAX_POTIONS; i++) {
        potions[i].active = 0;
    }

    for (int i = 0; i < 5; i++) {
        CP_Image_Free(swordFrames[i]);
        CP_Image_Free(daggerFrames[i]);
        CP_Image_Free(axeFrames[i]);
    }
    CP_Settings_ImageMode(CP_POSITION_CENTER);

    // clear dirt
    dirtCount = 0;
}
