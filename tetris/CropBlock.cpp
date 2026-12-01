#include "CropBlock.h"

CropBlock::CropBlock(int shapeIndex)
    : Block(tetromino(shapeIndex), 'c'), shapeIndex_(shapeIndex) {
}

std::string CropBlock::name() const
{
    static const char* names[7] = { "대파", "감자", "고추", "옥수수", "당근", "배추", "토마토" };
    return names[shapeIndex_ % 7];
}

int CropBlock::color() const
{
    static const int colors[7] = { ConsoleColor::DARK_GREEN, ConsoleColor::DARK_YELLOW, 4,
                                   ConsoleColor::YELLOW, 5, ConsoleColor::GREEN,
                                   ConsoleColor::RED };
    return colors[shapeIndex_ % 7];
}