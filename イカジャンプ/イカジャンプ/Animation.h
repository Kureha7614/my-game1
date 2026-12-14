#pragma once
// 指定した更新回数ごとにコマを進め、最後のコマの次は先頭に戻る。
class Animation
{
private:
	int currentFrame = 0;
	int frameCount = 1;
	int frameTimer = 0;
	int frameInterval = 32;  // 次のコマまでの更新回数
public:
	void Update();
	void Reset();
	int GetCurrentFrame() const;
	// コマ数は1以上を指定する。変更時に先頭から再生し直す。
	void SetFrameCount(int count);
    void SetFrameInterval(int interval);
};