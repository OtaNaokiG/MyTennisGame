#include "myTennis.h"

Scene Title(int audioHandles[]) {

	//static を付けると、プログラムが終了するまで値を保持し続ける,初期化は 最初の1回だけ行われる
	static int blink = 0;

	blink++;
	if ((blink / 20) % 2 == 0) {
		SetFontSize(50);
		DrawString(350, 400, "PUSH SPACE", 0x00ff00);
	}

	if (CheckHitKey(KEY_INPUT_SPACE))
	{
		PlaySoundMem(audioHandles[0], DX_PLAYTYPE_LOOP); // BGMをループ再生
		return PLAY;
	}

	return TITLE;
}