#include "Game.h"

void Game::SetTitol(Titol titol)
{
this->titol = titol; 
}

void Game::Load()
{
	background.Load();
	ground.Load();
	character.Load();
}

void Game::Draw()
{
	background.Draw();
	ground.Draw(camera.GetY());
	character.Draw(camera.GetY());
}

void Game::Update()
{
	character.Update();
	// 着地で位置と動作が変わるため、アニメーションとカメラは判定後に更新する。
	character.CheckLanding(ground.GetLeft(), ground.GetRight(), ground.GetTop());
    character.UpdateAnimation();
	camera.Update(character.GetX(), character.GetY());
}
