#include "DxLib.h"
#include "GameOver.h"

int UpdateGameOver(int* gameOverSelect)
{
    if (CheckHitKey(KEY_INPUT_UP))
    {
        *gameOverSelect = 0;
    }

    if (CheckHitKey(KEY_INPUT_DOWN))
    {
        *gameOverSelect = 1;
    }

    if (CheckHitKey(KEY_INPUT_RETURN))
    {
        return *gameOverSelect;
    }

    return -1;
}

void DrawGameOver(int gameOverSelect)
{
    DrawBox(0, 0, 1280, 720, GetColor(0, 0, 0), TRUE);

    DrawString(520, 280, "GAMEOVER", GetColor(255, 255, 255));

    int retryColor = GetColor(255, 255, 255);

    int mapSelectColor = GetColor(255, 255, 255);

    if (gameOverSelect == 0)
    {
        retryColor = GetColor(255, 255, 0);
    }
    else
    {
        mapSelectColor = GetColor(255, 255, 0);
    }

    DrawString(560, 400, "RETRY", retryColor);

    DrawString(560, 450, "MAP SELECT", mapSelectColor);
}