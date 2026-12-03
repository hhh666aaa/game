#include"board.h"



Board::Board(int r, int c) {
	this->rows = r;
	this->cols = c;
    board.resize(rows, vector<Tile>(cols));//要重载？
     std::random_device rd;
      //rng_(rd());这么写竟然不行
	 rng_.seed(rd());
      //初始化棋盘
	for(int i = 0; i < rows; ++i) 
    {
		vector<Tile> row;
		for(int j = 0; j < cols; ++j)
        {
	

			int color = PickColorAvoidingMatch(i, j);//开局不让出现三连，填充空格时也不让出现三连;
            //第i行还没有构建完成，调用PickColorAvoidingMatch(i,j)时会访问越界，要先resize占好位置，再逐个填充颜色，保证访问 board 时下标始终合法
            Tile tile{ color,0 }; //先不要炸弹，全部普通

			board[i][j] = tile;
		}
		

	}

    std::uniform_int_distribution<int> bombType(1, 4); //1行炸弹，2列炸弹
    std::uniform_int_distribution<int> rand100(0, 99);

	//放初始化炸弹
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (rand100(rng_) < 2) // 2%概率升级成炸弹，数值自己调
            {
                if (rand100(rng_) < 50) // 50%概率升级成行炸弹或列炸弹
                {
                    board[i][j].special = bombType(rng_); // 1行炸弹，2列炸弹
                }
                else if (rand100(rng_) < 80) // 30%概率升级成颜色炸弹
                {
                    board[i][j].special = 3; // 颜色炸弹
                }
                else // 20%概率升级成十字炸弹
                {
                    board[i][j].special = 4; // 十字炸弹
                }
                //board
                //    [i][j].special = bombType(rng_);//四种炸弹不应该相等概率我觉得
                //auto matches = FindEliminates();//已改炸弹没有颜色不会出现三连，最开始的格子凑不出三连现在加炸弹也没有
                //if (!matches.empty())//炸弹没有颜色吧，颜色炸弹才看交换格子产出炸弹
                //{
                //    board
                //        [i][j].special = 0; // 会产生三连，取消
                //}
            }
        }
    }
    
}

void Board::SetHint(int r1, int c1, int r2, int c2)// 记住玩家点了哪格，决定特殊棋子生成位置
{
    hintR1_ = r1;
    hintC1_ = c1;
    hintR2_ = r2;
    hintC2_ = c2;
}
void Board::Print() const {//这打印不舒服，还有就是坐标越界的问题，应该在Game里判断输入的坐标是否合法
    std::cout << "    ";
    for (int c = 0; c < cols; ++c)
    {
        std::cout << std::setw(2) << (c);
       
            
    }
    std::cout << "\n";
    for (int i = 0; i < rows; ++i) 
    {

        std::cout << std::setw(3) << (i) << " ";
        for (int j = 0; j < cols; ++j) std::cout << std::setw(2) << board[i][j];
        std ::cout << "\n";
           
    }
}


bool Board::Swap(int r1, int c1, int r2, int c2) {//在Game的Run()里调用


    if (!InRange(r1, c1) || !InRange(r2, c2) || !IsAdjacent(r1, c1, r2, c2))
    {
        cout << "输入越界或不相邻无法交换,请重新输入" << endl;
        return false;
    }
    
     std::swap(board[r1][c1], board[r2][c2]);
     return true;
	
}

bool Board::IsAdjacent(int r1, int c1, int r2, int c2) {//给我Swap用
	
	int dr = abs(r1 - r2);//#include <cstdlib>
	int dc = abs(c1 - c2);
	
	return dr + dc == 1;
}

