// [밭 테마] 색을 바꾸려면 windows.h 가 필요. 'byte' 충돌(C2872) 막으려고 맨 위에 둔다
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "Board.h"
#include "StoneBlock.h"
#include "PestBlock.h"
#include <iostream>
#include <string>         // [계절 그림]
#include <vector>
#include <cstdlib>
#include <utility>
using namespace std;

Board::Board() { initBoard(); }

// [밭 테마] 콘솔 글자색 바꾸기
static void setConsoleColor(int color) {
    cout.flush();   // 앞에 찍은 글자가 이전 색으로 먼저 나가게
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), (WORD)color);
}

void Board::initBoard() {
    pestLines = 0;
    for (int y = 0; y < height; y++)
        for (int x = 0; x < width; x++) {
            total_block[y][x] = (x == 0 || x == width - 1 || y == height - 1) ? 1 : 0;
            stuck[y][x].reset(); // [추가] 재시작 시 돌/해충 함께 제거
            colors[y][x] = 0;    // [작물 색]
        }
}

// [계절 테마] 계절별 밭 모습 (스테이지 1~4 = 겨울, 봄, 여름, 가을)
//  빈칸 안에 장식(눈/풀)을 넣으면 블록처럼 보여서 헷갈림 -> 색으로만 계절을 구분
namespace {
    struct SeasonTheme {
        const char* title;   // 보드 위 제목
        int titleColor;      // 제목 색
        int fenceColor;      // 벽(울타리) 색
        int soilColor;       // 빈칸(흙 '.') 색
        int cropColor;       // 쌓인 작물 기본 색 (작물 색 정보가 없을 때만 사용)
        int artColor;        // [계절 그림] 보드 왼쪽 그림 색
        int artTopRows;      // [계절 그림] 그림 위쪽 몇 줄은 제목 색으로 (여름의 해)
    };
    // 색 번호: 2 어두운 초록, 6 어두운 노랑(갈색), 8 어두운 회색, 10 초록,
    //          11 하늘, 13 보라(분홍빛), 14 노랑, 15 하양
    const SeasonTheme SEASONS[4] = {
     { "TETRIS FARM  - 겨울 -", 11, 15,  8,  2, 15, 0 },   // 겨울: 눈 덮인 하얀 울타리, 얼어붙은 회색 흙, 눈사람
     { "TETRIS FARM  - 봄 -  ", 13, 13,  6, 10, 15, 0 },   // 봄  : 벚꽃색(연분홍) 울타리와 제목, 갈색 흙, 하얀 허수아비
     { "TETRIS FARM  - 여름 -", 14,  3,  6, 10, 10, 3 },   // 여름: 시원한 물빛 울타리, 갈색 흙, 해와 수박
     { "TETRIS FARM  - 가을 -", 14,  1,  6, 14,  1, 0 },   // 가을: 낙엽 갈색 울타리, 황금빛 제목, 낙엽색 허수아비
    };

    // [계절 그림] 보드 왼쪽 빈 공간(18칸)에 그리는 그림. 아래 줄이 바닥(보드 맨 아래 줄)에 맞춰진다
    //  보드 줄을 찍을 때 앞의 공백 대신 이 그림 줄을 찍으므로 화면이 깜빡이지 않는다
    //  (영어/기호만 사용: 한글이나 특수문자는 콘솔마다 폭이 달라 보드가 밀릴 수 있음)
    const int ART_H = 9;
    const char* const ART[4][ART_H] = {
        // [계절 그림] 한글 콘솔에서는 역슬래시가 원화 기호로 보여서 역슬래시는 쓰지 않음
        {   // 겨울: 눈사람
            "      _____",
            "     |_____|",
            "    ===========",
            "      (o o)",
            "   --( > )--",
            "     (  *  )",
            "     (   *   )",
            "    (    *    )",
            "  ~~~~~~~~~~~~~~~",
        },
        {   // 봄: 허수아비
            "       ___",
            "     _[___]_",
            "      (o o)",
            "  o---+-|-+---o",
            "      |*|*|",
            "      |___|",
            "        |",
            "        |",
            "  ,,,,,,|,,,,,,",
        },
        {   // 여름: 해(위 3줄, 노랑) + 수박(초록)
            "    .  |  .",
            "   --  (O)  --",
            "    '  |  '",
            "",
            "  ____________",
            "  ( .  .  .  )",
            "   ( . .  . )",
            "    `------'",
            "  vvvvvvvvvvvv",
        },
        {   // 가을: 허수아비 + 낙엽
            "       ___",
            "     _[___]_",
            "      (- -)    ~",
            "  o---+-|-+---o",
            "   ~  |*|*|",
            "      |___|  ~",
            "        |",
            "    ~   |",
            "  ~~,~~,|,~~,~~",
        },
    };
}

