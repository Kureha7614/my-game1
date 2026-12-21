#include "DxLib.h"
#include "Game.h"

int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int)
{
    SetMainWindowText("クローバージャンプ");
    ChangeWindowMode(TRUE);
    SetGraphMode(480, 854, 32);
    // 垂直同期を待たず、経過時間を使って更新のタイミングを決める。
    SetWaitVSyncFlag(FALSE);
    if (DxLib_Init() == -1) return -1;
    SetDrawScreen(DX_SCREEN_BACK);

    Game game;
    game.Load();

    // 1回の更新は1/60秒。時刻と経過時間の単位はマイクロ秒。
    const double step = 1000000.0 / 60.0;
    LONGLONG previousTime = GetNowHiPerformanceCount();
    double accumulated = 0.0;
    // ウィンドウを閉じる、Escを押す、タイトルで「やめる」を決定する、のどれかで終了する。
    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0 && game.GetIsQuit() == 0)
    {
        const LONGLONG now = GetNowHiPerformanceCount();
        double elapsed = static_cast<double>(now - previousTime);
        previousTime = now;
        // ウィンドウ移動などで処理が止まっても、追いつくための更新は最大100ミリ秒分に抑える。
        if (elapsed > 100000.0) elapsed = 100000.0;
        accumulated += elapsed;
        bool updated = false;
        // 更新に使い切れなかった時間は次のループに持ち越す。
        while (accumulated >= step)
        {
            game.Update();
            accumulated -= step;
            updated = true;
        }
        // 複数回更新した場合も、最後の状態だけを描画する。
        if (updated)
        {
            ClearDrawScreen();
            game.Draw();
            ScreenFlip();
        }
        // 次の更新までの空回りを減らす。
        WaitTimer(1);
    }
    DxLib_End();
    return 0;
}