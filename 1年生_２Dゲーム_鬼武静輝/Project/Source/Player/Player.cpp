#include "DxLib.h"
#include "Player.h"
#include "../Input/Input.h"
#include "../Animation/Animation.h"
#include "../Camera/Camera.h"
#include "../Collision/Collision.h"
#include "../Enemy/EnemyA.h"
#include "../Enemy/EnemyB.h"
#include "../Bullet/EnemyBBullet.h"
#include "../Map/MapChip.h"


struct PlayerAnimationParam
{
    int interval;
    int frameNum;
    int width;
    int height;
};

const PlayerAnimationParam PLAYER_ANIM_PARAM[PLAYER_ANIM_MAX] =
{
    { 15, 4, 65, 60 }, // IDLE
    { 9,  8, 64, 60 }, // RUN
    { 8,  4, 67, 60 }, // JUMP
    { 8,  1, 60, 60 }, // FALL
    { 10, 1, 92, 60 }, // LANDING
    { 15, 1, 80, 60 }, //ATTACK
};


PlayerData g_PlayerData = { 0 };

// このCPPでのみ使用する関数の宣言
void StartPlayerAnimation(PlayerAnimationType anim);	// アニメーション再生
void UpdatePlayerAnimation();							// アニメーション更新

#define PLAYER_DEFAULT_POS_X 100.0f
#define PLAYER_DEFAULT_POS_Y 900.0f

void InitPlayer()
{
    g_PlayerData.active = false;
    g_PlayerData.isTurn = false;
    g_PlayerData.isAir = true;
    g_PlayerData.isKnockback = false;
    g_PlayerData.hp = PLAYER_MAX_HP;

    g_PlayerData.pos = VGet(PLAYER_DEFAULT_POS_X, PLAYER_DEFAULT_POS_Y, 0.0f);

    g_PlayerData.moveX = 0.0f;
    g_PlayerData.moveY = 0.0f;
    g_PlayerData.speed = 5.0f;
    g_PlayerData.knockbackX = 0.0f;
    g_PlayerData.knockbackY = 0.0f;

    for (int i = 0; i < PLAYER_ANIM_MAX; i++)
    {
        InitAnimation(&g_PlayerData.animation[i]);
    }

    g_PlayerData.playAnim = PLAYER_ANIM_NONE;
}


void LoadPlayer()
{
    g_PlayerData.animation[PLAYER_ANIM_RUN].handle = LoadGraph("Data/Player/PlayerRunNeko3.png");
    g_PlayerData.animation[PLAYER_ANIM_RUN].invertedhandle = LoadGraph("Data/Player/PlayerRunNeko3.png");
    GraphFilter(g_PlayerData.animation[PLAYER_ANIM_RUN].invertedhandle, DX_GRAPH_FILTER_INVERT);
    

    g_PlayerData.animation[PLAYER_ANIM_IDLE].handle = LoadGraph("Data/Player/PlayerIdle2.png");
    g_PlayerData.animation[PLAYER_ANIM_IDLE].invertedhandle = LoadGraph("Data/Player/PlayerIdle2.png");
    GraphFilter(g_PlayerData.animation[PLAYER_ANIM_IDLE].invertedhandle, DX_GRAPH_FILTER_INVERT);

    g_PlayerData.animation[PLAYER_ANIM_JUMP].handle = LoadGraph("Data/Player/PlayerJump2.png");
    g_PlayerData.animation[PLAYER_ANIM_JUMP].invertedhandle = LoadGraph("Data/Player/PlayerJump2.png");
    GraphFilter(g_PlayerData.animation[PLAYER_ANIM_JUMP].invertedhandle, DX_GRAPH_FILTER_INVERT);


    g_PlayerData.animation[PLAYER_ANIM_FALL].handle = LoadGraph("Data/Player/PlayerFall2.png");
    g_PlayerData.animation[PLAYER_ANIM_FALL].invertedhandle = LoadGraph("Data/Player/PlayerFall2.png");
    GraphFilter(g_PlayerData.animation[PLAYER_ANIM_FALL].invertedhandle, DX_GRAPH_FILTER_INVERT);


    g_PlayerData.animation[PLAYER_ANIM_LANDING].handle = LoadGraph("Data/Player/Tyakuti2.png");
    g_PlayerData.animation[PLAYER_ANIM_LANDING].invertedhandle = LoadGraph("Data/Player/Tyakuti2.png");
    GraphFilter(g_PlayerData.animation[PLAYER_ANIM_LANDING].invertedhandle, DX_GRAPH_FILTER_INVERT);

    g_PlayerData.animation[PLAYER_ANIM_ATTACK].handle = LoadGraph("Data/Player/Attack2.png");
    g_PlayerData.animation[PLAYER_ANIM_ATTACK].invertedhandle = LoadGraph("Data/Player/Attack2.png");
    GraphFilter(g_PlayerData.animation[PLAYER_ANIM_ATTACK].invertedhandle, DX_GRAPH_FILTER_INVERT);

}