void Board::showBoard(int season) const {
    if (season < 0 || season > 3) season = 0;
    const SeasonTheme& t = SEASONS[season];

    // 기존 보드 출력 위치를 그대로 사용
    // [계절 테마] 제목에 계절 표시
    setConsoleColor(t.titleColor);
    cout << "\n                  " << t.title << "\n";
    for (int y = 0; y < height; y++) {
        // [계절 그림] 앞의 공백 18칸 자리에 그림 한 줄 (그림이 없는 줄은 공백)
        int artRow = y - (height - ART_H);
        string left = (artRow >= 0) ? ART[season][artRow] : "";
        left.resize(18, ' ');
        setConsoleColor(artRow >= 0 && artRow < t.artTopRows ? t.titleColor : t.artColor);
        cout << left;
        for (int x = 0; x < width; x++) {
            int cell = total_block[y][x];
            if (cell == 0) {
                // [계절 테마] 빈칸 = 계절 색 흙
                setConsoleColor(t.soilColor);
                cout << ". ";
                continue;
            }
            // [계절 테마] 벽=계절 울타리 색, 돌/해충=자기 색(다형성), 작물=계절 작물 색
            if (cell == 1) setConsoleColor(t.fenceColor);
            else if (stuck[y][x]) setConsoleColor(stuck[y][x]->color());
            else setConsoleColor(colors[y][x] != 0 ? colors[y][x] : t.cropColor);   // [작물 색] 작물마다 자기 색

            if (stuck[y][x]) cout << stuck[y][x]->symbol(); // [추가] 돌/해충 문자
            else if (cell == 2) cout << "P ";
            else if (cell == 3) cout << "R ";
            else cout << "■ ";
        }
        cout << '\n';
    }
    setConsoleColor(ConsoleColor::GRAY);   // 다음 출력은 기본색으로
    cout.flush(); // [수정] 마지막 빈 줄바꿈으로 화면이 스크롤되지 않도록 함
}

int Board::checkFullLine() {
    int lines = 0;
    pestLines = 0;

    for (int y = height - 2; y >= 0; --y) {
        bool full = true;
        for (int x = 1; x < width - 1; ++x) {
            if (total_block[y][x] == 0) { full = false; break; }
        }
        if (!full) continue;

        ++lines;
        bool stoneSurvived = false;
        bool hasPest = false;

        for (int x = 1; x < width - 1; ++x) {
            if (!stuck[y][x]) continue;
            if (stuck[y][x]->cellValue() == 2) hasPest = true;

            // [추가] 돌은 내구도 2 → 1 → 0, 해충은 바로 사라짐
            if (stuck[y][x]->LineCompleted()) {
                stuck[y][x].reset();
                total_block[y][x] = 0;
                colors[y][x] = 0;   // [작물 색]
            }
            else {
                stoneSurvived = true;
            }
        }
        if (hasPest) ++pestLines;

        if (stoneSurvived) {
            // 돌이 버티는 열은 그대로, 나머지 열의 작물/해충만 내려옴
            for (int x = 1; x < width - 1; ++x)
                if (!stuck[y][x]) shiftColumnDown(y, x);
            // 같은 착지에서 살아남은 돌의 내구도를 중복 차감하지 않음
        }
        else {
            shiftDownFrom(y);
            ++y; // 내려온 행을 다시 확인하여 연속된 완성 줄 처리
        }
    }
    return lines;
}

