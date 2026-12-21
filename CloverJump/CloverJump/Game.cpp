#include "Game.h"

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
	for (int i = 0; i < grounds.size(); i++)
	{
		grounds[i].Draw(camera.GetY());
	}
	character.Draw(camera.GetY());
}

void Game::Update()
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
