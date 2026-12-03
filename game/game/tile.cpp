#include"tile.h"


bool Tile::IsEmpty() const
{
	return color == 0;
}

// 只比颜色，不比 special —— 否则带炸弹的棋子永远凑不成三连
bool Tile::operator==(const Tile& o) const//==来判断普通三连
{

	// 只要任意一方是特殊炸弹，普通三消匹配视为不相等！炸弹不参与普通三连
	if (this->special != 0 || o.special != 0)
		return false;
	return color == o.color;
}
bool Tile::operator!=(const Tile& o) const
{
	return !(*this == o);
}

