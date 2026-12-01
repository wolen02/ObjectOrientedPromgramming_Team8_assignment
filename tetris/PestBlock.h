#pragma once
#include "Block.h"
class PestBlock :
    public Block
{
public:
    PestBlock(int x, int y);

    std::string name() const override;
    int color() const override;
    const char* symbol() const override;
    static constexpr int SPREAD_TURN = 4;

    bool LineCompleted() override;
    bool TurnPassed() override;

private:
    int turns = 0;
    static Rotations singleCell();

};

