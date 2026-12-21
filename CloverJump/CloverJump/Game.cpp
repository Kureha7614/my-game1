#include "Game.h"

bool Game::GetIsQuit() const
{
	return IsQuit;
}

void Game::SetTitol(Titol titol)
{
	this->titol = titol; 
}

void Game::Load()
{
	background.Load();
	Ground first;
	first.Load();
	first.SetPosition(140, 750);
	int lastY = 750;
	grounds.push_back(first);
	for (int i = 0; i < 3; i++)
	{
		Ground ground;
		ground.Load();
		lastY = lastY - (150 + GetRand(60));
		ground.SetPosition(GetRand(280), lastY);
		grounds.push_back(ground);
	}
	highestGroundY = lastY;
	lastLandedTop = grounds[0].GetTop();
	character.Load();
}

void Game::Draw()
{
	background.Draw();
	if (titol == Gametitol)
	{
		// 文字を見やすくするため、後ろに半透明の黒い板を敷く。
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, 150);
		DrawBox(120, 220, 340, 490, GetColor(0, 0, 0), TRUE);
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
		DrawString(160, 250, "クローバージャンプ", GetColor(255, 255, 255));   
		DrawString(160, 350, "スタート", GetColor(0, 255, 0));  
		DrawString(160, 450, "やめる", GetColor(0, 255, 0)); 

		if (selectedButton == 1)
		{
			DrawString(140, 450, "→", GetColor(255, 255, 255));
		}
		else if (selectedButton == 0)
		{
			DrawString(140, 350, "→", GetColor(255, 255, 255));
		}
	}
	else if (titol == GameScene)
	{
		for (int i = 0; i < grounds.size(); i++)
		{
			grounds[i].Draw(camera.GetY());
		}
		character.Draw(camera.GetY());
	}
	
}

void Game::Update()
{
	if (titol == Gametitol)
	{
		// W・S で選ぶ
		if (CheckHitKey(KEY_INPUT_W))
		{
			selectedButton = 0;
		}
		else if (CheckHitKey(KEY_INPUT_S))
		{
			selectedButton = 1;
		}

		// Enter で決定する
		if (CheckHitKey(KEY_INPUT_RETURN) && selectedButton == 0)
		{
			titol = GameScene;
		}
		else if (CheckHitKey(KEY_INPUT_RETURN) && selectedButton == 1)
		{
			IsQuit = true;
		}
	}
	else if (titol == GameScene)
	{
		character.Update();
		// 着地で位置と動作が変わるため、アニメーションとカメラは判定後に更新する。
		for (int i = 0; i < grounds.size(); i++)
		{
			character.CheckLanding(grounds[i].GetLeft(), grounds[i].GetRight(), grounds[i].GetTop());
			if (character.GetIsOnGround() == true)
			{
				if (grounds[i].GetTop() < lastLandedTop)
				{
					Ground ground;
					ground.Load();
					highestGroundY = highestGroundY - (150 + GetRand(60));
					ground.SetPosition(GetRand(280), highestGroundY);
					grounds.push_back(ground);
					lastLandedTop = grounds[i].GetTop();
				}
				break;
			}
		}
		character.UpdateAnimation();
		camera.Update(character.GetX(), character.GetY());
	}
}