void StartPlayer()
{
    g_PlayerData.active = true;

    // 待機アニメーションから開始する
    StartPlayerAnimation(PLAYER_ANIM_IDLE);

}

void ResetPlayer()
{
    g_PlayerData.active = true;
    g_PlayerData.isTurn = false;
    g_PlayerData.isAir = true;

    g_PlayerData.pos = VGet(PLAYER_DEFAULT_POS_X, PLAYER_DEFAULT_POS_Y, 0.0f);

    g_PlayerData.moveX = 0.0f;
    g_PlayerData.moveY = 0.0f;
    g_PlayerData.speed = 5.0f;

    g_PlayerData.hp = PLAYER_MAX_HP;

    g_PlayerData.isAttack = false;
    g_PlayerData.isAttackHit = false;
    g_PlayerData.attackTimer = 0;
    g_PlayerData.attackcoolTimer = 0;

    g_PlayerData.isKnockback = false;
    g_PlayerData.knockbackX = 0.0f;
    g_PlayerData.knockbackY = 0.0f;

    g_PlayerData.playAnim = PLAYER_ANIM_NONE;

    StartPlayerAnimation(PLAYER_ANIM_IDLE);
}

void StepPlayer()
{
    // 左右移動
    g_PlayerData.moveX = 0.0f;

    if (IsInputKey(KEY_INPUT_LEFT) ||
        IsInputKey(KEY_INPUT_A))
    {
        g_PlayerData.moveX = -g_PlayerData.speed;
        g_PlayerData.isTurn = true;
    }

    if (IsInputKey(KEY_INPUT_RIGHT) ||
        IsInputKey(KEY_INPUT_D))
    {
        g_PlayerData.moveX = g_PlayerData.speed;
        g_PlayerData.isTurn = false;
    }


    float afterX;

    if (g_PlayerData.isKnockback)
    {
        afterX = g_PlayerData.pos.x + g_PlayerData.knockbackX;
    }
    else
    {
        afterX = g_PlayerData.pos.x + g_PlayerData.moveX;
    }

    afterX = CheckPlayerCollisionX(afterX, g_PlayerData.pos.y);

    g_PlayerData.pos.x = afterX;

    afterX = CheckPlayerCollisionX(afterX, g_PlayerData.pos.y);

    g_PlayerData.pos.x = afterX;

    if (g_PlayerData.isKnockback)
    {
        if (g_PlayerData.knockbackX > 0.0f)
        {
            g_PlayerData.knockbackX -= 0.3f;
            if (g_PlayerData.knockbackX < 0.0f)
            {
                g_PlayerData.knockbackX = 0.0f;
            }
        }
        else if (g_PlayerData.knockbackX < 0.0f)
        {
            g_PlayerData.knockbackX += 0.3f;
            if (g_PlayerData.knockbackX > 0.0f)
            {
                g_PlayerData.knockbackX = 0.0f;
            }
        }
    }

    if (g_PlayerData.knockbackX == 0.0f)
    {
        g_PlayerData.isKnockback = false;
    }

    // ジャンプ
    if (IsInputKey(KEY_INPUT_SPACE) &&
        !g_PlayerData.isAir)
    {
        g_PlayerData.moveY = -12.0f;
        g_PlayerData.isAir = true;
    }

    // 重力
    g_PlayerData.moveY += 0.5f;

    float beforeY = g_PlayerData.pos.y;
    float nextY = beforeY + g_PlayerData.moveY;

    float afterY = CheckPlayerCollisionY(
        nextY, g_PlayerData.pos.x
    );

    bool onGround = false;

    // 落下中で、かつ実際に上に押し戻された（または床にぶつかった）場合
    if (g_PlayerData.moveY > 0.0f && afterY != nextY)
    {
        onGround = true;
        g_PlayerData.moveY = 0.0f;
    }
    else if (afterY < nextY)
    {
        g_PlayerData.moveY = 0.0f;
    }
    else if (afterY > nextY)
    {
        // 上方向の衝突
        g_PlayerData.moveY = 0.0f;
    }

    // 衝突前の空中状態を保存
    bool wasAir = g_PlayerData.isAir;

    g_PlayerData.pos.y = afterY;
    g_PlayerData.isAir = !onGround;

    if (onGround && g_PlayerData.isKnockback)
    {
        g_PlayerData.isKnockback = false;
        g_PlayerData.knockbackX = 0.0f;
    }

    if (wasAir && onGround)
    {
        StartPlayerAnimation(PLAYER_ANIM_LANDING);
    }

    //攻撃
    if (IsTriggerKey(KEY_INPUT_Z) &&
        !g_PlayerData.isAttack &&
        g_PlayerData.attackcoolTimer <= 0)
    {
        g_PlayerData.isAttack = true;
        StartPlayerAnimation(PLAYER_ANIM_ATTACK);

        g_PlayerData.isAttackHit = false;
        g_PlayerData.attackTimer = 6;
        g_PlayerData.attackcoolTimer = 20;
    }

    if (g_PlayerData.isAttack && !g_PlayerData.isAttackHit)
    {
        for (int i = 0; i < g_EnemyMapCount; i++)
        {
            if (CheckPlayerAttackEnemyCollision(i))
            {
                g_Enemy[i].hp -= PLAYER_ATTACK_POWER;

                if (g_Enemy[i].hp <= 0)
                {
                    g_Enemy[i].active = false;
                }

                g_PlayerData.isAttackHit = true;
                break;
            }
        }
    }

    if (g_PlayerData.isAttack && !g_PlayerData.isAttackHit)
    {
        for (int i = 0; i < g_EnemyBMapCount; i++)
        {
            if (CheckPlayerAttackEnemyBCollision(i))
            {
                g_EnemyB[i].hp -= PLAYER_ATTACK_POWER;

                if (g_EnemyB[i].hp <= 0)
                {
                    g_EnemyB[i].active = false;
                }

                g_PlayerData.isAttackHit = true;
                break;
            }
        }
    }

    //攻撃タイマー
    if (g_PlayerData.attackTimer > 0)
    {
        g_PlayerData.attackTimer--;

        if (g_PlayerData.attackTimer <= 0)
        {
            g_PlayerData.isAttack = false;
        }
    }

    //攻撃クールタイム
    if (g_PlayerData.attackcoolTimer > 0)
    {
        g_PlayerData.attackcoolTimer--;
    }
}

