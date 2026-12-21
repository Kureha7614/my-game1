#include "Ground.h"

void Ground::Load()
{
	imageHandle = LoadGraph("image/Ground.png");
}

void Ground::Draw(float cameraY)
{
	// 足場の上下端からカメラのY座標を引いて画面座標に変換する。
	DrawExtendGraph(x, y - cameraY, x + width, y + height - cameraY, imageHandle, TRUE);

}

void Ground::SetPosition(int newX, int newY)
{
	x = newX;
	y = newY;
}
