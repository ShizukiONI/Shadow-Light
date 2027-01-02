#include "EnemyB.h"
#include "../Bullet/EnemyBBullet.h"
#include "../Collision/Collision.h"
#include "../Player/Player.h"
#include "../Map/MapChip.h"
#include "../Map/MapManager.h"
#include "../Camera/Camera.h"
#include "math.h"

EnemyBdata g_EnemyB[ENEMY_B_MAX];

int g_EnemyBMapCount = 0;

struct EnemyBAnimationParam
{
    int interval;
    int frameNum;
    int frameWidth;
    int frameHeight;
};

const EnemyBAnimationParam ENEMY_B_ANIM_PARAM[ENEMY_B_ANIM_MAX] =
{
    { 12, 9, 128, 128 }, // IDLE
    { 12, 6, 128, 128 }, // MOVE
    { 12, 9, 128, 128 }, // ATTACK
};

void UpdateEnemyBAnimation(int enemyIndex);

void InitEnemyB()
{
    for (int i = 0; i < ENEMY_B_MAX; i++)
    {
        g_EnemyB[i].hp = ENEMY_B_MAX_HP;
        g_EnemyB[i].hitStopTimer = 0;
        g_EnemyB[i].attackTimer = 0;
        g_EnemyB[i].isTurn = false;
        g_EnemyB[i].velocityX = 0.0f;
        g_EnemyB[i].velocityY = 0.0f;
        g_EnemyB[i].active = false;
        g_EnemyB[i].pos = VGet(0.0f, 0.0f, 0.0f);
        g_EnemyB[i].startY = 0.0f;
        g_EnemyB[i].floatTimer = 0.0f;

        for (int j = 0; j < ENEMY_B_ANIM_MAX; j++)
        {
            InitAnimation(&g_EnemyB[i].animation[j]);
        }

        g_EnemyB[i].playAnim = ENEMY_B_ANIM_NONE;
    }
}

void LoadEnemyB()
{
    LoadEnemyBMap();

    g_EnemyB->animation[ENEMY_B_ANIM_IDLE].handle = LoadGraph("Data/Enemy/EnemyB/EnemyB_Idle.png");
    g_EnemyB->animation[ENEMY_B_ANIM_IDLE].invertedhandle = LoadGraph("Data/Enemy/EnemyB/EnemyB_Idle.png");
    GraphFilter(g_EnemyB->animation[ENEMY_B_ANIM_IDLE].invertedhandle, DX_GRAPH_FILTER_INVERT);

    g_EnemyB->animation[ENEMY_B_ANIM_MOVE].handle = LoadGraph("Data/Enemy/EnemyB/EnemyB_EnemyB_Move.png");
    g_EnemyB->animation[ENEMY_B_ANIM_MOVE].invertedhandle = LoadGraph("Data/Enemy/EnemyB/EnemyB_EnemyB_Move.png");
    GraphFilter(g_EnemyB->animation[ENEMY_B_ANIM_MOVE].invertedhandle, DX_GRAPH_FILTER_INVERT);

    g_EnemyB->animation[ENEMY_B_ANIM_ATTACK].handle = LoadGraph("Data/Enemy/EnemyB/EnemyB_Attack1.png");
    g_EnemyB->animation[ENEMY_B_ANIM_ATTACK].invertedhandle = LoadGraph("Data/Enemy/EnemyB/EnemyB_Attack1.png");
    GraphFilter(g_EnemyB->animation[ENEMY_B_ANIM_ATTACK].invertedhandle, DX_GRAPH_FILTER_INVERT);

    for (int i = 1; i < g_EnemyBMapCount; i++)
    {
        for (int j = 0; j < ENEMY_B_ANIM_MAX; j++)
        {
            g_EnemyB[i].animation[j].handle =
                g_EnemyB[0].animation[j].handle;

            g_EnemyB[i].animation[j].invertedhandle =
                g_EnemyB[0].animation[j].invertedhandle;
        }
    }
}

void LoadEnemyBMap()
{
    FILE* fp;
    char filePath[128];

    sprintf_s(filePath, sizeof(filePath), "Data/Map/Stage%d/LightMap.bin");

    if (fopen_s(&fp, filePath, "rb") != 0)return;

    g_EnemyBMapCount = 0;

    for (int i = 0; i < MAP_CHIP_Y_NUM; i++)
    {
        for (int j = 0; j < MAP_CHIP_X_NUM; j++)
        {
            int map = fgetc(fp);

            if (map == 4 && g_EnemyBMapCount < ENEMY_B_MAX)
            {
                g_EnemyB[g_EnemyBMapCount].hitStopTimer = 0;
                g_EnemyB[g_EnemyBMapCount].active = true;
                g_EnemyB[g_EnemyBMapCount].pos = VGet(j * MAP_CHIP_WIDTH, i * MAP_CHIP_HEIGHT, 0.0f);
                g_EnemyB[g_EnemyBMapCount].startPos = g_EnemyB[g_EnemyBMapCount].pos;
                g_EnemyB[g_EnemyBMapCount].startY = g_EnemyB[g_EnemyBMapCount].pos.y;
                g_EnemyB[g_EnemyBMapCount].floatDirection = VGet(0.0f, 1.0f, 0.0f);

                g_EnemyBMapCount++;
            }
        }
    }

    for (int i = 0; i < g_EnemyBMapCount; i++)
    {
        g_EnemyB[i].playAnim = ENEMY_B_ANIM_NONE;

        for (int j = 0; j < ENEMY_B_ANIM_MAX; j++)
        {
            InitAnimation(&g_EnemyB[i].animation[j]);
        }
    }

    fclose(fp);
}

