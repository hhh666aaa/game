#include"board.h"
#include<iostream>
#include<cstdlib>
#include<ctime>	
using namespace std;

int main() {
	srand(time(nullptr));
		Board b(8, 8,5);
	b.Print();
	/*int r1, c1, r2, c2;
	cin >> r1 >> c1 >> r2 >> c2;
	b.Swap(r1,c1,r2,c2);
	b.Print();*/

	auto eliminates = b.FindEliminates();
	for(int i = 0; i < eliminates.size(); ++i) {
		cout << "Ïû³ýÎ»ÖÃ: (" << eliminates[i].r << ", " << eliminates[i].c << ")" << endl;
	}

	b.RemoveEliminate(eliminates);
	b.Print();	
	cout << endl;
	b.Drop();
	b.Print();
	cout << endl;
	b.FillEmpty();
	b.Print();
	cout << endl;
	b.ProcessEliminates();

	return 0;
}