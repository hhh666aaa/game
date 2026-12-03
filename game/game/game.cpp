#include"game.h"
using std::cout;
using std::cin;
using std::endl;

Game::Game(int r, int c, int movesLeft, int targetScore)
    : board(r, c), score(0), movesLeft(movesLeft),
      targetScore(targetScore) // 初始化列表,score一般初始化为0
{
	
}

void Game::Run()
{

	while (!IsWin() && !IsGameOver())//赢了或者游戏结束就退出循环
	{
		/*if (!board.HasValidMove()) {
			cout << "无可行走法，自动重排。\n";
			if (!board.Shuffle()) { cout << "重排失败，结束。\n"; break; }1
		}*///为什么要重排？没有可行走法就结束游戏不就行了？


		board.Print();
		cout << "当前分数: " << score
			<< ", 剩余步数: " << movesLeft
			<< " | 目标: " << targetScore << endl;
		cout << "请输入要交换的两个位置 (r1 c1 r2 c2): ";
		int r1, c1, r2, c2;

		if (!(cin >> r1 >> c1 >> r2 >> c2)) {
			if (cin.eof()) return;     // 读到文件末尾，直接退出
			cin.clear();               // 清除cin错误标志
			cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // 丢掉这一行错误输入
			cout << "输入格式不对，需要 4 个整数。\n";
			continue;
		}
		            
		if (!board.InRange(r1, c1) || !board.InRange(r2, c2)) {
			cout << "超出棋盘范围。\n";
			continue;
		}

		/*board.SetHint(r1, c1);
		if (!board.WouldMatch(r1, c1, r2, c2)) { cout << "这个交换不会产生消除，不算一步。\n"; continue; }
		board.Swap(r1, c1, r2, c2);
		score += board.Resolve();
		--movesLeft;*///这不是没管相邻的事

		board.SetHint(r1, c1,r2,c2); //记录交换起点，供PlanSpecials生成炸弹
			

		if (board.Swap(r1, c1, r2, c2))
		{
			bool hasSpecial = board.IsSwapWithSpecial(r1, c1, r2, c2);
			int eliminated = 0;
			


			if (hasSpecial) {
				// 带炸弹交换：直接引爆，不回退
				auto initElim = board.DetonateSwappedSpecials(r1, c1, r2, c2);
				eliminated
					= board.ProcessEliminates(std::move(initElim));//右值给左？这对吗？
				score
					+= eliminated;
				movesLeft
					--;
			}
			else
			{
			 eliminated = board.ProcessEliminates();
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