void StartEnemyB()
{
    for (int i = 0; i < g_EnemyBMapCount; i++)
    {
        StartEnemyBAnimation(i, ENEMY_B_ANIM_IDLE);
    }
}

void ResetEnemyB()
{
    for (int i = 0; i < g_EnemyBMapCount; i++)
    {
        g_EnemyB[i].active = true;
        g_EnemyB[i].pos = g_EnemyB[i].startPos;

        g_EnemyB[i].hp = ENEMY_B_MAX_HP;
        g_EnemyB[i].hitStopTimer = 0;
        g_EnemyB[i].attackTimer = 0;

        g_EnemyB[i].isTurn = false;
        g_EnemyB[i].velocityX = 0.0f;
        g_EnemyB[i].velocityY = 0.0f;

        g_EnemyB[i].startY = g_EnemyB[i].startPos.y;
        g_EnemyB[i].floatTimer = 0.0f;
        g_EnemyB[i].floatDirection = VGet(0.0f, 1.0f, 0.0f);

        g_EnemyB[i].isBulletFired = false;

        StartEnemyBAnimation(i, ENEMY_B_ANIM_IDLE);
    }
}

void UpdateEnemyB()
{
    for (int i = 0; i < g_EnemyBMapCount; i++)
    {
        if (!g_EnemyB[i].active)
        {
            continue;
        }

        EnemyBdata* enemyB = &g_EnemyB[i];

        if (enemyB->hitStopTimer > 0)
        {
            enemyB->hitStopTimer--;
            continue;
        }

        enemyB->floatTimer += ENEMY_B_FLOAT_SPEED * enemyB->floatDirection.y;

        float nextY = enemyB->startY
            + sinf(enemyB->floatTimer) * ENEMY_B_FLOAT_HEIGHT;


        // ブロックとの衝突判定
        float afterY = CheckEnemyBCollisionY(nextY,enemyB->pos.x,enemyB->pos.y);

        if (afterY != nextY)
        {
            enemyB->floatDirection.y *= -1.0f;
        }

        enemyB->pos.y = afterY;

        PlayerData player = GetPlayer();

        VECTOR direction;

        direction.x = player.pos.x - enemyB->pos.x;
        direction.y = player.pos.y - enemyB->pos.y;
        direction.z = 0.0f;

        float distance = sqrtf(direction.x * direction.x +direction.y * direction.y);


        if (distance <= ENEMY_B_DETECT_RANGE)
        {
            if (enemyB->attackTimer > 0)
            {
                enemyB->attackTimer--;
            }
            else
            {
               /* VECTOR startPos;
                startPos.x = enemyB->pos.x + MAP_CHIP_WIDTH / 2.0f;
                startPos.y = enemyB->pos.y + MAP_CHIP_HEIGHT / 2.0f;
                startPos.z = 0.0f;

                CreateEnemyBBullet(startPos, player.pos);*/

                StartEnemyBAnimation(i, ENEMY_B_ANIM_ATTACK);

                enemyB->isBulletFired = false;

                enemyB->attackTimer = ENEMY_B_ATTACK_INTERVAL;
            }
        }
        else
        {
            enemyB->attackTimer = 0;

            StartEnemyBAnimation(i, ENEMY_B_ANIM_IDLE);
        }

        UpdateEnemyBAnimation(i);
    }
}

