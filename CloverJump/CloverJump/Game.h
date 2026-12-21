#pragma once
#include"DxLib.h"
#include"BackGround.h"
#include"Ground.h"
#include"Character.h"
#include"Camera.h"
#include<vector>
// タイトル・ゲーム中・ゲームオーバーの場面を切り替え、背景・足場・キャラクターの読み込み、更新、描画をまとめる。
class Game
{
private:
	BackGround background;
	std::vector<Ground>grounds;
	Character character;
	Camera camera;
	float lastLandedTop = 0;  // 最後に足場を増やしたときに乗っていた足場の上面。最初は一番下の足場。
	int highestGroundY = 0;   // 一番上にある足場のY座標
	int selectedButton = 0;   // 0はスタートかリスタート、1はやめるかタイトルへ
	bool IsQuit = false;      // trueになるとmainのループが終わる
	bool wasEnterPressed = false;  // 前の更新でEnterが押されていたか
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
	// 画像も含めてすべて最初の状態に戻す。場面は変えない。
	void Reset();
	void Draw();
	void Update();
	bool GetIsQuit() const;
};

