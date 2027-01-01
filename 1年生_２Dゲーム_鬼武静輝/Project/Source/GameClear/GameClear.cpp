#include "DxLib.h"
#include "GameClear.h"

bool UpdateGameClear()
{
	if (CheckHitKey(KEY_INPUT_RETURN))
	{
		return true;
	}

	return false;
}

void DrawGameClear()
{
	DrawBox(0, 0, 120, 720, GetColor(0, 0, 0), TRUE);

	DrawString(520, 280, "GAME CLEAR", GetColor(255, 255, 255));

	DrawString(560, 450, "MAP SELECT", GetColor(255,255,255));
}
