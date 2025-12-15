#include "myTennis.h"

//const はこの関数につけても意味ないけど学習の為につけました。

//値を変えたくない + 値はコピーするの防ぐ　= const float&
Vector2 GetDistanceBallToRacket(const float& ballX, const float& ballY, const float& racketX, const float& racketY) {
	Vector2 d;
	d.x = ballX - racketX;
	d.y = ballY - racketY;
	return d;
}

Scene Play(int audioHandles[]) {

	//ラケットの位置面積
	static Racket racket{ WIDTH / 2,HEIGHT - 50,120,12 ,10};

	//ボール
	static Ball ball{ 40,80,5,5,10 };

	//ボールを移動
	ball.x = ball.x + ball.Vx;
	ball.y = ball.y + ball.Vy;

	//跳ね返り
	if (ball.x < ball.R || ball.x > WIDTH - ball.R) ball.Vx *= -1;
	if (ball.y < ball.R && ball.Vy < 0)				ball.Vy *= -1;
	if (ball.y > HEIGHT && ball.Vy > 0) ball.Vy *= -1;
	DrawCircle(ball.x, ball.y, ball.R, 0xff0000, TRUE); // ボール

	//ラケットの移動処理
	int ShiftState = CheckHitKey(KEY_INPUT_LSHIFT);
	if (ShiftState == 1) {
		racket.Vx = 5;//Shiftキーが押されている間
	}
	else {
		racket.Vx = 10;	//Shiftキーが押されてない間
	}

	if (CheckHitKey(KEY_INPUT_A) == 1) {

		racket.x = racket.x - racket.Vx;
		if (racket.x < racket.W / 2) racket.x = racket.W / 2;//画面外に出ないように、移動制限
	}
	if (CheckHitKey(KEY_INPUT_D) == 1) // 右キー押し下し
	{
		racket.x = racket.x + racket.Vx;
		if (racket.x > WIDTH - racket.W / 2) racket.x = WIDTH - racket.W / 2;//画面外に出ないように、移動制限
	}
	DrawBox(racket.x - racket.W / 2, racket.y - racket.H / 2, racket.x + racket.W / 2, racket.y + racket.H / 2, 0x000000, TRUE); // ラケット

	//ヒットチェック
	Vector2 d = GetDistanceBallToRacket(ball.x, ball.y, racket.x, racket.y);
	if (-racket.W / 2 - 10 < d.x && d.x < racket.W / 2 + 10 && -20 < d.y && d.y < 0) {
		ball.Vy *= -1;
		PlaySoundMem(audioHandles[2], DX_PLAYTYPE_BACK);
		if (CheckHitKey(KEY_INPUT_A) == 1) {        // 左移動中
			ball.Vx = -abs(ball.Vx);                // 左方向に
		}
		else if (CheckHitKey(KEY_INPUT_D) == 1) {   // 右移動中
			ball.Vx = abs(ball.Vx);                 // 右方向に
		}
		// キーが押されていない場合は現在方向を維持

	}

	return PLAY;
}