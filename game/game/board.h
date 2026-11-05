#pragma once
#include<vector>
#include<iostream>
using namespace std;

  struct Eliminate { 
      int r, c;
  };

class Board {
    int rows, cols;
    vector<vector<int>> board;  
	int maxType;  // 最大类型数
public:
    Board(int r, int c,int maxtype);
    void Print() const;
    
    void Swap(int r1, int c1, int r2, int c2);
    bool IsAdjacent(int r1, int c1, int r2, int c2);

 
  
    vector<Eliminate> FindEliminates();  // 返回所有需要消除的位置

    // Board 里加
    void RemoveEliminate(const vector<Eliminate>& matches);
    void Drop();       // 每列压缩：非零下沉，零上浮
    void FillEmpty();  // 顶部空位填随机新格子
};

