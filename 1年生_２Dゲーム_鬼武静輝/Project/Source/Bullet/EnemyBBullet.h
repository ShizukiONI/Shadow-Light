#pragma once
#include "DxLib.h"

#define ENEMY_B_BULLET_MAX (100)
#define ENEMY_B_BULLET_SPEED (5.0f)
#define ENEMY_B_BULLET_WIDTH (16)
#define ENEMY_B_BULLET_HEIGHT (16)

struct  EnemyBBulletData
{
	bool active;
	VECTOR pos;
	VECTOR velocity;
};

void InitEnemyBBullet();
void ResetEnemyBBullet();
void CreateEnemyBBullet(VECTOR startPos, VECTOR targetPos);
void UpdateEnemyBBullet();
void DrawEnemyBBullet();

extern EnemyBBulletData g_EnemyBBullet[ENEMY_B_BULLET_MAX];