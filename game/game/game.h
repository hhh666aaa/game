#pragma once
#include"board.h"
#include <limits>   // numeric_limits
using std::cout;
using std::cin;
using std::endl;

//游戏类
class Game {
//public://测试用
	Board board;//棋盘对象
	int score;//分数
	int movesLeft;//剩余步数
	int targetScore;//目标分数
public:
	Game(int r, int c, int movesLeft,int targetScore);
    void Run();  // 主循环：打印 → 读输入 → 交换 → 处理 → 判断胜负
	bool IsWin() const;//判断是否胜利:分数达到目标分数
	bool IsGameOver();//判断游戏是否结束:步数为0或者没有有效移动
};