void DrawEnemyB()
{
    CameraData camera = GetCamera();

    for (int i = 0; i < g_EnemyBMapCount; i++)
    {
        EnemyBdata* enemyB = &g_EnemyB[i];

        if (!enemyB->active)
        {
            continue;
        }

        // 索敵範囲の中心座標（画面座標）
        float detectX = (enemyB->pos.x + MAP_CHIP_WIDTH / 2.0f - camera.pos.x) * CAMERA_ZOOM;
        float detectY = (enemyB->pos.y + MAP_CHIP_HEIGHT / 2.0f - camera.pos.y) * CAMERA_ZOOM;

        // 索敵範囲を四角で表示
        float detectSize = ENEMY_B_DETECT_RANGE * CAMERA_ZOOM;

        DrawBox(
            (int)(detectX - detectSize),
            (int)(detectY - detectSize),
            (int)(detectX + detectSize),
            (int)(detectY + detectSize),
            GetColor(0, 255, 0),
            FALSE
        );

        EnemyBAnimationType animType = enemyB->playAnim;

        AnimationData* animData = &enemyB->animation[animType];

        float drawX = enemyB->pos.x + (MAP_CHIP_WIDTH - ENEMY_B_WIDTH) / 2.0f;
        float drawY = enemyB->pos.y + (MAP_CHIP_HEIGHT - ENEMY_B_HEIGHT) / 2.0f;

        if (animType == ENEMY_B_ANIM_ATTACK)
        {
            DrawFormatString(
                20, 60,
                GetColor(255, 255, 0),
                "Handle:%d Frame:%d Active:%d",
                animData->handle,
                animData->nowFrame,
                animData->active
            );
        }

        DrawAnimation(animData, (drawX - camera.pos.x) * CAMERA_ZOOM,
                                (drawY - camera.pos.y) * CAMERA_ZOOM,
             enemyB->isTurn ,false, CAMERA_ZOOM * (ENEMY_B_WIDTH / 128.0f), CAMERA_ZOOM * (ENEMY_B_HEIGHT / 128.0f));

        float hpX = (drawX - camera.pos.x) * CAMERA_ZOOM;
        float hpY = (drawY - camera.pos.y) * CAMERA_ZOOM;

        DrawFormatString((int)hpX + 50, (int)hpY + 22, GetColor(255, 0, 0), "HP:%d", enemyB->hp);
        
        // 当たり判定の位置とサイズ
        float hitX = (ENEMY_B_WIDTH - ENEMY_B_HIT_WIDTH) / 2.0f;
        float hitY = (ENEMY_B_HEIGHT - ENEMY_B_HIT_HEIGHT) / 2.0f;

        // 画面上の当たり判定の座標
        float boxLeft = (enemyB->pos.x +(MAP_CHIP_WIDTH - ENEMY_B_WIDTH) / 2.0f + hitX - camera.pos.x) * CAMERA_ZOOM;
        float boxTop = (enemyB->pos.y + (MAP_CHIP_HEIGHT - ENEMY_B_HEIGHT) / 2.0f + hitY - camera.pos.y) * CAMERA_ZOOM;
        float boxRight = boxLeft + ENEMY_B_HIT_WIDTH * CAMERA_ZOOM;
        float boxBottom = boxTop + ENEMY_B_HIT_HEIGHT * CAMERA_ZOOM;

        DrawBox((int)boxLeft, (int)boxTop, (int)boxRight, (int)boxBottom, GetColor(255, 0, 0), FALSE);
    }
}

void FinEnemyB()
{
}

void StartEnemyBAnimation(int enemyIndex, EnemyBAnimationType anim)
{
    EnemyBdata* enemyB = &g_EnemyB[enemyIndex];

    if (anim == enemyB->playAnim)return;

    enemyB->playAnim = anim;

    AnimationData* animData = &enemyB->animation[anim];

    animData->nowFrame = 0;
    animData->timer = 0;

    const EnemyBAnimationParam* param = &ENEMY_B_ANIM_PARAM[anim];

    bool isLoop = true;

    if (anim == ENEMY_B_ANIM_ATTACK)
    {
        isLoop = false;
    }

    StartAnimation(animData, enemyB->pos.x, enemyB->pos.y,
        param->interval, param->frameNum,
        param->frameWidth, param->frameHeight, isLoop);

    animData->columNum = 3;
}

void UpdateEnemyBAnimation(int enemyIndex)
{
    EnemyBdata* enemyB = &g_EnemyB[enemyIndex];

    EnemyBAnimationType animType = enemyB->playAnim;

    if (animType != ENEMY_B_ANIM_NONE)
    {
        AnimationData* animData = &enemyB->animation[animType];

        UpdateAnimation(animData);

        // 攻撃アニメーションの5コマ目で弾を発射
        if (animType == ENEMY_B_ANIM_ATTACK
            && animData->nowFrame == 2
            && !enemyB->isBulletFired)
        {
            PlayerData player = GetPlayer();

            VECTOR startPos;
            startPos.x = enemyB->pos.x + MAP_CHIP_WIDTH / 2.0f;
            startPos.y = enemyB->pos.y + MAP_CHIP_HEIGHT / 2.0f;
            startPos.z = 0.0f;

            CreateEnemyBBullet(startPos, player.pos);

            enemyB->isBulletFired = true;
        }

        if (animType == ENEMY_B_ANIM_ATTACK && !animData->active)
        {
            StartEnemyBAnimation(enemyIndex, ENEMY_B_ANIM_IDLE);
        }
    }
}
