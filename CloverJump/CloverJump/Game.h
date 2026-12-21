#pragma once
#include"DxLib.h"
#include"BackGround.h"
#include"Ground.h"
#include"Character.h"
#include"Camera.h"
#include<vector>
// 背景・足場・キャラクターの読み込み、更新、描画をまとめる。
class Game
{
private:
	BackGround background;
	std::vector<Ground>grounds;
	Character character;
	Camera camera;
	float lastLandedTop = 0;
	int highestGroundY = 0;	
	int selectedButton = 0;
	bool IsQuit = false;
public:
	enum Titol
	{
		Gametitol,
		GameScene,
		GameOver
	};
	Titol titol = Gametitol;
	void SetTitol(Titol titol);
	void Load();
	void Draw();
	void Update();
	bool GetIsQuit() const;
};