int Board::getCell(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) return 1;
    return total_block[y][x];
}
void Board::setCell(int x, int y, int value) {
    if (x > 0 && x < width - 1 && y >= 0 && y < height - 1 &&
        ((value >= 0 && value <= 3) || value == 'c')) {
        // [추가] 기존 setCell 인터페이스 그대로, 특수 블록 생명주기만 보완
        if (value == 3) stuck[y][x] = std::make_unique<StoneBlock>(x, y);
        else if (value == 2) stuck[y][x] = std::make_unique<PestBlock>(x, y);
        else stuck[y][x].reset();
        total_block[y][x] = static_cast<char>(value);
        colors[y][x] = 0;   // [작물 색] 직접 값을 넣은 칸은 기본색
    }
}

//변경 - 블록을 놓을 수 있는지 확인
bool Board::canPlace(const Block& b) const {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            if (!b.isFilled(i, j))
                continue;

            int x = b.x() + j;
            int y = b.y() + i;

            if (x < 1 || x >= width - 1 || y >= height - 1)
                return false;

            if (y >= 0 && total_block[y][x] != 0)
                return false;
        }
    }
    return true;
}

// [변경] 블록을 보드에 저장
int Board::place(const Block& b) { // 변경

    if (!canPlace(b)) return -1; // 변경

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            int x = b.x() + j;
            int y = b.y() + i;

            if (b.isFilled(i, j) && y >= 0) {
                total_block[y][x] = b.cellValue();
                colors[y][x] = b.color();   // [작물 색] 이 칸에 놓인 작물 색 기억 (다형성)
            }
        }
    }

    return 0; // 추가
}
// [추가] 기존 블록을 보드에서 삭제
int Board::removeBlock(const Block& b) {

    // 블록을 삭제할 수 있는지 확인
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            if (!b.isFilled(i, j))
                continue;

            int x = b.x() + j;
            int y = b.y() + i;

            if (x < 1 || x >= width - 1 || y >= height - 1)
                return -1;

            if (y >= 0 && total_block[y][x] != b.cellValue())
                return -1;
        }
    }

    // 기존 블록 삭제
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {

            int x = b.x() + j;
            int y = b.y() + i;

            if (b.isFilled(i, j) && y >= 0) {
                total_block[y][x] = 0;
                colors[y][x] = 0;   // [작물 색]
            }
        }
    }

    return 0;
}


// [추가] 줄이 지워져도 돌은 움직이지 않음. 해충의 객체 좌표도 갱신
void Board::shiftColumnDown(int row, int x) {
    int nearestStone = -1;
    for (int y = row - 1; y >= 0; --y) {
        if (stuck[y][x] && stuck[y][x]->cellValue() == 3) {
            nearestStone = y;
            break;
        }
    }

    for (int y = row; y > nearestStone + 1; --y) {
        total_block[y][x] = total_block[y - 1][x];
        colors[y][x] = colors[y - 1][x];   // [작물 색] 색도 같이 내려온다
        stuck[y][x] = std::move(stuck[y - 1][x]);
        if (stuck[y][x]) stuck[y][x]->moveDown(); // 이동된 해충의 내부 좌표 동기화
    }
    total_block[nearestStone + 1][x] = 0;
    colors[nearestStone + 1][x] = 0;   // [작물 색]
    stuck[nearestStone + 1][x].reset();
}

void Board::shiftDownFrom(int row) {
    for (int x = 1; x < width - 1; ++x)
        shiftColumnDown(row, x);
}

// [추가] 아래쪽의 비어 있는 위치에 무작위로 돌 생성
int Board::spawnStones(int count) {
    std::vector<std::pair<int, int>> empty;
    for (int y = height / 2; y < height - 1; ++y)
        for (int x = 1; x < width - 1; ++x)
            if (total_block[y][x] == 0)
                empty.emplace_back(x, y);

    int placed = 0;
    while (placed < count && !empty.empty()) {
        int k = std::rand() % static_cast<int>(empty.size());
        int x = empty[k].first, y = empty[k].second;
        empty[k] = empty.back();
        empty.pop_back();

        stuck[y][x] = std::make_unique<StoneBlock>(x, y);
        total_block[y][x] = stuck[y][x]->cellValue();
        ++placed;
    }
    return placed;
}