void UpdatePlayer()
{
    if (!g_PlayerData.active)
    {
        return;
    }

    if (g_PlayerData.hp <= 0)
    {
        g_PlayerData.active = false;
        return;
    }

    StepPlayer();

    int hitEnemyIndex = CheckPlayerEnemyACollision();

    if (hitEnemyIndex != -1 && !g_PlayerData.isKnockback)
    {
        g_PlayerData.hp--;

        if (g_PlayerData.hp < 0)
        {
            g_PlayerData.hp = 0;
        }

        // 接触したEnemyAだけ停止
        g_Enemy[hitEnemyIndex].hitStopTimer = 30;

        g_PlayerData.isKnockback = true;

        // 横方向に反発
        if (g_PlayerData.isTurn)
        {
            // 左向きの場合
            g_PlayerData.knockbackX = PLAYER_KNOCKBACK_X;
        }
        else
        {
            // 右向きの場合
            g_PlayerData.knockbackX = -PLAYER_KNOCKBACK_X;
        }

        // 上方向に反発
        g_PlayerData.moveY = PLAYER_KNOCKBACK_Y;
    }

    int hitEnemyBIndex = CheckPlayerEnemyBCollision();

    if (hitEnemyBIndex != -1 && !g_PlayerData.isKnockback)
    {
        g_PlayerData.hp--;

        if (g_PlayerData.hp < 0)
        {
            g_PlayerData.hp = 0;
        }

        g_EnemyB[hitEnemyBIndex].hitStopTimer = 30;

        g_PlayerData.isKnockback = true;

        if (g_PlayerData.isTurn)
        {
            g_PlayerData.knockbackX = PLAYER_KNOCKBACK_X;
        }
        else
        {
            g_PlayerData.knockbackX = -PLAYER_KNOCKBACK_X;
        }

        g_PlayerData.moveY = PLAYER_KNOCKBACK_Y;
    }

    int hitBulletIndex = CheckPlayerEnemyBBulletCollision();

    if (hitBulletIndex != -1 && !g_PlayerData.isKnockback)
    {
        g_PlayerData.hp--;

        if (g_PlayerData.hp < 0)
        {
            g_PlayerData.hp = 0;
        }

        g_EnemyBBullet[hitBulletIndex].active = false;

        g_PlayerData.isKnockback = true;

        if (g_PlayerData.isTurn)
        {
            g_PlayerData.knockbackX = PLAYER_KNOCKBACK_X;
        }
        else
        {
            g_PlayerData.knockbackY = -PLAYER_KNOCKBACK_X;
        }

        g_PlayerData.moveY = PLAYER_KNOCKBACK_Y;
    }


    UpdatePlayerAnimation();
}


