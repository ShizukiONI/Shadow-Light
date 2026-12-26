#pragma once
#include "DxLib.h"

//Player
bool CheckPlayerBlockCollision(VECTOR playerPos, int mapX, int mapY);
float CheckPlayerCollisionX(float nextX, float playerY);
float CheckPlayerCollisionY(float nextY, float playerX);
int CheckPlayerEnemyACollision();
bool CheckPlayerAttackEnemyCollision(int enemyIndex);
int CheckPlayerEnemyBCollision();
int CheckPlayerEnemyBBulletCollision();
bool CheckPlayerAttackEnemyBCollision(int enemyBIndex);


//EnemyA
bool CheckEnemyABlockCollision(VECTOR enemyApos, int mapX, int mapY);
float CheckEnemyACollisiomX(float nextX, float enemyAY, float currentX);
float CheckEnemyACollisionY(float nextY, float enamyAY, float currentY);

//EnemyB
bool CheckEnemyBBlockCollision(VECTOR enemyBpos, int mapX, int mapY);
float CheckEnemyBCollisionX(float nextX, float enemyBY, float currentX);
float CheckEnemyBCollisionY(float nextY, float enemyBY, float currentY);