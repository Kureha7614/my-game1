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
	grounds.push_back(first);
	for (int i = 0; i < 3; i++)
	{
		Ground ground;
		ground.Load();
		ground.SetPosition(GetRand(280), 750 - 200 * (i + 1));
		grounds.push_back(ground);
	}
	character.Load();
}

void Game::Draw()
{
	background.Draw();
	for (int i = 0; i < 4; i++)
	{
		grounds[i].Draw(camera.GetY());
	}
	character.Draw(camera.GetY());
}

void Game::Update()
{
	character.Update();
	// 着地で位置と動作が変わるため、アニメーションとカメラは判定後に更新する。
	for (int i = 0; i < 4; i++)
	{
		character.CheckLanding(grounds[i].GetLeft(), grounds[i].GetRight(), grounds[i].GetTop());
	}
    character.UpdateAnimation();
	camera.Update(character.GetX(), character.GetY());
}
