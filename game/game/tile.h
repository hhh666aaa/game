#pragma once
#include <random>
#include<iostream>


struct Tile {
    int color = 0;       // 0 表示空格
    int special = 0;     // 0 普通 1 行炸弹 2 列炸弹 3 色炸弹 4 十字炸弹

    bool IsEmpty() const;

    // 只比颜色，不比 special —— 否则带炸弹的棋子永远凑不成三连
    bool operator==(const Tile& o) const;
    bool operator!=(const Tile& o) const;

 

   
};

inline std::ostream& operator<<(std::ostream& os, const Tile& t) {
    if (t.IsEmpty()) return os << '.';
    os << t.color;
    switch (t.special) {
    case 1: os << '-'; break;   // 行炸弹
    case 2: os << '|'; break;   // 列炸弹
    case 3: os << '*'; break;
    case 4: os << '+'; break;
    }
    return os;
}






