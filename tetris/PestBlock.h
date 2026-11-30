#pragma once
#include "Block.h"

// [추가] 해충 블록 클래스
class PestBlock : public Block
{
public:
    PestBlock(int x, int y);

    std::string name() const override;
    int color() const override;
    const char* symbol() const override;
    bool LineCompleted() override;

private:
    static Rotations singleCell();
};