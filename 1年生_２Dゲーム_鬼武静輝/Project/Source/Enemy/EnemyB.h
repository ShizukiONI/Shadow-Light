#pragma once
#include "DxLib.h"
#include "../Animation/Animation.h"

#define ENEMY_B_MAX (100)
#define ENEMY_B_MAP_MAX (100)
#define ENEMY_B_MAX_HP (2)
#define ENEMY_B_WIDTH (80)
#define ENEMY_B_HEIGHT (80)
#define ENEMY_B_HIT_WIDTH (25)
#define ENEMY_B_HIT_HEIGHT (25)
#define ENEMY_B_GRAVITY (0.5f)
#define ENEMY_B_SPEED (2.0f)
#define ENEMY_B_FLOAT_SPEED (0.01f)
#define ENEMY_B_FLOAT_HEIGHT (50.0f)
#define ENEMY_B_DETECT_RANGE (80.0f)
#define ENEMY_B_ATTACK_INTERVAL (120)

enum EnemyBAnimationType
{
    ENEMY_B_ANIM_IDLE,
    ENEMY_B_ANIM_MOVE,
    ENEMY_B_ANIM_ATTACK,
    ENEMY_B_ANIM_MAX,
    ENEMY_B_ANIM_NONE = -1
};

struct EnemyBdata
{
    int hp;
    int hitStopTimer;
    int attackTimer;
    bool isBulletFired;
    bool isTurn;
    bool active;
    VECTOR pos;
    VECTOR startPos;
    float velocityX;
    float velocityY;

    float startY;
    float floatTimer;
    VECTOR floatDirection;

    AnimationData animation[ENEMY_B_ANIM_MAX];
    EnemyBAnimationType playAnim;
};

extern EnemyBdata g_EnemyB[ENEMY_B_MAX];
extern int g_EnemyBMapCount;

void InitEnemyB();
void LoadEnemyB();
void LoadEnemyBMap();
void StartEnemyB();
void ResetEnemyB();
void UpdateEnemyB();
void DrawEnemyB();
void FinEnemyB();
void StartEnemyBAnimation(int enemyIndex, EnemyBAnimationType anim);