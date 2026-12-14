#pragma once
#include"DxLib.h"
// 背景はカメラの位置にかかわらず画面全体に表示する。
class BackGround
{
private:
	int imageHandle = -1;
public:
	void Load();
	void Draw();
};

