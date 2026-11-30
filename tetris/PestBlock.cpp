#include "PestBlock.h"

Block::Rotations PestBlock::singleCell() {
	Grid g{};
	g[0][0] = true;
	return sameForAllAngles(g);
}

PestBlock::PestBlock(int x, int y)
	:Block(singleCell(),2)
{
	setPosition(x, y);
}
std::string PestBlock::name()const {
	return "«ÿ√Ê";
}

int PestBlock::color() const {
	return ConsoleColor::RED;
}

const char* PestBlock::symbol() const {
	return "°ÿ";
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
