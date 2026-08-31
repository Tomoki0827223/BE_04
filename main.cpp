#include "httpClient.h"
#include <Novice.h>
#include "json.hpp"
#include <sstream>

const char kWindowTitle[] = "LE4D_25_ムラタ_トモキ"; // ※自分の学籍番号に変更してください

// 状態を管理するための列挙型
enum GameState { PLAYING, RANKING };

// Windowsアプリでのエントリーポイント(main関数)
int WINAPI WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int) {

	// ライブラリの初期化
	Novice::Initialize(kWindowTitle, 1280, 720);

	// キー入力結果を受け取る箱
	char keys[256] = {0};
	char preKeys[256] = {0};

	// --- 必要な変数を初期化 ---
	GameState state = PLAYING;
	int currentScore = 0;
	std::string rankingText = "";
	bool sent = false;

	// ウィンドウの×ボタンが押されるまでループ
	while (Novice::ProcessMessage() == 0) {
		// フレームの開始
		Novice::BeginFrame();

		// キー入力を受け取る
		memcpy(preKeys, keys, 256);
		Novice::GetHitKeyStateAll(keys);

		///
		/// ↓更新処理ここから
		///
		switch (state) {
		case PLAYING:
			// スペースキーで加速（スコア加算）
			if (keys[DIK_SPACE] != 0 && preKeys[DIK_SPACE] == 0) {
				currentScore += 10;
			}

			// エンターキーで走り込み終了、記録送信
			if (keys[DIK_RETURN] != 0 && preKeys[DIK_RETURN] == 0 && !sent) {
				sent = true;

				// 非同期通信でスコアを送信＆ランキングを取得
				std::string postRes = PostScoreAsync(currentScore).get();
				std::string allScoresJson = GetAllScoresAsync().get();

				try {
					nlohmann::json j = nlohmann::json::parse(allScoresJson);
					rankingText = "Ranking Top 5:\n";
					int i = 0;
					for (const auto& entry : j) {
						int rankScore = entry["score"];
						rankingText += std::to_string(i + 1) + ". " + std::to_string(rankScore) + " km/h\n";
						++i;
					}
				} catch (...) {
					rankingText = "[Ranking Error]";
				}

				// 状態をランキング画面へ移行
				state = RANKING;
			}
			break;

		case RANKING:
			// スペースキーでリトライ
			if (keys[DIK_SPACE] != 0 && preKeys[DIK_SPACE] == 0) {
				state = PLAYING;
				currentScore = 0;
				sent = false;
			}
			break;
		}
		///
		/// ↑更新処理ここまで
		///

		///
		/// ↓描画処理ここから
		///
		switch (state) {
		case PLAYING:
			Novice::ScreenPrintf(10, 10, "Speed/Score: %d km/h", currentScore);
			Novice::ScreenPrintf(10, 30, "Hit SPACE to accelerate, ENTER to finish run!");
			break;

		case RANKING:
			// 改行区切りのランキングテキストを1行ずつ取り出して描画
			std::istringstream iss(rankingText);
			std::string line;
			int y = 200;
			while (std::getline(iss, line)) {
				Novice::ScreenPrintf(480, y, "%s", line.c_str());
				y += 20;
			}
			Novice::ScreenPrintf(480, 400, "Press SPACE to try again");
			break;
		}
		///
		/// ↑描画処理ここまで
		///

		// フレームの終了
		Novice::EndFrame();

		// ESCキーが押されたらループを抜ける
		if (preKeys[DIK_ESCAPE] == 0 && keys[DIK_ESCAPE] != 0) {
			break;
		}
	}

	// ライブラリの終了
	Novice::Finalize();
	return 0;
}