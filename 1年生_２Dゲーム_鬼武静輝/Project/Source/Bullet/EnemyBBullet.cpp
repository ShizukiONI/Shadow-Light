#include "DxLib.h"
#include "math.h"
#include "EnemyBBullet.h"
#include "../Camera/Camera.h"
#include "../Map/MapChip.h"
#include "../Map/Block.h"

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

void ResetEnemyBBullet()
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
	BlockData* blocks = GetBlocks();

	for (int i = 0; i < ENEMY_B_BULLET_MAX; i++)
	{
		if (!g_EnemyBBullet[i].active)
		{
			continue;
		}

		g_EnemyBBullet[i].pos.x += g_EnemyBBullet[i].velocity.x;
		g_EnemyBBullet[i].pos.y += g_EnemyBBullet[i].velocity.y;
	
		for (int j = 0; j < BLOCK_MAX; j++)
		{
			if (!blocks[j].active)
			{
				continue;
			}

			float bulletLeft = g_EnemyBBullet[i].pos.x;
			float bulletTop = g_EnemyBBullet[i].pos.y;
			float bulletRight = bulletLeft + ENEMY_B_BULLET_WIDTH;
			float bulletBottom = bulletTop + ENEMY_B_BULLET_HEIGHT;
			float blockLeft = blocks[j].pos.x;
			float blockTop = blocks[j].pos.y;
			float blockRight = blockLeft + MAP_CHIP_WIDTH;
			float blockBottom = blockTop + MAP_CHIP_HEIGHT;

			if (bulletRight > blockLeft &&
				bulletLeft < blockRight &&
				bulletBottom > blockTop &&
				bulletTop < blockBottom)
			{
				g_EnemyBBullet[i].active = false;
				break;
			}
		}

		if (!g_EnemyBBullet[i].active)
		{
			continue;
		}

		if (g_EnemyBBullet[i].pos.x < 0 ||
			g_EnemyBBullet[i].pos.x > MAP_CHIP_X_NUM * MAP_CHIP_WIDTH ||
			g_EnemyBBullet[i].pos.y < 0 ||
			g_EnemyBBullet[i].pos.y > MAP_CHIP_Y_NUM * MAP_CHIP_HEIGHT)
		{
			g_EnemyBBullet[i].active = false;
		}
	}
}

void DrawEnemyBBullet()
{
	CameraData camera = GetCamera();

	for (int i = 0; i < ENEMY_B_BULLET_MAX; i++)
	{
		if (!g_EnemyBBullet[i].active)
		{
			continue;
		}
		
		

		DrawBox((int)((g_EnemyBBullet[i].pos.x - camera.pos.x) * CAMERA_ZOOM),
			(int)((g_EnemyBBullet[i].pos.y - camera.pos.y) * CAMERA_ZOOM),
			(int)((g_EnemyBBullet[i].pos.x + ENEMY_B_BULLET_WIDTH - camera.pos.x) * CAMERA_ZOOM),
			(int)((g_EnemyBBullet[i].pos.y + ENEMY_B_BULLET_HEIGHT - camera.pos.y) * CAMERA_ZOOM),
			GetColor(255, 0, 0), TRUE);
	}
}