vector<Eliminate> Board::FindEliminates() const{
    
    vector<vector<char>> isEliminate(rows, vector<char>(cols, 0));//vector<bool> 是标准库单独搞出来的特殊版本,有代理坑

   
    for (int i = 0; i < rows; i++) {
        int sameCount = 1; 

        //横向遍历
        for (int j = 1; j < cols; j++) 
        {
           
			if (board[i][j] == board[i][j - 1]) {//在补全之后不会有0空格所以不用判断空格:   !board[i][j].IsEmpty()
                sameCount++;
            }
            else {
               
                if (sameCount >= 3) {
                   
                    for (int k = j - sameCount; k < j; k++) {
                        isEliminate[i][k] = 1;
                    }
                }
                sameCount = 1; 
            }
        }
        
        if (sameCount >= 3) {
            for (int k = cols - sameCount; k < cols; k++) {
                isEliminate[i][k] = 1;
            }
        }
    }


	//竖向遍历
    for (int j = 0; j < cols; j++) {
        int sameCount = 1;
        for (int i = 1; i < rows; i++) {
            if ( board[i][j] == board[i - 1][j]) {
                sameCount++;
            }
            else {
                if (sameCount >= 3) {
                    for (int k = i - sameCount; k < i; k++) {
                        isEliminate[k][j] = 1;
                    }
                }
                sameCount = 1;
            }
        }
       
        if (sameCount >= 3) {
            for (int k = rows - sameCount; k < rows; k++) {
                isEliminate[k][j] = 1;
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
        board[e.r][e.c] = Tile{};
    }

}




void Board::Drop() {//非0下落，0上浮，改变棋盘
    for (int j = 0; j < cols; j++) {
        int writeRow = rows - 1; 
        for (int i = rows - 1; i >= 0; i--) 
        {
            if (!board[i][j].IsEmpty())
            { 
                board[writeRow][j] = board[i][j]; 
                if (writeRow != i)
                {
                    board[i][j] = Tile{};
                }
                writeRow--; 
            }
        }
    }
}


void Board::FillEmpty()  //默认填充没有炸弹，只有初始化和4、5、6连会出炸弹
{
    for (int j = 0; j < cols; j++) 
    {
        for (int i = 0; i < rows; i++)
        {
            if (board[i][j].IsEmpty())
            {
                board[i][j] = Tile{ PickColorAvoidingMatch(i,j), 0};
            }
        }
    }
}

int Board::ProcessEliminates()//普通情况
{
    int totalEliminated = 0;
    int chain = 1;
    while (true)
    {
        auto eliminates = FindEliminates();
        if (eliminates.empty())
        {
            break; 
        } 
        totalEliminated += eliminates.size()*chain; //原始点计分
		//普通情况下，炸弹不会包含在三消里，所以不需要扩展炸弹消除点
  //      auto addList = ExpandSpecial(eliminates);
		//totalEliminated += addList.size(); //炸弹扩展点计分,就计普通1倍分
       
        RemoveEliminate(eliminates);
		PlanSpecials(eliminates);//消除之后填充之前，生成炸弹
        Drop();
        FillEmpty();
		cout << "消除 " << eliminates.size() << " 个棋子，连锁 x" << chain << endl;
        chain++;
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

                // 有炸弹就是有效走法
                if (board[i][j].special != 0 || board[i][j + 1].special != 0)
                { return true;

                }
                   

               std::swap(board[i][j], board[i][j + 1]);
                if (!FindEliminates().empty()) 
                { 
                    std::swap(board[i][j], board[i][j + 1]); 
                    return true;
                }
              std::swap(board[i][j], board[i][j + 1]); 
            }
			// 尝试与下边的元素交换
            if (i + 1 < rows) 
            { 

                // 有炸弹就是有效走法
                if (board[i][j].special != 0 || board[i + 1][j].special != 0)
                {
                    return true;
                }

                std::swap(board[i][j], board[i + 1][j]);
                if (!FindEliminates().empty()) {
                    std::swap(board[i][j], board[i + 1][j]);
                    return true;
                }
               std::swap(board[i][j], board[i + 1][j]);
            }
        }
    }

    return false; 
}


