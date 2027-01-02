#include "MapChip.h"
#include "DxLib.h"
#include "MapParameter.h"
#include "Block.h"
#include "MapManager.h"

MapChipData g_MapChip[WORLD_MAX][MAP_CHIP_Y_NUM][MAP_CHIP_X_NUM] = { 0 };

void InitMapChip()
{
	for (int world = 0; world < WORLD_MAX; world++)
	{
		for (int y = 0; y < MAP_CHIP_Y_NUM; y++)
		{
			for (int x = 0; x < MAP_CHIP_X_NUM; x++)
			{
				g_MapChip[world][y][x].mapChip = MAP_CHIP_NONE;
			}
		}
	}
}

void LoadMapChipData(WorldType world)
{
	FILE* fp;

	char filePath[128];
	const char* stageFolder = (g_CurrentStage == 1) ? "Stage1" : "Stage2";

	if (world == WORLD_LIGHT)
	{
		sprintf_s(filePath, sizeof(filePath), "Data/Map/%s/LightMap.bin", stageFolder);
	}
	else
	{
		sprintf_s(filePath, sizeof(filePath), "Data/Map/%s/ShadowMap.bin", stageFolder);
	}

	if (fopen_s(&fp, filePath, "rb") != 0)return;

	for (int i = 0; i < MAP_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < MAP_CHIP_X_NUM; j++)
		{ 
			int map = fgetc(fp);
			g_MapChip[world][i][j].mapChip = map;
		}
	}

	fclose(fp);
}

void CreateMap(WorldType world)
{
	for (int i = 0; i < MAP_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < MAP_CHIP_X_NUM; j++)
		{
			MapChipType type = (MapChipType)g_MapChip[world][i][j].mapChip;

			if (type == MAP_CHIP_NONE)continue;

			VECTOR pos = VGet(
				j * MAP_CHIP_WIDTH,
				i * MAP_CHIP_HEIGHT,
				0.0f
			);

			if (type == NORMAL_BLOCK)
			{
				g_MapChip[world][i][j].data = CreateBlock(NORMAL_BLOCK, pos);
			}
			else if (type == SHADOW_BLOCK)
			{
				g_MapChip[world][i][j].data = CreateBlock(SHADOW_BLOCK, pos);
			}
		}
	}
}

MapChipData GetMapChipData(int x, int y,WorldType world)
{
	return g_MapChip[world][y][x];
}
