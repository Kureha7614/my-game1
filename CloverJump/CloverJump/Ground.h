#pragma once
#include"DxLib.h"
class Ground
{
private:
	int width = 200;
	int height = 100;
	int x = 140;
	int y = 750;
	int imageHandle = -1;
public:
	void Load();
	void Draw(float cameraY);
	void SetPosition(int newX, int newY);
	float GetLeft() const { return static_cast<float>(x); }
	float GetRight() const { return static_cast<float>(x + width); }
	// ‰æ‘œã•”‚Ì28%‚Í“§–¾‚È—]”’‚È‚Ì‚ÅA‚»‚Ì‰º‚ğ‘«ê‚Ìã–Ê‚Æ‚·‚éB
	float GetTop() const { return y + height * 0.28f; }
};

