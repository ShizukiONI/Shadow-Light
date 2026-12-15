#include "DxLib.h"
#include "math.h"
#include "EnemyBBullet.h"

EnemyBBulletData g_EnemyBBullet[ENEMY_B_BULLET_MAX];

void InitEnemyBBullet()
{
	for (int i = 0; i < ENEMY_B_BULLET_MAX; i++)
	{
		g_EnemyBBullet[i].active = false;
		g_EnemyBBullet[i].pos = VGet(0.0f, 0.0f, 0.0f);
		g_EnemyBBullet[i].velocity = VGet(0.0f, 0.0f, 0.0f);
	}
}

void CreateEnemyBBullet(VECTOR startPos, VECTOR targetPos)
{
	for (int i = 0; i < ENEMY_B_BULLET_MAX; i++)
	{
		if (g_EnemyBBullet[i].active)
		{
			continue;
		}

		g_EnemyBBullet[i].active = true;
		g_EnemyBBullet[i].pos = startPos;

		float x = targetPos.x - startPos.x;
		float y = targetPos.y - startPos.y;

		float distance = sqrtf(x * x + y * y);
		
		g_EnemyBBullet[i].velocity.x = x / distance * ENEMY_B_BULLET_SPEED;
		g_EnemyBBullet[i].velocity.y = y / distance * ENEMY_B_BULLET_SPEED;

		break;
	}
}

void UpdateEnemyBBullet()
{
	for (int i = 0; i < ENEMY_B_BULLET_MAX; i++)
	{
		if (!g_EnemyBBullet[i].active)
		{
			continue;
		}

		g_EnemyBBullet[i].pos.x += g_EnemyBBullet[i].velocity.x;
		g_EnemyBBullet[i].pos.y += g_EnemyBBullet[i].velocity.y;
	}
}

void DrawEnemyBBullet()
{
	for (int i = 0; i < ENEMY_B_BULLET_MAX; i++)
	{
		if (!g_EnemyBBullet[i].active)
		{
			continue;
		}

		DrawBox((int)g_EnemyBBullet[i].pos.x, (int)g_EnemyBBullet[i].pos.y,
			(int)(g_EnemyBBullet[i].pos.x + ENEMY_B_BULLET_WIDTH),
			(int)(g_EnemyBBullet[i].pos.y + ENEMY_B_BULLET_HEIGHT),
			GetColor(255, 0, 0), TRUE);
	}
}
