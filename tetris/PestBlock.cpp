#include "PestBlock.h"

// [추가] 해충 블록 생성
PestBlock::PestBlock(int x, int y)
    : Block(singleCell(), 2)
{
    setPosition(x, y);
}

// [추가] 한 칸짜리 블록
Block::Rotations PestBlock::singleCell()
{
    Grid g{};
    g[0][0] = true;

    return sameForAllAngles(g);
}

std::string PestBlock::name() const
{
    return "해충";
}

int PestBlock::color() const
{
    return ConsoleColor::RED;
}

const char* PestBlock::symbol() const
{
    return "※";
}

// [추가] 한 번 수확하면 제거
bool PestBlock::LineCompleted()
{
    return true;
}