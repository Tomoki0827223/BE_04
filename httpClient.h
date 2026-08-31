#pragma once
#include <string>
#include <future>

// スコア用の2つの関数だけあれば十分です
std::future<std::string> GetAllScoresAsync();
std::future<std::string> PostScoreAsync(int score);