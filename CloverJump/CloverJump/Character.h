#pragma once
#include"Animation.h"
// プレイヤーの移動、ためジャンプ、着地、表示をまとめる。
class Character
{
private:
    enum class State { Idle, Run, Jump, Fall };
    State state = State::Idle;
    Animation animation;
    // 前回の表示状態。動作の切り替わりを検出する。
    State animationState = State::Idle;
    bool facingLeft = false;
    bool movingHorizontally = false;  // この更新で横に動いたか
    int playerX = 200;
    float playerY = 696.0f;
    float previousY = 696.0f;  // 移動前のY座標。足場の上面を通過したかの判定に使う。
    // 1回の更新で移動するピクセル数。上向きが負、下向きが正。
    float velocityY = 0.0f;
    // 画像下部の余白を除き、描画位置から靴底までの距離を着地判定に使う。
    static constexpr float FootOffset = 82.0f;
    int PushCount = 0;  // ため時間（ミリ秒）
    int PushStartTime = 0;  // ため始めた時刻（ミリ秒）
    bool isCharging = false;
    bool onGround = true;
    int imageHandle = -1;
	bool IsGameOver = false;
public:
    void Load();
    void Draw(float CameraY);
    void Update();
    void UpdateAnimation();
    // 移動後に足場の左端・右端・上面のワールド座標を渡す。
    void CheckLanding(float left, float right, float top);
    int GetX() const;
    float GetY() const;
    bool GetIsGameOver() const;
    bool GetIsOnGround()const;
};