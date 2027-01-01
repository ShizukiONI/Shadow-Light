#include "DxLib.h"
#include "GameClear.h"

void DrawGameClear()
{
	DrawBox(0, 0, 120, 720, GetColor(0, 0, 0), TRUE);

	DrawString(520, 280, "GAME CLEAR", GetColor(255, 255, 255));

	DrawString(560, 450, "MAP SELECT", GetColor(255,255,255));
}
