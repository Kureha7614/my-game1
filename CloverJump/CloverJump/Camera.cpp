#include "Camera.h"
#include "Character.h"
#include "DxLib.h"
void Camera::Update(int playerX, float playerY)
{
	// キャラクターの上端が画面中央（854pxの半分）より上に来たときだけ追従する。
	if (playerY - CameraY < 427)
	{
		CameraY = playerY - 427;
	}
	
}

int Camera::GetX() const
{
	return CameraX;
}

float Camera::GetY() const
{
	return CameraY;
}
