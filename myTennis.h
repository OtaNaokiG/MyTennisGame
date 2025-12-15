#pragma once
#include "DxLib.h"
#include <cmath>
#define PHOTOAMOUNT 10
#define AUDIOAMOUNT 10

const int WIDTH = 960, HEIGHT = 640;//ウィンドウの大きさの設定

enum Scene{ TITLE,PLAY,ERRROR};

//Scene関数
Scene Title(int audioHandles[]);
Scene Play(int audioHandles[]);
Scene ErrorScene(char* failedImages[], int ImageCount, char* failedAudios[], int AudioCount, bool graphNotLoaded);

bool LoadAudio(const char* audios[], const int& audioCount, int audioHandle[], char* notLoadedAudios[], int& failedCount);

//Ball構造体
struct Ball {
	float x, y, Vx, Vy, R;
};
//Racket構造体
struct Racket {
	float x, y, W, H ,Vx;
};

struct Vector2 {
	float x, y;
};