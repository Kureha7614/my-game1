#pragma once
#include"DxLib.h"
// 足場1個の位置と画像を持つ。
class Ground
{
private:
	int width = 200;
	int height = 100;
	// 画像の左上のワールド座標
	int x = 140;
	int y = 750;
	int imageHandle = -1;
public:
	void Load();
	void Draw(float cameraY);
	void SetPosition(int newX, int newY);
	float GetLeft() const { return static_cast<float>(x); }
	float GetRight() const { return static_cast<float>(x + width); }
	// 画像上部の28%は透明な余白なので、その下を足場の上面とする。
	float GetTop() const { return y + height * 0.28f; }
};

