#include "DxLib.h"
#include "MapSelect.h"
#include "MapManager.h"

static int g_SelectStage = 1;

void InitMapSelect()
{
	g_SelectStage = 1;
}

int UpdateMapSelect()
{
	if (CheckHitKey(KEY_INPUT_UP))
	{
		if (g_SelectStage > 1)
		{
			g_SelectStage--;
		}
	}

	if (CheckHitKey(KEY_INPUT_DOWN))
	{
		if (g_SelectStage < g_MaxUnlockedStage)
		{
			g_SelectStage++;
		}
	}

	if (CheckHitKey(KEY_INPUT_RETURN))
	{
		return g_SelectStage;
	}

	return -1;
}

void DrawMapSelect()
{
	DrawBox(0, 0, 1280, 720, GetColor(0, 0, 0), TRUE);

	DrawString(520, 180, "MAP SELECT", GetColor(255, 255, 255));

	int stageColor = GetColor(255, 255, 255);

	if (g_SelectStage == 1)
	{
		stageColor = GetColor(255, 255, 0);
	}

	DrawString(560, 350, "STAGE 1", stageColor);
}
