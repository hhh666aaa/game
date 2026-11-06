#pragma once
#include<vector>
#include<iostream>
using namespace std;

//消除点的结构体
  struct Eliminate { 
      int r, c;
  };


  //棋盘类
class Board {
public://测试用
    int rows, cols;
    vector<vector<int>> board;  
	int maxType; 
public:
    Board(int r, int c,int maxtype);
    void Print() const;
    
	bool Swap(int r1, int c1, int r2, int c2);//用IsAdjacent判断，交换两个位置的元素，返回是否成功交换
	bool IsAdjacent(int r1, int c1, int r2, int c2);//判断两个位置是否相邻，返回是否相邻

    vector<Eliminate> FindEliminates()const;//只是找出消除点集合，不改变棋盘  
	void RemoveEliminate(const vector<Eliminate>& eliminates);//根据消除点集合，改变棋盘，置零。。。形参名字.h和.cpp要尽量一样，const引用传参，避免拷贝，保证不修改实参

	void Drop(); //非0下落，0上浮，改变棋盘      
	void FillEmpty();//Drop之后，随机填充0的位置，改变棋盘

    
    int ProcessEliminates();//非const可以调const，const只能调const，ProcessEliminates调了FindEliminates， RemoveEliminate，Drop，FillEmpty,循环：消除->填充-打印
	//返回消除的总个数，循环直到没有消除点为止，改变棋盘

	bool HasValidMove(); //判断是否还可以交换后产生三消，返回是否有有效移动，如果没有有效移动，游戏结束


};