bool Board::IsSafeToPlace(int r, int c, int testColor) const
{
    bool leftTwo = (c >= 2 && board[r][c - 1].color == testColor && board[r][c - 2].color == testColor);
    bool rightTwo = (c + 2 < cols && board[r][c + 1].color == testColor && board[r][c + 2].color == testColor);
    bool upTwo = (r >= 2 && board[r - 1][c].color == testColor && board[r - 2][c].color == testColor);
    bool downTwo = (r + 2 < rows && board[r + 1][c].color == testColor && board[r + 2][c].color == testColor);

    return !leftTwo && !rightTwo && !upTwo && !downTwo;
}

int Board::PickColorAvoidingMatch(int r, int c)//开局不让出现三连，填充空格时也不让出现三连
{
    std::vector<int> candidates{ 1,2,3,4,5 };
    std::shuffle(candidates.begin(), candidates.end(), rng_);
    for (int col : candidates)
    {
        if (IsSafeToPlace(r, c, col))
        {
            return col;
        }
    }
    return candidates[0];
}


bool Board::InRange(int r, int c) const// 越界检查，Swap/输入都要用
{
	return r >= 0 && r < rows && c >= 0 && c < cols;
}

bool Board::WouldEliminates(int r1, int c1, int r2, int c2)// 试交换→判定→换回，棋盘不变
{
    if (!InRange(r1, c1) || !InRange(r2, c2) || !IsAdjacent(r1, c1, r2, c2))
        return false;
    std::swap(board[r1][c1], board[r2][c2]);
    bool hasMatch = !FindEliminates().empty();
    std::swap(board[r1][c1], board[r2][c2]); //换回
    return hasMatch;
}

vector<Eliminate> Board::ExpandSpecial(vector<Eliminate>& eliminates)  
{
    vector
        <vector<bool>> mark(rows, vector<bool>(cols, false));
    for (auto& e : eliminates) mark[e.r][e.c] = true;
    vector
        <Eliminate> addList;

    // 用索引追赶：i 从0开始，一边遍历一边往 eliminates 尾部追加新格子
    // 新追加的炸弹格子会继续被遍历，实现连环引爆
    for (int i = 0; i < static_cast<int>(eliminates.size()); ++i)
    {
        int r = eliminates[i].r;
        int c = eliminates[i].c;
        Tile
            & t = board[r][c];

        // 不是炸弹，跳过
        if (t.special == 0) continue;

        // 辅助：标记未标记的格子，同时加入消除列表和追加列表
        auto addCell = [&](int rr, int cc) {
            if (!InRange(rr, cc) || mark[rr][cc]) return;
            mark
                [rr][cc] = true;
            eliminates
                .push_back({ rr, cc });
            addList
                .push_back({ rr, cc });
            };

        if (t.special == 1) // 行炸弹
        {
            for (int cc = 0; cc < cols; ++cc) addCell(r, cc);
        }
        else if (t.special == 2) // 列炸弹
        {
            for (int rr = 0; rr < rows; ++rr) addCell(rr, c);
        }
        else if (t.special == 3) // 颜色炸弹
        {
            int bombColor = t.color;
            for (int rr = 0; rr < rows; ++rr)
                for (int cc = 0; cc < cols; ++cc)
                    if (board[rr][cc].color == bombColor)
                        addCell(rr, cc);
        }
        else if (t.special == 4) // 十字炸弹
        {
            for (int cc = 0; cc < cols; ++cc) addCell(r, cc);
            for (int rr = 0; rr < rows; ++rr) addCell(rr, c);
        }

        // 引爆后置空特殊标记，避免重复处理
        t
            .special = 0;
    }

    return addList;
}

