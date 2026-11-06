#include"board.h"

Board::Board(int r, int c,int maxtype) {
	this->rows = r;
	this->cols = c;
    this->maxType = maxtype;
	for(int i = 0; i < rows; ++i) {
		vector<int> row;
		for(int j = 0; j < cols; ++j) {
			row.push_back(rand() %maxType+1); 
		}
		board.push_back(row);
	}
}

void Board::Print() const {//这打印不舒服，还有就是坐标越界的问题，应该在Game里判断输入的坐标是否合法
	for(int i=0; i < rows; ++i) {
		for(int j = 0; j < cols; ++j) {
			cout << board[i][j] << " ";
		}
		cout << endl;
	}

}


bool Board::Swap(int r1, int c1, int r2, int c2) {//在Game的Run()里调用
	
	if(this->IsAdjacent(r1, c1, r2, c2)==1) {
		auto temp = board[r1][c1];
		board[r1][c1] = board[r2][c2];
		board[r2][c2] = temp;
        return true;
	}
	else {
		cout << "不相邻无法交换,请重新输入" << endl;
		return false;
	}
	
}

bool Board::IsAdjacent(int r1, int c1, int r2, int c2) {//给我Swap用
	
	int dr = abs(r1 - r2);
	int dc = abs(c1 - c2);
	
	return dr + dc == 1;
}

vector<Eliminate> Board::FindEliminates() const{
    
    vector<vector<bool>> isEliminate(rows, vector<bool>(cols, false));

   
    for (int i = 0; i < rows; i++) {
        int sameCount = 1; 
        for (int j = 1; j < cols; j++) {
           
            if (board[i][j] != 0 && board[i][j] == board[i][j - 1]) {
                sameCount++;
            }
            else {
               
                if (sameCount >= 3) {
                   
                    for (int k = j - sameCount; k < j; k++) {
                        isEliminate[i][k] = true;
                    }
                }
                sameCount = 1; 
            }
        }
        
        if (sameCount >= 3) {
            for (int k = cols - sameCount; k < cols; k++) {
                isEliminate[i][k] = true;
            }
        }
    }

    
    for (int j = 0; j < cols; j++) {
        int sameCount = 1;
        for (int i = 1; i < rows; i++) {
            if (board[i][j] != 0 && board[i][j] == board[i - 1][j]) {
                sameCount++;
            }
            else {
                if (sameCount >= 3) {
                    for (int k = i - sameCount; k < i; k++) {
                        isEliminate[k][j] = true;
                    }
                }
                sameCount = 1;
            }
        }
       
        if (sameCount >= 3) {
            for (int k = rows - sameCount; k < rows; k++) {
                isEliminate[k][j] = true;
            }
        }
    }

    
	vector<Eliminate> result;//消除点集合
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (isEliminate[i][j]) {
                result.push_back({ i, j }); 
            }
        }
    }
    return result;

}

void Board::RemoveEliminate(const vector<Eliminate>& eliminates)//const,,,,,
{
    for (const auto& e : eliminates)
    {
        board[e.r][e.c] = 0;
    }

}




void Board::Drop() {
    for (int j = 0; j < cols; j++) {
        int writeRow = rows - 1; 
        for (int i = rows - 1; i >= 0; i--) 
        {
            if (board[i][j] != 0)
            { 
                board[writeRow][j] = board[i][j]; 
                if (writeRow != i)
                {
                    board[i][j] = 0; 
                }
                writeRow--; 
            }
        }
    }
}


void Board::FillEmpty() {
    for (int j = 0; j < cols; j++) {
        for (int i = 0; i < rows; i++) {
            if (board[i][j] == 0) {
                board[i][j] = rand() % maxType + 1; 
            }
        }
    }
}

int Board::ProcessEliminates()
{
    int totalEliminated = 0;
    while (true)
    {
        auto eliminates = FindEliminates();
        if (eliminates.empty())
        {
            break; 
        }
        totalEliminated += eliminates.size(); 
        RemoveEliminate(eliminates);
        Drop();
        FillEmpty();
		Print();
        cout << endl;
    }
	return totalEliminated;
}


bool Board::HasValidMove() 
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
			// 尝试与右边的元素交换
            if (j + 1 < cols) 
            { 
                swap(board[i][j], board[i][j + 1]);
                if (!FindEliminates().empty()) 
                { 
                    swap(board[i][j], board[i][j + 1]); 
                    return true;
                }
                swap(board[i][j], board[i][j + 1]); 
            }
			// 尝试与下边的元素交换
            if (i + 1 < rows) 
            { 
                swap(board[i][j], board[i + 1][j]);
                if (!FindEliminates().empty()) {
                    swap(board[i][j], board[i + 1][j]);
                    return true;
                }
                swap(board[i][j], board[i + 1][j]);
            }
        }
    }
    return false; 
}
