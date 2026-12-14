#pragma once
// 画面左上のワールド座標を保持する。スクロールは上方向のみ。
class Camera
{
private:
	int CameraX = 0;
	float CameraY = 0;
public:
	void Update(int playerX, float playerY);
	int GetX() const;
	float GetY() const;
};

