#include "myTennis.h"

//imagesはフォルダーに入ってる音声の名前を受け取るための引数　値を変えたくないから const *
//audioCountは音声の数 for文用
//audioHandleは出力に使うため(読み込んだ音声を代入するため）　audioHandleがポインターいらないのかわからない
//char* notLoadedAudios[]は読み込めなかった音声を格納するため
//failedCountは読み込めなった音声の数
bool LoadAudio(const char* audios[],const int& audioCount,int audioHandle[],char* notLoadedAudios[],int& failedCount) {
    failedCount = 0;
    for (int i = 0; i < audioCount; i++) {
        audioHandle[i] = LoadSoundMem(audios[i]);

        if (audioHandle[i] == -1) {//音声が読み込めなかったら
            notLoadedAudios[failedCount++] = (char*)audios[i];
        }
    }
    //failedCountが0だったらTrueを返す　それ以外だったらfalse
    return (failedCount == 0);
}

Scene ErrorScene(char* failedImages[], int ImageCount,char* failedAudios[],int AudioCount,bool graphNotLoaded) {
    ClearDrawScreen();

    if (graphNotLoaded) {
        DrawString(50, 50, "読み込めなかった画像:", 0xffffff);
        for (int i = 0; i < ImageCount; i++) {
            DrawString(50, 80 + i * 30, failedImages[i], 0xff0000);
        }
    }
    DrawString(300, 50, "読み込めなかった音声:", 0xffffff);
    for (int i = 0; i < AudioCount; i++) {
        DrawString(300, 80 + i * 30, failedAudios[i], 0xff0000);
    }

    DrawString(50, 400, "ESCで終了", 0xffffff);
    if (CheckHitKey(KEY_INPUT_ESCAPE) == 1) {
        return TITLE; // または終了なら DxLib_End(); return -1; を別途
    }
    return ERRROR; // 継続表示
}