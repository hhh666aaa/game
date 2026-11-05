#pragma once
#include"board.h"
using namespace std;

class Game {
public://测试用
    Board board;
    int score;
    int movesLeft;
    int targetScore;
public:
	Game(int r, int c, int maxtype, int movesLeft,int targetScore);
    void Run();  // 主循环：打印 → 读输入 → 交换 → 处理 → 判断胜负
    bool IsWin() const;
    bool IsGameOver() ;
};
