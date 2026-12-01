#pragma once
#include "Block.h"   // [추가] Block 을 직접 받기 위해
#include <memory>

class Board {
private:
    static const int height = 21;
    static const int width = 14;
    char total_block[height][width];   // 0 빈칸, 1 벽, 2 해충(P), 3 돌(R), 'c' 작물

    // [추가] 특수 블록만 소유 (일반 작물은 total_block에 저장)
    std::unique_ptr<Block> stuck[height][width];
    // [작물 색] 칸마다 놓인 작물의 색 (place 할 때 b.color() 저장, 0 이면 계절 기본 작물 색)
    int colors[height][width];
    int pestLines = 0;

    // [추가] 줄 삭제 시 돌은 고정, 작물/해충만 아래로 이동
    void shiftColumnDown(int row, int x);
    void shiftDownFrom(int row);
public:
    Board();
    void initBoard();  // 보드를 처음 상태로 만들어
    // [계절 테마] season: 0 겨울, 1 봄, 2 여름, 3 가을 (= 스테이지 1~4). 계절마다 밭 색이 바뀐다
    void showBoard(int season = 0) const;  // 현재 보드를 화면에 보여준다.


    int checkFullLine();  // 가득 찬 줄을 지우고, 지운 줄의 수를 돌려준다
    int getCell(int x, int y) const;  // 해당 위치의 값을 가져온다.
    void setCell(int x, int y, int value);  // 해당 위치의 값을 바꿔요

    // 블록 객체를 직접 사용.
    bool canPlace(const Block& b) const; // 현재 위치에 블록을 놓을 수 있으면 true, 충돌하면 false를 반환한다.
    // [변경] - int-로
    int place(const Block& b); // 바닥에 도착한 블록을 보드에 저장한다.
    //[추가] 기존 블록을 보드에서 삭제한다.
    int removeBlock(const Block& b);

    // [추가] 돌/해충 기능
    int spawnStones(int count);
    bool spawnPest();
    int spreadPsets(); // 기존 팀원 메서드명과 동일
    int pestLineCleared() const { return pestLines; }
    const Block* stuckBlock(int x, int y) const;
};
















//bool canPlaceBlock(const char shape[4][4], int x, int y) const;  // 블록을 이 위치에 놓을 수 있는지 확인한다
  //void setBlock(const char shape[4][4], int x, int y, char value = 'c');  // 블록을 보드에 저장해요