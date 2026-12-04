#include "PestBlock.h"

Block::Rotations PestBlock::singleCell() {
	Grid g{};
	g[0][0] = true;
	return sameForAllAngles(g);
}

PestBlock::PestBlock(int x, int y)
	:Block(singleCell(), 2)
{
	setPosition(x, y);
}
std::string PestBlock::name()const {
	return "해충";
}

int PestBlock::color() const {
	return ConsoleColor::SKY_BLUE /* [작물 색] 빨강은 토마토/고추와 겹쳐서 하늘색으로 */;
}

const char* PestBlock::symbol() const {
	return "※ ";
}

bool PestBlock::LineCompleted()
{
	return true;
}

bool PestBlock::TurnPassed() {
	if (++turns < SPREAD_TURN)return false;
	turns = 0;
	return true;
}