// [추가] 고정된 작물 한 칸을 랜덤으로 해충으로 변경
bool Board::spawnPest() {
    std::vector<std::pair<int, int>> crops;
    for (int y = 0; y < height - 1; ++y)
        for (int x = 1; x < width - 1; ++x)
            if (total_block[y][x] == 'c' && !stuck[y][x])
                crops.emplace_back(x, y);

    if (crops.empty()) return false;
    auto picked = crops[std::rand() % static_cast<int>(crops.size())];
    int x = picked.first, y = picked.second;
    stuck[y][x] = std::make_unique<PestBlock>(x, y);
    total_block[y][x] = stuck[y][x]->cellValue();
    return true;
}

// [추가] 4번 착지할 때마다 해충이 인접 작물 하나로 번짐
int Board::spreadPsets() {
    std::vector<std::pair<int, int>> spreaders;
    for (int y = 0; y < height - 1; ++y)
        for (int x = 1; x < width - 1; ++x)
            if (stuck[y][x] && stuck[y][x]->cellValue() == 2 &&
                stuck[y][x]->TurnPassed())
                spreaders.emplace_back(x, y);

    constexpr int dx[4] = { 1, -1, 0, 0 };
    constexpr int dy[4] = { 0, 0, 1, -1 };
    int spread = 0;

    for (const auto& p : spreaders) {
        std::vector<std::pair<int, int>> targets;
        for (int d = 0; d < 4; ++d) {
            int nx = p.first + dx[d], ny = p.second + dy[d];
            if (nx < 1 || nx >= width - 1 || ny < 0 || ny >= height - 1)
                continue;
            if (total_block[ny][nx] == 'c' && !stuck[ny][nx])
                targets.emplace_back(nx, ny);
        }
        if (targets.empty()) continue;

        auto target = targets[std::rand() % static_cast<int>(targets.size())];
        int x = target.first, y = target.second;
        stuck[y][x] = std::make_unique<PestBlock>(x, y);
        total_block[y][x] = stuck[y][x]->cellValue();
        ++spread;
    }
    return spread;
}

const Block* Board::stuckBlock(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height)
        return nullptr;
    return stuck[y][x].get();
}

//bool Board::canPlaceBlock(const char shape[4][4], int x, int y) const {
//    for (int i = 0; i < 4; i++)
//        for (int j = 0; j < 4; j++) {
//            if (shape[i][j] == 0) continue;
//            int xx = x + j, yy = y + i;
//            if (xx < 1 || xx >= width - 1 || yy >= height - 1) return false;
//            if (yy >= 0 && total_block[yy][xx] != 0) return false;
//        }
//    return true;
//}

//void Board::setBlock(const char shape[4][4], int x, int y, char value) {
//    if (!canPlaceBlock(shape, x, y)) return;
//    for (int i = 0; i < 4; i++)
//        for (int j = 0; j < 4; j++)
//            if (shape[i][j] != 0 && y + i >= 0)
//                total_block[y + i][x + j] = value;   // 블록 종류 번호를 저장 (작물 'c', 돌 3 등)
//}
//// [추가] Block 과 연결하는 부분
//static void blockToShape(const Block& b, char shape[4][4]) {
//    for (int r = 0; r < 4; r++)
//        for (int c = 0; c < 4; c++)
//            shape[r][c] = b.isFilled(r, c) ? 1 : 0;
//}

//bool Board::canPlace(const Block& b) const {
//    char shape[4][4];
//    blockToShape(b, shape);
//    return canPlaceBlock(shape, b.x(), b.y());
//}

//void Board::place(const Block& b) {
//    char shape[4][4];
//    blockToShape(b, shape);
//    setBlock(shape, b.x(), b.y(), b.cellValue());
//}