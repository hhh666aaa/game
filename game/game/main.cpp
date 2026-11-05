#include"board.h"
#include<iostream>
#include<cstdlib>
#include<ctime>	
#include"game.h"
using namespace std;

int main() {
	srand(time(nullptr));
	//	Board b(8, 8,5);
	//b.Print();
	///*int r1, c1, r2, c2;
	//cin >> r1 >> c1 >> r2 >> c2;
	//b.Swap(r1,c1,r2,c2);
	//b.Print();*/

	//auto eliminates = b.FindEliminates();
	//for(int i = 0; i < eliminates.size(); ++i) {
	//	cout << "消除位置: (" << eliminates[i].r << ", " << eliminates[i].c << ")" << endl;
	//}

	//b.RemoveEliminate(eliminates);
	//b.Print();	
	//cout << endl;
	//b.Drop();
	//b.Print();
	//cout << endl;
	//b.FillEmpty();
	//b.Print();
	//cout << endl;
	//b.ProcessEliminates();
	Game game(8, 8, 5, 20, 50);// 创建一个8x8的棋盘，5种类型，20步，目标分数50
	for(int i=0;i<4;i++){
		for(int j=0;j<8;j++){
			game.board.board[i][j] = 3;
		}
		
	}
	game.Run(); // 运行游戏
	return 0;
}