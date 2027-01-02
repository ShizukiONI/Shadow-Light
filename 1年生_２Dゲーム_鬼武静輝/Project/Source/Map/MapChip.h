#pragma once
#include "MapParameter.h"

void InitMapChip();
void LoadMapChipData(WorldType world);
void CreateMap(WorldType world);
MapChipData GetMapChipData(int x, int y,WorldType world);
