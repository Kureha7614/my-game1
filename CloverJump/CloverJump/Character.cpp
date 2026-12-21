#include "Character.h"
#include "DxLib.h"

void Character::Load()
{
    imageHandle = LoadGraph("image/spreadsheet.png");
    animation.SetFrameCount(8);
}



void Character::Draw(float cameraY)
{
    if (imageHandle == -1) return;

    const int currentFrame = animation.GetCurrentFrame();
    // 待機は1段目。余白を含めて横178ピクセルごとにコマを切り出す。
    int sourceX = 12 + currentFrame * 178;
    int sourceY = 20;
    int sourceHeight = 180;
    // ため中は4段目の左端、空中では同じ段の7コマ目を使う。
    if (isCharging == true)
    {
        sourceX = 0;
        sourceY = 545;
    }
    else if(state == State::Run)
    {
        sourceY = 365;
    }
    else if (state == State::Jump || state == State::Fall)
    {
		sourceX = 12 + 6 * 178;
        sourceY = 545;
        sourceHeight = 185;
    }

    const int drawY = static_cast<int>(playerY - cameraY);
	// 左向きのときは描画先の左右を入れ替えて反転する。
	if (facingLeft)
	{
		DrawRectExtendGraph(playerX + 80, drawY, playerX, drawY + 90,
			sourceX, sourceY, 178, sourceHeight, imageHandle, TRUE);
	}
	else
	{
		DrawRectExtendGraph(playerX, drawY, playerX + 80, drawY + 90,
			sourceX, sourceY, 178, sourceHeight, imageHandle, TRUE);
	}
    // キャラクターの上端が画面下に出たらゲームオーバー。
    if(playerY > cameraY + 854)
    {
        IsGameOver = true;
    }
    
}

void Character::Update()
{


    previousY = playerY;
    const int previousX = playerX;
	// ため開始の判定は横移動の後に行うため、押した次の更新から横移動を止める。
	if (isCharging)
	{
		movingHorizontally = false;
	}
	else
	{
		if (CheckHitKey(KEY_INPUT_A) || (CheckHitKey(KEY_INPUT_LEFT))) playerX -= 5;
		if (CheckHitKey(KEY_INPUT_D) || (CheckHitKey(KEY_INPUT_RIGHT))) playerX += 5;
		movingHorizontally = playerX != previousX;
		if (playerX < previousX) facingLeft = true;
		else if (playerX > previousX) facingLeft = false;
	}
    movingHorizontally = playerX != previousX;
    if (playerX < previousX) facingLeft = true;
    else if (playerX > previousX) facingLeft = false;

    const bool jumpPressed = CheckHitKey(KEY_INPUT_SPACE) || CheckHitKey(KEY_INPUT_UP);
    // 接地中に押し始めた時刻を記録し、最大1.5秒までためる。
    if (onGround && jumpPressed)
    {
        if (!isCharging)
        {
            PushStartTime = GetNowCount();
            isCharging = true;
        }
        PushCount = GetNowCount() - PushStartTime;
        if (PushCount > 1500) PushCount = 1500;
    }
    else if (isCharging)
    {
        if (onGround && !jumpPressed)
        {
            PushCount = GetNowCount() - PushStartTime;
            if (PushCount > 1500) PushCount = 1500;
            // キーを離した時点のため時間に応じて、上向きの初速を9から15.5まで変える。
            velocityY = -(9.0f + 6.5f * (PushCount / 1500.0f));
            onGround = false;
        }
        isCharging = false;
        PushCount = 0;
    }

    velocityY += 0.5f;
    playerY += velocityY;
    state = onGround ? (playerX == previousX ? State::Idle : State::Run)
                     : (velocityY < 0.0f ? State::Jump : State::Fall);
}

void Character::CheckLanding(float left, float right, float top)
{
    // 画像の左右の余白を除き、中央の30ピクセルで足場との重なりを調べる。
    const bool overlaps = playerX + 55 > left && playerX + 25 < right;
    onGround = false;
    // 落下中に足元が上から足場の上面を通過したときだけ着地する。
    if (velocityY >= 0.0f && overlaps &&
        previousY + FootOffset <= top && playerY + FootOffset >= top)
    {
        playerY = top - FootOffset;
        velocityY = 0.0f;
        onGround = true;
        state = movingHorizontally ? State::Run : State::Idle;
    }
    // ためはここでは消さない。別の足場に立っているときも消えてしまうため、Updateに任せる。
    if (!onGround)
    {
        state = velocityY < 0.0f ? State::Jump : State::Fall;
    }
}
int Character::GetX() const
{
	return playerX;
}

float Character::GetY() const
{
    return playerY;
}

bool Character::GetIsGameOver() const
{
    return IsGameOver;
}

bool Character::GetIsOnGround() const
{
    return onGround;
}
  

void Character::UpdateAnimation()
{
    // 動作が変わったときだけ先頭のコマに戻す。
    if (state != animationState)
    {
        animation.Reset();
        animationState = state;
    }
    if (state == State::Run)
    {
        animation.SetFrameInterval(6);
        animation.Update();
    }
    else if (state == State::Idle)
    {
        animation.SetFrameInterval(32);
        animation.Update();
    }
}