void Board::PlanSpecials(vector<Eliminate>& eliminates)
{
    if (eliminates.empty()) return;
    int total = static_cast<int>(eliminates.size());
    if (total < 4) return; // 少于4个消除点不生成特殊块

    // 1. 构建消除标记矩阵，方便计算连续段和交叉点
    vector<vector<bool>> mark(rows, vector<bool>(cols, false));
    for (const auto& e : eliminates) {
        mark[e.r][e.c] = true;
    }

    // 2. 计算横向最长连续消除长度
    int maxH = 0;
    for (int i = 0; i < rows; ++i) {
        int cnt = 0;
        for (int j = 0; j < cols; ++j) {
            cnt = mark[i][j] ? cnt + 1 : 0;
            maxH = max(maxH, cnt);
        }
    }

    // 3. 计算纵向最长连续消除长度
    int maxV = 0;
    for (int j = 0; j < cols; ++j) {
        int cnt = 0;
        for (int i = 0; i < rows; ++i) {
            cnt = mark[i][j] ? cnt + 1 : 0;
            maxV = max(maxV, cnt);
        }
    }
    int maxLine = max(maxH, maxV);

    // 4. 检测是否存在交叉点（L/T型的核心特征：同一点同时属于横、竖两段消除）
    bool hasCross = false;
    for (const auto& e : eliminates) {
        int r = e.r, c = e.c;
        // 判断该点是否在横向连续段中（左右至少各有延伸）
        bool inHLine = (c >= 1 && c + 1 < cols && mark[r][c - 1] && mark[r][c + 1])
            || (c >= 2 && mark[r][c - 1] && mark[r][c - 2])
            || (c + 2 < cols && mark[r][c + 1] && mark[r][c + 2]);
        // 判断该点是否在纵向连续段中
        bool inVLine = (r >= 1 && r + 1 < rows && mark[r - 1][c] && mark[r + 1][c])
            || (r >= 2 && mark[r - 1][c] && mark[r - 2][c])
            || (r + 2 < rows && mark[r + 1][c] && mark[r + 2][c]);

        if (inHLine && inVLine) {
            hasCross = true;
            break;
        }
    }

    // 5. 按优先级判定炸弹类型
    int bombType = 0;
    if (maxLine >= 5) {
        bombType = 3;    // 优先级1：5连及以上直线 → 颜色炸弹（全屏同色清除）
    }
    else if (hasCross && total >= 5) {
        bombType = 4;    // 优先级2：L/T型交叉 → 十字炸弹（行+列爆炸）
    }
    else if (maxLine >= 4) {
        // 优先级3：4连直线 → 横4给行炸弹，竖4给列炸弹
        bombType = (maxH >= maxV) ? 1 : 2;
    }
    else {
        return; // 不满足生成条件
    }

    // 6. 选择炸弹落点：优先玩家交换的两个位置，都不在则用第一个消除点兜底
    int bombR = eliminates[0].r;
    int bombC = eliminates[0].c;

    bool found = false;
    // 先匹配第一个交换位置
    for (const auto& e : eliminates) {
        if (e.r == hintR1_ && e.c == hintC1_) {
            bombR = hintR1_;
            bombC = hintC1_;
            found = true;
            break;
        }
    }
    // 第一个没命中，匹配第二个
    if (!found) {
        for (const auto& e : eliminates) {
            if (e.r == hintR2_ && e.c == hintC2_) {
                bombR = hintR2_;
                bombC = hintC2_;
                break;
            }
        }
    }

    if (!InRange(bombR, bombC)) return;

    // 7. 放置炸弹：先补合法颜色，再设置特殊类型，防止被下落冲掉
    int color = PickColorAvoidingMatch(bombR, bombC);
    board[bombR][bombC] = Tile{ color, bombType };
    

  


    //assert(eliminates.size() <= INT_MAX);//  我保证这个容器的元素数量不会超出 int 能存下的范围，如果哪天超出了，调试时立刻抓包。   感觉用不上 
    //int cnt = static_cast<int>(eliminates.size());  //在 64 位平台：size_t 是 64 位无符号；int 大多是 32 位，上限约 21 亿 ◦ 如果 eliminates.size() > INT_MAX，转换是未定义行为
  
   
   
}

bool Board::IsSwapWithSpecial(int r1, int c1, int r2, int c2) const {
    return board[r1][c1].special != 0 || board[r2][c2].special != 0;
}

