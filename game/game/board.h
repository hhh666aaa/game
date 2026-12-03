#pragma once
#include<vector>
#include<iostream>
#include"tile.h"
#include <algorithm>
#include<iomanip>
#include<cstdlib>
#include <cassert>
#include <climits>
using std::cout;
using std::cin;
using std::vector;
using std::endl;
using std::max;


//消除点的结构体
struct Eliminate {
	int r, c;
};




//棋盘类
class Board {
	//public://测试用
	int rows, cols;
	vector<vector<Tile>> board;
	std::mt19937 rng_; //随机发生器
	int hintR1_ = 0, hintC1_ = 0, hintR2_ = 0, hintC2_ = 0; //SetHint用到,两个位置都有可能生成炸弹
	

	/*int maxType; 用不到了*/
public:


	Board(int r, int c);
	void Print() const;

	bool Swap(int r1, int c1, int r2, int c2);//用IsAdjacent判断，交换两个位置的元素，返回是否成功交换
	bool IsAdjacent(int r1, int c1, int r2, int c2);//判断两个位置是否相邻，返回是否相邻

	vector<Eliminate> FindEliminates()const;//只是找出消除点集合，不改变棋盘  no
	void RemoveEliminate(const vector<Eliminate>& eliminates);//根据消除点集合，改变棋盘，置零。。。形参名字.h和.cpp要尽量一样，const引用传参，避免拷贝，保证不修改实参

	void Drop(); //非0下落，0上浮，改变棋盘      
	void FillEmpty();//Drop之后，随机填充0的位置，改变棋盘


	int ProcessEliminates();//非const可以调const，const只能调const，ProcessEliminates调了FindEliminates， RemoveEliminate，Drop，FillEmpty,循环：消除->填充-打印
	//返回消除的总个数，循环直到没有消除点为止，改变棋盘

	bool HasValidMove(); //判断是否还可以交换后产生三消，返回是否有有效移动，如果没有有效移动，游戏结束

	bool InRange(int r, int c) const;                        // 越界检查，Swap/输入都要用
	bool WouldEliminates(int r1, int c1, int r2, int c2);            // 试交换→判定→换回，棋盘不变
	void SetHint(int r1, int c1, int r2, int c2); // 记住玩家点了哪格，决定特殊棋子生成位置
	

	

	bool IsSafeToPlace(int r, int c, int testColor) const;
	int PickColorAvoidingMatch(int r, int c);

	//炸弹相关新增声明
	vector<Eliminate> ExpandSpecial(vector<Eliminate>& eliminates);
	void PlanSpecials(vector<Eliminate>& eliminates);

	// 判断两个位置是否至少有一个是炸弹
	bool IsSwapWithSpecial(int r1, int c1, int r2, int c2) const;
	// 处理交换触发的炸弹爆炸，返回直接产生的消除列表
	vector<Eliminate> DetonateSwappedSpecials(int r1, int c1, int r2, int c2);
	// 重载：支持传入初始消除集合启动连锁
	int ProcessEliminates(vector<Eliminate> initialElim);

};

