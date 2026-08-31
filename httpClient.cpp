#include "httpClient.h"
#include <curl/curl.h>
#include <sstream>
#include <iostream>

// CURLのレスポンス受け取り用コールバック（そのまま使えます）
static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

// 【GET】ランキング一覧の取得
std::future<std::string> GetAllScoresAsync() {
    return std::async(std::launch::async, []() -> std::string {
        CURL* curl = curl_easy_init();
        if (!curl) return "CURL初期化エラー";

        std::string response;
        curl_easy_setopt(curl, CURLOPT_URL, "http://localhost:3000/scores"); // URLを変更
        curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        CURLcode res = curl_easy_perform(curl);
        curl_easy_cleanup(curl);

        if (res != CURLE_OK) {
            return std::string("取得エラー: ") + curl_easy_strerror(res);
        }

        return response;
        });
}

// 【POST】スコアの送信
std::future<std::string> PostScoreAsync(int score) { // 引数をint型のscoreに変更
    return std::async(std::launch::async, [score]() -> std::string {
        CURL* curl = curl_easy_init();
        if (!curl) return "CURL初期化エラー";

        // 送信するJSON文字列を作成 {"score": 100} のような形にする
        std::string bodyStr = "{\"score\":" + std::to_string(score) + "}";

        struct curl_slist* headers = nullptr;
        headers = curl_slist_append(headers, "Content-Type: application/json");

        std::string response;
        curl_easy_setopt(curl, CURLOPT_URL, "http://localhost:3000/scores"); // URLを変更
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_POST, 1L);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, bodyStr.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        CURLcode res = curl_easy_perform(curl);

        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);

        if (res != CURLE_OK) {
            return std::string("送信エラー: ") + curl_easy_strerror(res);
        }

        return response;
        });
}