vector<Eliminate> Board::DetonateSwappedSpecials(int r1, int c1, int r2, int c2) {//双炸弹的情况，颜色炸弹和颜色炸弹交换，清空全场。。。。。。。
    vector<vector<bool>> mark(rows, vector<bool>(cols, false));
    vector<Eliminate> result;

    // 辅助 lambda：标记未标记的格子并加入结果
    auto addIfNotMarked = [&](int r, int c) {
        if (InRange(r, c) && !mark[r][c]) {
            mark[r][c] = true;
            result.push_back({ r, c });
        }
        };

    // 处理位置1的炸弹
    Tile& t1 = board[r1][c1];
    if (t1.special != 0)
    {
        if (t1.special == 1) { // 行炸弹
            for (int cc = 0; cc < cols; ++cc) addIfNotMarked(r1, cc);
        }
        else if (t1.special == 2) { // 列炸弹
            for (int rr = 0; rr < rows; ++rr) addIfNotMarked(rr, c1);
        }
        else if (t1.special == 3) { // 颜色炸弹：取对方颜色
            int targetColor = board[r2][c2].color;
            // 如果对方也是颜色炸弹，清空全场
            if (board[r2][c2].special == 3) {
                for (int i = 0; i < rows; ++i)
                    for (int j = 0; j < cols; ++j)
                        addIfNotMarked(i, j);
            }
            else {
                for (int i = 0; i < rows; ++i)
                    for (int j = 0; j < cols; ++j)
                        if (board[i][j].color == targetColor)
                            addIfNotMarked(i, j);
            }
        }
        else if (t1.special == 4) { // 十字炸弹
            for (int cc = 0; cc < cols; ++cc) addIfNotMarked(r1, cc);
            for (int rr = 0; rr < rows; ++rr) addIfNotMarked(rr, c1);
        }
        
        t1.special = 0; // 关键：标记为已引爆，防止ExpandSpecial重复处理
    }

    // 处理位置2的炸弹（逻辑同上）
    Tile& t2 = board[r2][c2];
    if (t2.special != 0) 
    {
        if (t2.special == 1) {
            for (int cc = 0; cc < cols; ++cc) addIfNotMarked(r2, cc);
        }
        else if (t2.special == 2) {
            for (int rr = 0; rr < rows; ++rr) addIfNotMarked(rr, c2);
        }
        else if (t2.special == 3) {
            int targetColor = board[r1][c1].color;
            if (board[r1][c1].special != 3) { // 避免双颜色炸弹重复处理
                for (int i = 0; i < rows; ++i)
                    for (int j = 0; j < cols; ++j)
                        if (board[i][j].color == targetColor)
                            addIfNotMarked(i, j);
            }
        }
        else if (t2.special == 4) {
            for (int cc = 0; cc < cols; ++cc) addIfNotMarked(r2, cc);
            for (int rr = 0; rr < rows; ++rr) addIfNotMarked(rr, c2);
        }
        
        t2.special = 0; // 关键：标记为已引爆
    }

    return result;
}

int Board::ProcessEliminates(vector<Eliminate> initialElim) {//有炸弹的情况，传入初始消除点集合，处理连锁消除
    int totalEliminated = 0;
    int chain = 1;
    auto eliminates = std::move(initialElim);//怎么又是右值引用

    bool isBombRound = true; // 第一轮是炸弹引爆，不生成新炸弹


    while (true) {
        if (eliminates.empty()) break;

        totalEliminated += static_cast<int>(eliminates.size()) * chain;
        if (isBombRound) {
            auto addList = ExpandSpecial(eliminates);//炸弹已经不会包含在三消了，但是主动交换炸弹引发的爆炸，可能会波及棋盘上其他的炸弹
            totalEliminated += static_cast<int>(addList.size());
        }

        RemoveEliminate(eliminates);
        

        // 只有普通三消轮次才生成炸弹
        if (!isBombRound) {
            PlanSpecials(eliminates);
        }
        Drop();
        FillEmpty();

        cout << "消除 " << eliminates.size() << " 个棋子，连锁 x" << chain << endl;
        chain++;
        isBombRound = false;
        // 下一轮用普通三消检测
        eliminates = FindEliminates();
    }
    return totalEliminated;
}
