#pragma once
#include<vector>
#include<iostream>
using namespace std;

  struct Eliminate { 
      int r, c;
  };

class Board {
public://测试用
    int rows, cols;
    vector<vector<int>> board;  
	int maxType; 
public:
    Board(int r, int c,int maxtype);
    void Print() const;
    
    bool Swap(int r1, int c1, int r2, int c2);
    bool IsAdjacent(int r1, int c1, int r2, int c2);

 
  
    vector<Eliminate> FindEliminates()const;//只是找消除点，不改变棋盘  

    
    void RemoveEliminate(const vector<Eliminate>& matches);
    void Drop();       
    void FillEmpty();

    
    int ProcessEliminates();//非const可以调const，const只能调const，ProcessEliminates调了FindEliminates， RemoveEliminate，Drop，FillEmpty

    bool HasValidMove(); 


};

