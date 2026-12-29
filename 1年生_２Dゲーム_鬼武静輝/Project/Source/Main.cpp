#include"DxLib.h" 
#include "Map/MapManager.h"
#include "../Source/Map/Block.h"
#include "Input/Input.h"
#include "../Source/Enemy/EnemyA.h"
#include"../Source/Enemy/EnemyB.h"
#include "../Source/Bullet/EnemyBBullet.h"
#include "Player/Player.h"
#include "../Source/World/World.h"
#include "../Source/Camera/Camera.h"

void DrawWorldScene(WorldType world)
{
    // 現在の世界を保存
    WorldType saveWorld = g_WorldType;

    // 描画する世界を変更
    g_WorldType = world;

    // 背景・ブロック・プレイヤーを描画
    DrawWorldBackGround(world);
    DrawMap();
    DrawEnemy();
    DrawEnemyB();
    DrawEnemyBBullet();
    DrawPlayer();

    // 元の世界に戻す
    g_WorldType = saveWorld;
}

void SaveWorldScreen(int screenHandle, WorldType world)
{
    // 保存先のスクリーンに切り替える
    SetDrawScreen(screenHandle);

    // 画面をクリア
    ClearDrawScreen();

    // 指定した世界を描画
    DrawWorldScene(world);
}

void DrawWorldTransition()
{
    if (g_WorldEffectTimer > 0)
    {
        // 切り替え前と切り替え後の世界を保存
        SaveWorldScreen(g_WorldBeforeScreen, g_WorldBeforeEffect);
        SaveWorldScreen(g_WorldAfterScreen, g_WorldAfterEffect);

        // 描画先を画面に戻す
        SetDrawScreen(DX_SCREEN_BACK);

        // まず切り替え前の世界を全面に描画
        DrawGraph(0, 0, g_WorldBeforeScreen, FALSE);

        // 新しい世界を表示する範囲
        int revealX = (int)(g_WorldEffectX + 1280.0f);

        if (revealX < 0) revealX = 0;
        if (revealX > 1280) revealX = 1280;

        // 左側から新しい世界を表示
        SetDrawArea(0, 0, revealX, 720);
        DrawGraph(0, 0, g_WorldAfterScreen, FALSE);

        // 描画範囲を元に戻す
        SetDrawArea(0, 0, 1280, 720);
    }
    else
    {
        SetDrawScreen(DX_SCREEN_BACK);
        DrawWorldScene(g_WorldType);
    }
}

void DrawGameOver(int gameOverSelect)
{
    DrawBox(0, 0, 1280, 720, GetColor(0, 0, 0), TRUE);

    DrawString(520, 280, "GAMEOVER", GetColor(255, 255, 255));

    int retryColor = GetColor(255, 255, 255);

    int titleColor = GetColor(255, 255, 255);

    if (gameOverSelect == 0)
    {
        retryColor = GetColor(255, 255, 0);
    }
    else
    {
        titleColor = GetColor(255, 255, 0);
    }

    DrawString(560, 400,"RETRY",retryColor);

    DrawString(560, 450,"TITLE",titleColor);
}

//プログラムの初めはWinMainから始まります
int WINAPI WinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstamce, _In_ LPSTR lpCmdLine, _In_ int nShowCmd)
{
    SetGraphMode(1280, 720, 32);
    ChangeWindowMode(TRUE);

	if (DxLib_Init() == -1)  //DXライブラリ初期化処理
	{
		return -1;           //エラーが起きたら直ちに終了
	}

    InitBlock();
    InitMap();
    InitInput();
    InitPlayer();
    InitEnemy();
    InitEnemyB();
    InitEnemyBBullet();
    InitWorld();
    InitCamera();

    LoadPlayer();
    LoadMap();
    LoadEnemy();
    LoadEnemyB();

    StartMap();
    StartPlayer();
    StartEnemy();
    StartEnemyB();

    SetDrawScreen(DX_SCREEN_BACK);

    bool isGameOver = false;

    int gameOverSelect = 0;

    while (ProcessMessage() >= 0)
    {
        ClearDrawScreen();

        if (isGameOver)
        {
            if (CheckHitKey(KEY_INPUT_UP))
            {
                gameOverSelect = 0;
            }

            if (CheckHitKey(KEY_INPUT_DOWN))
            {
                gameOverSelect = -1;
            }

            if (CheckHitKey(KEY_INPUT_RETURN))
            {
                if (gameOverSelect == 0)
                {
                    ResetPlayer();
                    ResetEnemy();
                    ResetEnemyB();
                    ResetEnemyBBullet();
                    ResetWorld();
                    ResetCamera();

                    isGameOver = false;
                    gameOverSelect = 0;
                }
                else if(gameOverSelect ==1)
                {

                }
            }
        }

        if (!isGameOver)
        {
            UpdateInput();
            UpdatePlayer();

            PlayerData player = GetPlayer();

            if (player.hp <= 0)
            {
                isGameOver = true;
            }

            if (!isGameOver)
            {
                UpdateEnemy();
                UpdateEnemyB();
                UpdateEnemyBBullet();
                UpdateWorld();
                UpdateWorldEffect();
                StepCamera();
            }
        }

        if (CheckHitKey(KEY_INPUT_ESCAPE))
        {
            break;
        }

        if (isGameOver)
        {
            DrawGameOver(gameOverSelect);
        }
        else
        {
            DrawWorldTransition();
        }

        ScreenFlip();
    }
}