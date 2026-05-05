#include "DxLib.h"
#include <vector>

struct Object {
    float x, y;
    int type; // 0: 得点(青), 1: 罠(赤)
    bool active;
};

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    // 1. DxLib初期化設定
    ChangeWindowMode(TRUE);
    if (DxLib_Init() == -1) return -1;
    SetDrawScreen(DX_SCREEN_BACK);

    // プレイヤーデータ
    float px = 320.0f;
    float py = 400.0f;
    int score = 0;

    // オブジェクト管理
    std::vector<Object> objects;
    int spawnTimer = 0;

    // 2. メインループ
    while (ProcessMessage() == 0 && CheckHitKey(KEY_INPUT_ESCAPE) == 0) {
        ClearDrawScreen();

        // --- 入力処理 ---
        if (CheckHitKey(KEY_INPUT_LEFT)) px -= 5.0f;
        if (CheckHitKey(KEY_INPUT_RIGHT)) px += 5.0f;

        // --- 生成処理 (60フレームに1回) ---
        if (++spawnTimer > 60) {
            Object obj;
            obj.x = (float)GetRand(620);
            obj.y = -20.0f;
            obj.type = (GetRand(10) < 7) ? 0 : 1; // 70%で得点、30%で罠
            obj.active = true;
            objects.push_back(obj);
            spawnTimer = 0;
        }

        // --- 更新・判定処理 ---
        for (auto& obj : objects) {
            if (!obj.active) continue;

            obj.y += 3.0f; // 落下速度

            // 当たり判定 (単純な矩形重なり判定)
            if (obj.x < px + 30 && px < obj.x + 20 &&
                obj.y < py + 30 && py < obj.y + 20) {
                obj.active = false;
                if (obj.type == 0) score += 100; // 青を拾った
                else score -= 500;               // 赤に当たった
            }

            // 画面外に出たら無効化
            if (obj.y > 480) obj.active = false;
        }

        // --- 描画処理 ---
        // プレイヤー (白)
        DrawBox((int)px, (int)py, (int)px + 30, (int)py + 30, GetColor(255, 255, 255), TRUE);

        for (const auto& obj : objects) {
            if (!obj.active) continue;
            unsigned int color = (obj.type == 0) ? GetColor(0, 0, 255) : GetColor(255, 0, 0);
            DrawBox((int)obj.x, (int)obj.y, (int)obj.x + 20, (int)obj.y + 20, color, TRUE);
        }

        DrawFormatString(0, 0, GetColor(255, 255, 255), "SCORE: %d", score);

        ScreenFlip();
    }

    DxLib_End();
    return 0;
}
