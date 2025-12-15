#include "myTennis.h"

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {


	SetWindowText("Myテニスゲーム");
	SetGraphMode(WIDTH, HEIGHT, 32);
	ChangeWindowMode(TRUE);
	if (DxLib_Init() == -1) return -1;
	SetBackgroundColor(0, 0, 0);
	SetDrawScreen(DX_SCREEN_BACK);

	//読み込む画像名、音声名を１文字外して実行してほしい

	//Scene型のscene変数をつくって最初にタイトルで初期化
	Scene scene = TITLE;

	//画像読み込みとエラーチェック--------------------------------------------------------------------------------------
	//const *文字列リテラルを変更不能にするため
	const char* images[] = { "image/bg.png" };//読み込むフォルダー先の画像全部書く
	int imagesHandles[PHOTOAMOUNT];//画像を出力するときに使う

	char* showNotLoadedImages[10];//読み込めなかった画像名を表示　
	int failedCount = 0; //読み込めなかった数

	bool GraphNotLoaded = false;//読み込めか、読み込めなかったか　(ErrorScene)の表示のところに使ってる

	int imageCount = sizeof(images) / sizeof(images[0]);//for文に使う為の読み込んだ画像の数
	for (int i = 0; i < imageCount; i++) {
		imagesHandles[i] = LoadGraph(images[i]);

		if(imagesHandles[i] == -1){ //imagesHandleが画像を読み込めなかったら

			showNotLoadedImages[failedCount++] = (char*)images[i];
		}
	}
	if (failedCount > 0) {//読み込めなかった画像があったらエラーシーンにする
		GraphNotLoaded = true;
		scene = ERRROR;
	}
	//画像読み込みとエラーチェック--------------------------------------------------------------------------------------

	//音声読み込み
	const char* audios[] = { "sound/bgm.mp3","sound/gameover.mp3","sound/hit.mp3" };
	int audioHandles[AUDIOAMOUNT];//音声を出力するときに使う ,　音声を受け取るため
	int audioCount = sizeof(audios) / sizeof(audios[0]);//for文で何回繰り返すのかを知らせるため (入ってる音声の数）
	char* ShowNotLoadedAudios[AUDIOAMOUNT];//読み込めなかった音声名を格納するため
	int failedAudioCount = 0; //読み込めなかった数

	bool audioDidNotLoad = LoadAudio(audios, audioCount, audioHandles,ShowNotLoadedAudios,failedAudioCount);
	if (!audioDidNotLoad) {
		scene = ERRROR;
	}

	while (1) {
		ClearDrawScreen();//画面をクリア
		DrawGraph(0, 0, imagesHandles[0], FALSE); // 背景の描画
		switch (scene) 
		{
		case TITLE:
		
			scene = Title(audioHandles); //Title関数戻り値Scene型

			break;

		case PLAY:

			scene = Play(audioHandles);

			break;

		case ERRROR:

			scene = ErrorScene(showNotLoadedImages,failedCount, ShowNotLoadedAudios, failedAudioCount,GraphNotLoaded);

			break;
		}

		ScreenFlip(); // 裏画面の内容を表画面に反映させる
		WaitTimer(16); // 一定時間待つ
		if (ProcessMessage() == -1) break; // Windowsから情報を受け取りエラーが起きたら終了
		if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) break; // ESCキーが押されたら終了
	}
	DxLib_End(); // ＤＸライブラリ使用の終了処理
	return 0; // ソフトの終了
}