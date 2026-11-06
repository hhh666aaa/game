#include"game.h"

Game::Game(int r, int c, int maxtype, int movesLeft,int targetScore)
	: board(r, c, maxtype), score(0), movesLeft(movesLeft), targetScore(targetScore)//初始化列表,score一般初始化为0
{
	
}

void Game::Run()
{

	while (!IsWin() && !IsGameOver())//赢了或者游戏结束就退出循环
	{
		board.Print();
		cout << "当前分数: " << score
			<< ", 剩余步数: " << movesLeft
			<< " | 目标: " << targetScore << endl;
		cout << "请输入要交换的两个位置 (r1 c1 r2 c2): ";
		int r1, c1, r2, c2;
		cin >> r1 >> c1 >> r2 >> c2;
		if (board.Swap(r1, c1, r2, c2))
		{
			
			int eliminated = board.ProcessEliminates();
			if (eliminated > 0)
			{
				score += eliminated;
				movesLeft--;//只在成功消除后才减少步数
			}
			else
			{
				cout << "没有消除，交换无效。" << endl;
				board.Swap(r1, c1, r2, c2); // 交换回去
			}
		}
		else
		{
			//Swap函数内部已经提示不相邻无法交换,请重新输入
		}
	}

	if (IsWin()) {
		
			cout<< "恭喜通关！最终得分: " << score << endl;
	}
	else {
	
			cout<< "游戏结束，未达标。得分: " <<score
			<< " / 目标: " << targetScore << endl;
	}

}// 主循环：打印 → 读输入  → 处理 → 判断胜负
bool Game:: IsWin() const
{
	return score >= targetScore;

}
bool Game:: IsGameOver() //判断游戏是否结束
{
	return movesLeft <= 0 || !board.HasValidMove();

}