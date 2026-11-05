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
	int maxType; 
public:
    Board(int r, int c,int maxtype);
    void Print() const;
    
    void Swap(int r1, int c1, int r2, int c2);
    bool IsAdjacent(int r1, int c1, int r2, int c2);

 
  
    vector<Eliminate> FindEliminates();  

    
    void RemoveEliminate(const vector<Eliminate>& matches);
    void Drop();       
    void FillEmpty();

    
    int ProcessEliminates(); 

};