void DrawPlayer()
{
    if (!g_PlayerData.active)
    {
        return;
    }

    CameraData camera = GetCamera();

    /// 当たり判定を可視化
    float hitX = g_PlayerData.pos.x +
        (PLAYER_WIDTH - PLAYER_HIT_WIDTH) / 2.0f;

    float hitY = g_PlayerData.pos.y + 8.0f +
        (PLAYER_HEIGHT - PLAYER_HIT_HEIGHT) / 2.0f;

    DrawBox(
        (int)((hitX - camera.pos.x) * CAMERA_ZOOM),
        (int)((hitY - camera.pos.y) * CAMERA_ZOOM),
        (int)((hitX + PLAYER_HIT_WIDTH - camera.pos.x) * CAMERA_ZOOM),
        (int)((hitY + PLAYER_HIT_HEIGHT - camera.pos.y) * CAMERA_ZOOM),
        GetColor(255, 0, 0),
        FALSE
    );

    // アニメーション描画でプレイヤーを描画する
    if (g_PlayerData.playAnim == PLAYER_ANIM_NONE)
    {
        return;
    }

    PlayerAnimationType animType = g_PlayerData.playAnim;
    AnimationData* animData = &g_PlayerData.animation[animType];

    float drawX = g_PlayerData.pos.x +
        (PLAYER_WIDTH - animData->frameWidth) / 2.0f;

    DrawAnimation(animData, (drawX - camera.pos.x) * CAMERA_ZOOM ,
        (g_PlayerData.pos.y - camera.pos.y + 8.0f) * CAMERA_ZOOM ,
        g_PlayerData.isTurn, false,CAMERA_ZOOM,CAMERA_ZOOM);

    float hpX = (g_PlayerData.pos.x + PLAYER_WIDTH / 2.0f
        - camera.pos.x) * CAMERA_ZOOM;

    float hpY = (g_PlayerData.pos.y - camera.pos.y - 15.0f)
        * CAMERA_ZOOM;

    DrawFormatString((int)hpX - 25.0f, (int)hpY + 15.0f,
        GetColor(255, 0, 0), "HP: %d", g_PlayerData.hp);
}

void FinPlayer()
{
    for (int i = 0; i < PLAYER_ANIM_MAX; i++)
    {
        DeleteGraph(g_PlayerData.animation[i].handle);
        DeleteGraph(g_PlayerData.animation[i].invertedhandle);
    }
}

PlayerData GetPlayer()
{
    return g_PlayerData;
}


void StartPlayerAnimation(PlayerAnimationType anim)
{
    // 再生中のアニメーションであれば何もしない
    if (anim == g_PlayerData.playAnim) return;

    // 再生中アニメーション設定
    g_PlayerData.playAnim = anim;

    // 再生に必要なデータを取得
    AnimationData* animData = &g_PlayerData.animation[anim];

    // フレームをリセット
    animData->nowFrame = 0;
    animData->timer = 0;

    PlayerAnimationParam animParam = PLAYER_ANIM_PARAM[anim];

    // アニメーション再生
    StartAnimation(
        animData,
        g_PlayerData.pos.x,
        g_PlayerData.pos.y,
        animParam.interval,
        animParam.frameNum,
        animParam.width,
        animParam.height,
        anim != PLAYER_ANIM_LANDING &&
        anim != PLAYER_ANIM_ATTACK
    );
}

void UpdatePlayerAnimation()
{

    // 攻撃アニメーション中
    if (g_PlayerData.isAttack)
    {
        AnimationData* animData =
            &g_PlayerData.animation[PLAYER_ANIM_ATTACK];

        if (animData->active)
        {
            UpdateAnimation(animData);
        }

        return;
    }

    // 着地アニメーション中
    if (g_PlayerData.playAnim == PLAYER_ANIM_LANDING)
    {
        AnimationData* animData =
            &g_PlayerData.animation[PLAYER_ANIM_LANDING];

        if (animData->active)
        {
            UpdateAnimation(animData);
            return;
        }

        // 着地アニメーション終了
        g_PlayerData.playAnim = PLAYER_ANIM_NONE;
    }

    // 地上にいるか
    if (!g_PlayerData.isAir)
    {
        // 横に移動していれば走っている
        if (g_PlayerData.moveX != 0.0f)
        {
            // 走るアニメーション
            StartPlayerAnimation(PLAYER_ANIM_RUN);
        }
        else
        {
            // 移動していなければ待機
            StartPlayerAnimation(PLAYER_ANIM_IDLE);
        }
    }
    // 空中にいる
    else
    {
        // 上昇していればジャンプアニメーション
        if (g_PlayerData.moveY < 0.0f)
        {
            StartPlayerAnimation(PLAYER_ANIM_JUMP);
        }
        // 下降していれば落下アニメーション
        else if (g_PlayerData.moveY > 0.0f)
        {
            StartPlayerAnimation(PLAYER_ANIM_FALL);
        }
    }

    // アニメーション更新
    PlayerAnimationType animType = g_PlayerData.playAnim;

    if (animType != PLAYER_ANIM_NONE)
    {
        AnimationData* animData = &g_PlayerData.animation[animType];

        UpdateAnimation(animData);
    }
}