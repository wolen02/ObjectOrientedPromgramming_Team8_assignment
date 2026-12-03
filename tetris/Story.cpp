// UTF-8 BOM 저장 권장. 컷신 한글/그림은 WriteConsoleW로 출력하므로
// 게임의 cout/printf 인코딩 설정을 변경할 필요가 없다.
#include "Story.h"
#include <windows.h>
#include <conio.h>
#include <iostream>
#include <string>
#include <cstdlib>
#include <algorithm>
using namespace std;

void Story::gotoxy(int x, int y) {
    COORD p{ static_cast<SHORT>(x), static_cast<SHORT>(y) };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), p);
}

void Story::SetColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), static_cast<WORD>(color));
}

void Story::writeAt(int x, int y, const std::wstring& text, int color) {
    gotoxy(x, y);
    SetColor(color);
    DWORD written = 0;
    WriteConsoleW(GetStdHandle(STD_OUTPUT_HANDLE), text.c_str(),
        static_cast<DWORD>(text.size()), &written, nullptr);
}

void Story::typeAt(int x, int y, const std::wstring& text, int color, int speed) {
    gotoxy(x, y);
    SetColor(color);
    for (wchar_t ch : text) {
        DWORD written = 0;
        WriteConsoleW(GetStdHandle(STD_OUTPUT_HANDLE), &ch, 1, &written, nullptr);
        if (speed > 0) Sleep(static_cast<DWORD>(speed));
    }
}

void Story::prepareScreen() {
    // 전체 화면 스토리는 최소 116x36이 필요하다.
    // 크기 변경을 지원하지 않는 터미널에서는 사용자가 창 크기를 설정해야 한다.
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info{};
    if (!GetConsoleScreenBufferInfo(h, &info)) return;

    COORD size = info.dwSize;
    size.X = std::max<SHORT>(size.X, 116);
    size.Y = std::max<SHORT>(size.Y, 36);
    if (size.X != info.dwSize.X || size.Y != info.dwSize.Y)
        SetConsoleScreenBufferSize(h, size);

    SMALL_RECT rect{ 0, 0, 115, 35 };
    SetConsoleWindowInfo(h, TRUE, &rect); // 실패해도 게임 데이터에는 영향 없음
}

void Story::clearScene() {
    // 한 페이지를 시작할 때만 지운다. 이동 애니메이션에서는 화면 전체를 지우지 않는다.
    system("cls");
    SetColor(GRAY);
}

void Story::header(const std::wstring& chapter, const std::wstring& scene) {
    prepareScreen();
    clearScene();
    writeAt(4, 1, L"+" + wstring(105, L'=') + L"+", DARK_YELLOW);
    writeAt(7, 2, L"TETRIS FARM   /   " + chapter, YELLOW);
    writeAt(7, 4, scene, WHITE);
    writeAt(4, 6, L"-" + wstring(105, L'-') + L"-", DARK_YELLOW);
}

void Story::dialogue(const std::wstring& speaker,
    const std::wstring& line1,
    const std::wstring& line2,
    int speakerColor) {
    // 그림 뒤가 아니라 그림 아래의 전용 대사창: 배경은 검은색, 선은 흰색
    const int x = 5, top = 24, width = 106;
    writeAt(x, top, L"+" + wstring(width - 2, L'=') + L"+", WHITE);
    for (int y = top + 1; y < 34; ++y) {
        writeAt(x, y, L"|" + wstring(width - 2, L' ') + L"|", GRAY);
    }
    writeAt(x, 34, L"+" + wstring(width - 2, L'=') + L"+", WHITE);
    writeAt(9, 25, L"[ " + speaker + L" ]", speakerColor);
    typeAt(9, 27, line1, WHITE, 12);
    if (!line2.empty()) typeAt(9, 29, line2, WHITE, 12);
    writeAt(9, 32, L"아무 키나 누르면 다음 페이지로", GREEN);
    writeAt(93, 32, L">> NEXT", YELLOW);
}

void Story::waitNext() {
    // 하드 드롭이나 방향키 입력이 버퍼에 남아 있어 컷신이 넘어가지 않도록 비움
    while (_kbhit()) {
        int key = _getch();
        if (key == 0 || key == 224) _getch();
    }
    // 작은 점멸 애니메이션. 아무 키가 들어오면 즉시 다음 페이지로 이동
    bool on = true;
    while (!_kbhit()) {
        writeAt(103, 32, on ? L"  *" : L"   ", YELLOW);
        on = !on;
        Sleep(220);
    }
    int key = _getch();
    if (key == 0 || key == 224) _getch();
}

void Story::farmer(int x, int y, int mood) {
    // 캐릭터의 너비(21칸)를 통일하고, 모자-얼굴-몸통-발을 같은 중심축에 맞춘다.
    if (mood == 3) {
        // 쓰러진 모습도 밭 바로 위에 배치한다.
        writeAt(x, y + 4, L"       _____         ", RED);
        writeAt(x, y + 5, L"  ___/(x_x)╲__       ", RED);
        writeAt(x, y + 6, L" /___╲__|_|___╲      ", RED);
        writeAt(x, y + 7, L"       /_╲           ", RED);
        return;
    }

    const wchar_t* face = (mood == 1) ? L"(^  ^)" :
        (mood == 2) ? L"(O  O)" : L"(o  o)";
    const wchar_t* arms = (mood == 1) ? L"    ╲o/  |  ╲o/      " :
        (mood == 2) ? L"    /!!  |  !!╲      " :
        L"       /|╲           ";
    const int color = (mood == 2) ? YELLOW : GREEN;

    writeAt(x, y, L"       _______       ", color);
    writeAt(x, y + 1, L"      /_______╲      ", color);
    writeAt(x, y + 2, L"       " + wstring(face) + L"       ", color);
    writeAt(x, y + 3, arms, color);
    writeAt(x, y + 4, L"        |#|          ", color);
    writeAt(x, y + 5, L"       /___╲         ", color);
    writeAt(x, y + 6, L"       /   ╲         ", color);
    writeAt(x, y + 7, L"      _|   |_        ", color);
}

void Story::father(int x, int y, bool pointing) {
    // 농부와 동일한 지면·신체 중심선 사용. 손짓은 오른쪽 방향으로만 확장.
    writeAt(x, y, L"       _______       ", YELLOW);
    writeAt(x, y + 1, L"      /_______╲      ", YELLOW);
    writeAt(x, y + 2, L"       (-_-)         ", YELLOW);
    writeAt(x, y + 3, pointing ?
        L"      /|  |------>   " : L"      /|  |╲        ", YELLOW);
    writeAt(x, y + 4, L"       |##|          ", YELLOW);
    writeAt(x, y + 5, L"       |__|          ", YELLOW);
    writeAt(x, y + 6, L"       /  ╲          ", YELLOW);
    writeAt(x, y + 7, L"      _|  |_         ", YELLOW);
}

void Story::farmland(int season) {
    // 기존 계절별 배경은 유지한다.
    if (season == 0) {
        writeAt(5, 8, L"  *           *          *          *             *         *", SKY_BLUE);
        writeAt(9, 12, L"     *         *        *          *           *", SKY_BLUE);
    }
    if (season == 3) {   // [계절 수정] 4단계 = 가을: 눈 대신 떨어지는 낙엽
        writeAt(5, 8, L"  ~           ,          ~          ,             ~         ,", DARK_YELLOW);
        writeAt(9, 12, L"     ,         ~        ,          ~           ,", DARK_YELLOW);
    }
    if (season == 1) {
        writeAt(5, 9, L"      .--.        .--.         .--.         .--.", GREEN);
        writeAt(5, 11, L"       ╲|/        ╲|/         ╲|/         ╲|/", GREEN);
    }
    if (season == 2) {
        writeAt(6, 8, L"   ╲  |  /     ╲  |  /       ╲  |  /", YELLOW);
        writeAt(6, 9, L"    -- O --      -- O --        -- O --", YELLOW);
        writeAt(6, 10, L"   /  |  ╲     /  |  ╲       /  |  ╲", YELLOW);
    }

    // 밭이 화면 왼쪽에서 끊기지 않고, 양쪽 캐릭터의 발밑까지 이어지도록
    // 대사창 너비와 동일한 106칸의 가로 폭을 사용한다.
    constexpr int fieldWidth = 106;
    wstring ridge(fieldWidth, L'_');
    wstring grass(fieldWidth, L' ');
    for (int col = 5; col + 3 < fieldWidth; col += 12) {
        grass[col] = L'/';
        grass[col + 2] = L'╲';
        ridge[col] = L'/';
        ridge[col + 2] = L'╲';
    }
    writeAt(5, 20, grass, GREEN);
    writeAt(5, 21, ridge, DARK_YELLOW);
    writeAt(5, 22, wstring(fieldWidth, L'#'), DARK_YELLOW);
}

void Story::laptop(int x, int y) {
    writeAt(x, y, L"   +----------------------+", SKY_BLUE);
    writeAt(x, y + 1, L"   |  AI RECRUITING ...   |", SKY_BLUE);
    writeAt(x, y + 2, L"   |                      |", SKY_BLUE);
    writeAt(x, y + 3, L"   |  ENTRY JOBS :  0    |", RED);
    writeAt(x, y + 4, L"   +----------------------+", SKY_BLUE);
    writeAt(x, y + 5, L"  /________________________╲", GRAY);
}

void Story::loanPaper() {
<<<<<<< HEAD
    // 한글은 콘솔에서 두 칸을 차지하므로, 문장 뒤에 공백을 붙여
    // 테두리를 정렬하면 오른쪽 변이 어긋난다. 테두리를 고정 좌표에 그린다.
    constexpr int left = 21;
    constexpr int right = 88;
    const wstring border = L"+" + wstring(right - left - 1, L'-') + L"+";

    writeAt(left, 8, border, WHITE);
    writeAt(left, 10, border, WHITE);
    writeAt(left, 18, border, WHITE);

    // 가로 테두리 사이의 세로선도 x=left/right에 따로 출력한다.
    for (int y = 9; y < 18; ++y) {
        if (y == 10) continue;
        writeAt(left, y, L"|", WHITE);
        writeAt(right, y, L"|", WHITE);
    }

    writeAt(49, 9, L"FARM LOAN", YELLOW);
    writeAt(27, 12, L"토지 대출 상환 기간 : 30년", WHITE);
    writeAt(27, 14, L"대출 이자 : 매달 빠짐없이 납부", RED);
    writeAt(27, 16, L"보증인 : 이 땅의 새 주인", WHITE);
=======
    writeAt(21, 8, L"+------------------------------------------------------------------+", WHITE);
    writeAt(21, 9, L"|                          FARM LOAN                               |", YELLOW);
    writeAt(21, 10, L"+------------------------------------------------------------------+", WHITE);
    writeAt(21, 12, L"|      토지 대출 상환 기간 : 30년                                   |", WHITE);
    writeAt(21, 14, L"|      대출 이자          : 매달 빠짐없이 납부                       |", RED);
    writeAt(21, 16, L"|      보증인             : 이 땅의 새 주인                          |", WHITE);
    writeAt(21, 18, L"+------------------------------------------------------------------+", WHITE);
>>>>>>> 9aeeeb0dd51a526a82c610f789382b6c742e4e42
}

void Story::animateThrownRocks() {
    // 아버지가 양손에 든 두 개의 거대한 돌을 직접 던지는 컷신.
    // 화면의 문자만 변경하고 실제 Board 데이터는 건드리지 않는다.
    auto drawRock = [this](int x, int y, bool visible) {
        const int color = visible ? GRAY : BLACK;
        writeAt(x, y, visible ? L"  ____  " : L"        ", color);
        writeAt(x, y + 1, visible ? L" /####╲ " : L"        ", color);
        writeAt(x, y + 2, visible ? L" [@@@@] " : L"        ", color);
        };

    // 양손으로 각각 하나씩 들고 있다가, 갑자기 던진다.
    drawRock(72, 11, true);
    drawRock(99, 11, true);
    Sleep(550);
    drawRock(72, 11, false);
    drawRock(99, 11, false);

    // 두 돌이 포물선을 그리며 밭을 향해 날아간다.
    const int arcY[12] = { 11, 10, 9, 8, 8, 9, 10, 11, 12, 14, 16, 17 };
    for (int frame = 0; frame < 12; ++frame) {
        const int leftX = 72 - frame * 2;
        const int rightX = 99 - frame * 3;
        const int y = arcY[frame];

        drawRock(leftX, y, true);
        drawRock(rightX, y, true);
        Sleep(85);

        // 착지한 프레임은 지우지 않고 밭에 박힌 모습을 남긴다.
        if (frame != 11) {
            drawRock(leftX, y, false);
            drawRock(rightX, y, false);
        }
    }

    writeAt(47, 15, L"쾅!!", RED);
    writeAt(68, 15, L"쿵!!", RED);
    writeAt(48, 20, L"^^^", DARK_YELLOW);
    writeAt(66, 20, L"^^^", DARK_YELLOW);
    Sleep(500);
}

void Story::animateBugs() {
<<<<<<< HEAD
    // 2단계 클리어/3단계 게임 오버 컷신에서 공통으로 사용한다.
    // 캐릭터와 겹치지 않는 x=49~76의 중앙 통로로만 해충을 이동시킨다.
    // (이전 코드는 x=103에서 시작해 오른쪽 농부의 얼굴을 덮어썼다.)
    for (int t = 0; t < 20; ++t) {
        const int bugA = 72 - t;
        const int bugB = 68 - t;
        const int bugC = 75 - t;

        writeAt(bugA, 11, L"※", RED);
        writeAt(bugB, 14, L"※", RED);
        writeAt(bugC, 16, L"※", RED);
        Sleep(75);

        // 현재 프레임의 해충만 지운다. 캐릭터가 있는 자리에는 쓰지 않는다.
        writeAt(bugA, 11, L"  ", GRAY);
        writeAt(bugB, 14, L"  ", GRAY);
        writeAt(bugC, 16, L"  ", GRAY);
    }

    // 중앙 밭에 모인 해충 떼. 얼굴/몸통, 헤더, 대사창과는 겹치지 않는다.
    writeAt(51, 11, L"※   ※   ※   ※", RED);
    writeAt(53, 14, L"※    ※   ※", RED);
    writeAt(59, 16, L"※   ※", RED);
}

void Story::animateChaos() {
    // 마지막 단계: 돌 2개는 굴러오고, 해충 2마리는 날아온다.
    // 중앙 통로(x=54~82)만 사용하므로 양쪽 사람의 얼굴과 몸은 지워지지 않는다.
    // 효과 문구나 추가 텍스트 없이 장애물의 움직임만 보여 준다.
    for (int t = 0; t < 19; ++t) {
        const int rockA = 76 - t;       // 아래쪽 돌: 76 -> 58
        const int rockB = 75 - t / 2;   // 위쪽 돌: 75 -> 66
        const int bugA = 73 - t;        // 윗쪽 해충: 73 -> 55
        const int bugB = 67 - t / 2;    // 아랫쪽 해충: 67 -> 58

        writeAt(rockA, 18, L"(@@@@)", GRAY);
        writeAt(rockB, 17, L"[@@@@]", WHITE);
        writeAt(bugA, 11, L"※", RED);
        writeAt(bugB, 14, L"※", RED);
        Sleep(78);

        if (t < 18) {
            writeAt(rockA, 18, L"      ", GRAY);
            writeAt(rockB, 17, L"      ", GRAY);
            writeAt(bugA, 11, L"  ", GRAY);
            writeAt(bugB, 14, L"  ", GRAY);
        }
    }
}

=======
    // 구름처럼 보이는 별표 대신 실제 해충 기호(※)를 사용한다.
    // 오른쪽에서 여러 마리의 벌레가 밭으로 몰려드는 장면.
    for (int t = 0; t < 18; ++t) {
        const int x = 103 - t * 3;
        const int y = 10 + (t % 3);
        writeAt(x, y, L"※", RED);
        writeAt(x + 5, y + 2, L"※", RED);
        writeAt(x - 5, y + 4, L"※", RED);
        Sleep(75);
        // 한글 콘솔에서 ※는 두 칸 폭으로 출력되므로 공백 두 칸으로 지운다.
        writeAt(x, y, L"  ");
        writeAt(x + 5, y + 2, L"  ");
        writeAt(x - 5, y + 4, L"  ");
    }
    writeAt(42, 10, L"※   ※   ※   ※", RED);
    writeAt(46, 13, L"  ※   ※  ※   ※", RED);
    writeAt(50, 16, L"※  ※   ※  ※", RED);
    writeAt(63, 18, L"※  ※", RED);
}

void Story::animateChaos() {
    // 아래 돌은 굴러오고 위 벌레는 날아온다.
    for (int t = 0; t < 20; ++t) {
        int rockX = 92 - t * 3;
        int bugX = 93 - t * 2;
        int bugY = 10 + (t % 4);
        writeAt(rockX, 19, L"(@@)", GRAY);
        writeAt(bugX, bugY, L"* ** *", RED);
        Sleep(72);
        writeAt(rockX, 19, L"    ");
        writeAt(bugX, bugY, L"      ");
    }
    writeAt(33, 19, L"[@@@@] [@@@@] [@@@@]", WHITE);
    writeAt(37, 12, L"**  *  **  ***  *", RED);
    writeAt(37, 15, L"* **  **  *", RED);
    writeAt(30, 18, L"!!! 농장 대혼란 !!!", YELLOW);
    Sleep(330);
}

>>>>>>> 9aeeeb0dd51a526a82c610f789382b6c742e4e42
void Story::playOpening() {
    header(L"PROLOGUE 01/03", L"취업이 잘 된다더니... AI 시대에 들어선 컴공과 학생");
    farmer(13, 12, 2); laptop(58, 10);
    dialogue(L"주인공", L"컴공과에 가면 취업은 걱정 없다더니...", L"신입 채용은 줄고 AI는 갈수록 똑똑해지잖아!");
    waitNext();

    header(L"PROLOGUE 02/03", L"취업 대신 부농을 꿈꾸며 아버지를 찾아가다");
    farmland(1); farmer(12, 12, 1); father(78, 12);
    dialogue(L"주인공", L"아버지! 그 농장 저한테 물려주세요.", L"제가 농사로 떼돈을 벌어서 부자가 되겠습니다!");
    waitNext();

    header(L"PROLOGUE 03/03", L"하지만 아버지는 순순히 땅을 물려주지 않았다");
    farmland(0); father(14, 12, true); farmer(80, 12, 2);
    dialogue(L"아버지", L"내 땅이 그렇게 쉽게 생기는 줄 아느냐?", L"사계절의 농사 시험을 통과하면 그때 물려주마!", YELLOW);
    waitNext();
}

void Story::playStageStart(int level) {
    if (level < 0 || level > 3) return;
    static const wchar_t* title[] = { L"1단계 - 겨울", L"2단계 - 봄", L"3단계 - 여름", L"4단계 - 가을" };
    static const wchar_t* scene[] = {
        L"아버지에게 실력을 증명하기 위한 첫 번째 수확",
        L"아버지가 던진 거대한 돌이 박힌 밭",
        L"여름의 공포! 농작물을 갉아먹는 해충 떼",
        L"돌과 해충의 협공! 최후의 농사 시험"
    };
    header(L"STAGE START", title[level]);
<<<<<<< HEAD
    // 스테이지 설명은 구분선(y=6) 아래의 그림 영역이 아니라 헤더 내부(y=5)에 출력.
    // 봄/여름의 꽃과 해가 y=8~11에 그려져도 제목과 겹치지 않는다.
    writeAt(9, 5, scene[level], WHITE);
=======
    writeAt(9, 7, scene[level], WHITE);
>>>>>>> 9aeeeb0dd51a526a82c610f789382b6c742e4e42
    farmland(level);
    farmer(16, 12, level == 0 ? 1 : 2);
    if (level == 1 || level == 3) writeAt(57, 18, L"[@@@@]      [@@@@]", GRAY);
    if (level == 2 || level == 3) writeAt(59, 12, L"※  ※   ※  ※", RED);
    if (level == 0)
        dialogue(L"주인공", L"첫 번째 겨울쯤이야 거뜬하지!", L"수확해서 아버지에게 인정받고 말겠어!");
    else if (level == 1)
        dialogue(L"주인공", L"대체 돌은 왜 이렇게 많아진 거야?!", L"그래도 이번 봄 농사를 포기할 수는 없어!");
    else if (level == 2)
        dialogue(L"주인공", L"돌은 없어졌지만 이번엔 해충이라니...", L"작물을 지키고 반드시 여름을 넘기겠어!");
    else
        dialogue(L"주인공", L"돌도 해충도 한꺼번에 덤비라고 해!", L"이번 가을만 버티면 드디어 내 땅이 된다!");
    waitNext();
}

void Story::playStageClear(int level) {
    if (level < 0 || level > 2) return;
    header(L"STAGE CLEAR", L"수확에 성공한 아들, 아버지 앞에서 우쭐대다");
    farmland(level); farmer(13, 12, 1); father(80, 12);
    if (level == 0)
        dialogue(L"주인공", L"아버지! 겨울 농사도 별거 없네요?", L"이 정도면 땅을 바로 주셔도 되겠는데요?");
    else if (level == 1)
        dialogue(L"주인공", L"거대한 돌도 저를 막지 못했습니다!", L"이제 정말 인정하시는 거죠?");
    else
        dialogue(L"주인공", L"해충까지 이겼는데 이젠 뭐가 남았죠?", L"아버지도 제가 농사 천재인 걸 인정하시죠?");
    waitNext();

    if (level == 0) {
        header(L"1단계 CLEAR / 반격", L"아버지는 갑자기 양손에 거대한 돌을 번쩍 들었다!");
        farmland(1); farmer(13, 12, 2); father(80, 12);
        animateThrownRocks();
        dialogue(L"아버지", L"호오, 제법이군! 그럼 이것도 이겨 봐라!", L"자, 양손의 돌을 받아라! 밭에 제대로 박혔구나! 허허!", YELLOW);
        waitNext();

        header(L"2단계 예고", L"아버지가 던진 거대한 돌 두 개가 밭에 박혔다!");
        farmland(1); farmer(16, 12, 2);
        writeAt(56, 18, L"[@@@@]    [@@@@]    [@@@@]", GRAY);
        dialogue(L"주인공", L"아버지!! 갑자기 그 큰 돌을 왜 던지세요?!", L"저걸 치우면서 농사 지으라고요?!");
        waitNext();
    }
    else if (level == 1) {
        header(L"2단계 CLEAR / 새로운 위협", L"아버지가 손짓하자 벌레 떼가 밭으로 몰려온다!");
        farmland(2); father(13, 12, true); farmer(79, 12, 2);
        animateBugs();
        dialogue(L"아버지", L"돌은 치웠느냐? 이번에는 벌레 떼다!", L"작물을 갉아먹는 녀석들까지 막아 보거라!", YELLOW);
        waitNext();

        header(L"3단계 예고", L"사방에서 몰려온 해충 떼가 밭을 덮쳤다!");
        farmland(2); farmer(13, 12, 2);
        writeAt(43, 10, L"※  ※   ※   ※   ※", RED);
        writeAt(48, 15, L"※   ※  ※   ※", RED);
        dialogue(L"주인공", L"으아아악! 벌레 떼가 이렇게 많다고요?!", L"아버지! 이번에는 작물을 지켜 내겠어요!");
        waitNext();
    }
    else {
        header(L"3단계 CLEAR / 마지막 명령", L"아들의 비아냥에 아버지가 마지막 시험을 꺼내 들었다");
        farmland(3); farmer(14, 12, 1); father(79, 12, true);
        dialogue(L"아버지", L"그래, 네가 아주 자신만만하구나.", L"돌들아! 해충들아! 저 밭을 엉망진창으로 만들어라!", YELLOW);
        waitNext();

        header(L"FINAL STAGE 예고", L"돌은 굴러오고, 해충은 날아온다!");
        farmland(3); father(9, 12, true); farmer(82, 12, 2);
        animateChaos();
        dialogue(L"주인공", L"저... 저 많은 돌과 벌레가 한꺼번에?!", L"아버지!! 저한테 왜 이러시는 거예요!!!");
        waitNext();
    }
}

void Story::playGameOver(int level) {
    if (level < 0 || level > 3) level = 0;
    static const wchar_t* title[] = { L"겨울의 좌절", L"봄의 돌밭", L"여름의 해충 떼", L"최후의 가을, 돌과 해충" };
    header(L"GAME OVER", title[level]);
    farmland(level); farmer(36, 12, 3);
    if (level == 0) {
        writeAt(15, 8, L"*       *        *      *        *", SKY_BLUE);
        dialogue(L"주인공", L"첫 겨울부터 실패라니... 난 뭘 할 수 있는 거지?", L"아버지, 다시 한 번만 기회를 주세요...");
        // [복학 대사] 1단계(겨울) 실패 시 아버지가 등장해 한마디
        waitNext();
        father(80, 12, true);
        dialogue(L"아버지", L"첫 겨울도 못 버티는 녀석이 무슨 농사냐!", L"농사는 그만두고 복학이나 해라!", YELLOW);
    }
    else if (level == 1) {
        for (int y = 9; y <= 14; ++y) {
            writeAt(41, y, L" [@@@@] ", GRAY);
            Sleep(95);
            writeAt(41, y, L"        ");
        }
        writeAt(37, 17, L"[@@@@@@]", GRAY);
        dialogue(L"주인공", L"으악! 돌에 깔려 버렸어...!", L"아버지, 저 정말 농사 관둬야 하나요...?");
    }
    else if (level == 2) {
        animateBugs();
        dialogue(L"주인공", L"벌레가 사방에... 작물이 다 사라졌어!", L"코드를 짜는 것보다 농사가 더 어려울 줄이야...");
    }
    else {
        animateChaos();
        dialogue(L"주인공", L"돌도 벌레도... 이제 숨을 곳이 없어...", L"아버지의 마지막 시험은 너무 어려웠어...");
    }
    waitNext();
}

void Story::showEnding() {
    header(L"TRUE ENDING 01/03", L"사계절을 버티고 아버지에게 땅을 물려받다!");
    farmland(1); farmer(14, 12, 1); father(78, 12);
    dialogue(L"아버지", L"잘했다. 이제부터 이 땅은 네 것이다!", L"네 농사 실력을 인정할 수밖에 없겠구나.", YELLOW);
    waitNext();

    header(L"TRUE ENDING 02/03", L"아버지가 건네준 마지막 서류 한 장");
    loanPaper();
    dialogue(L"주인공", L"잠깐... 농지 대출 상환 기간이 30년?!", L"아버지! 이 땅은 물려주신 게 아니라 빚까지 주신 거잖아요!");
    waitNext();

    header(L"TRUE ENDING 03/03", L"부자가 되는 꿈은 여전히 진행 중이다");
    farmland(0); farmer(14, 12, 2); father(80, 12);
    dialogue(L"아버지", L"허허허! 앞으로 30년은 농사에 매진하거라.", L"이자를 다 갚을 때쯤이면 정말 부농이 되어 있겠지!", YELLOW);
    waitNext();

    header(L"THE END", L"부자가 되려고 물려받은 땅. 다음 목표는 30년 대출 상환!");
    farmland(0); farmer(14, 12, 3);
    writeAt(55, 10, L"30 YEARS LEFT...", RED);
    writeAt(55, 12, L"LOAN PAYMENT: 1 / 360", YELLOW);
    dialogue(L"주인공", L"취업이 힘들어서 농부가 됐는데...", L"앞으로 30년 동안 더 열심히 살아야겠네...!");
    waitNext();
}

// 아래의 세 메서드는 게임 화면 오른쪽 패널과 호환되도록 유지한다.
void Story::showIntro() {
    SetColor(GREEN);
    gotoxy(60, 2); cout << "TETRIS FARM";
    SetColor(YELLOW);
    gotoxy(59, 4); cout << "젊은 농부의 꿈";
    SetColor(GRAY);
    gotoxy(45, 7); cout << "아버지의 농장을 물려받기 위한 도전!";
    gotoxy(45, 9); cout << "사계절의 시련을 이겨 내세요.";
    gotoxy(45, 11); cout << "스테이지를 클리어해 땅을 얻으세요.";
}

void Story::showStory(int level) {
    static const char* text[4][2] = {
        { "겨울: 첫 수확을 시작하자!", "아버지의 인정을 받기 위한 첫걸음." },
        { "봄: 돌이 박힌 밭을 정리하자!", "커다란 돌을 조심하며 수확하자." },
        { "여름: 벌레 떼가 나타났다!", "해충이 퍼지기 전에 수확하자." },
        { "가을: 최후의 농사 시험!", "돌과 해충을 모두 이겨내자." }
    };
    if (level < 0 || level > 3) return;
    SetColor(YELLOW);
    // [화면 폭] 콘솔 가로가 100칸이어도 잘리지 않게 x=62 ~ 97 안에서만 출력
    gotoxy(62, 2); cout << "====== 농부의 이야기 ======";
    SetColor(GRAY);
    for (int i = 4; i <= 6; ++i) {
        gotoxy(62, i); cout << string(36, ' ');   // [화면 폭] 48 -> 36 (넘치면 다음 줄로 밀려 화면이 깨짐)
    }
    gotoxy(62, 4); cout << text[level][0];
    gotoxy(62, 5); cout << text[level][1];
}

void Story::showFarmField(int level, int progress) {
    SetColor(YELLOW);
    gotoxy(62, 8); cout << "========= 농작물 수확 현황 =========";
    for (int row = 0; row < 4; ++row) {
        int y = 10 + row * 4;
        SetColor(GRAY);
        gotoxy(62, y + 1); cout << row + 1 << "단계";
        for (int col = 0; col < 4; ++col) {
            int x = 73 + col * 9;
            bool harvested = row < level || (row == level && col < progress / 5);
            SetColor(harvested ? DARK_YELLOW : GREEN);
            gotoxy(x, y);     cout << (harvested ? "     " : " \\|/ ");
            gotoxy(x, y + 1); cout << "  |  ";
            gotoxy(x, y + 2); cout << (harvested ? " ___ " : " / \\ ");
        }
    }
    SetColor(GRAY);
    cout << flush;
}


// ===================== [아버지 한마디] =====================
// 게임 화면 오른쪽 가운데(x=62, y=8~11). 위는 농부의 이야기(y=2~5), 아래는 작물 기록(y=14~).
// 콘솔 폭 100칸에서도 잘리지 않게 한 줄을 34칸 안쪽으로 쓴다.
void Story::showFatherTalk(FatherEvent e, int level)
{
    if (level < 0 || level > 3) level = 0;
    // 계절이 바뀔 때 대사 (스테이지 1~4 = 겨울, 봄, 여름, 가을)
    static const char* seasonLine[4] = {
        "\"겨울이구나. 언 땅부터 일궈라.",
        "\"봄이 왔구나. 돌을 조심해라.",
        "\"여름이다. 벌레가 꼬일 게다.",
        "\"가을이다. 마지막 수확이다."
    };

    string line1, line2;
    switch (e) {
    case FatherEvent::Start:
        line1 = "\"이 땅을 물려받고 싶다면";
        line2 = " 농사 실력부터 보여 봐라.\"";
        break;
    case FatherEvent::Harvest:
        line1 = "\"음, 제법 수확했구나.";
        line2 = " 목표 금액까지 힘내거라.\"";
        break;
    case FatherEvent::BigHarvest:
        line1 = "\"오! 한 번에 이렇게 많이?";
        line2 = " 이제 좀 농부 같구나!\"";
        break;
    case FatherEvent::PestLine:
        line1 = "\"벌레 먹은 작물은";
        line2 = " 제값을 못 받는단다...\"";
        break;
    case FatherEvent::PestAppear:
        line1 = "\"해충이 생겼다!";
        line2 = " 번지기 전에 빨리 수확해라!\"";
        break;
    case FatherEvent::PestSpread:
        line1 = "\"해충이 옆 작물로 번졌어!";
        line2 = " 서둘러라!\"";
        break;
    case FatherEvent::NextSeason:
        line1 = seasonLine[level];
        line2 = " 이번 계절도 잘 해내 보거라.\"";
        break;
    }

    SetColor(YELLOW);
    gotoxy(62, 8);
    cout << "====== 아버지의 한마디 ======";

    // 이전 대사 지우고 새 대사
    SetColor(WHITE);
    gotoxy(62, 10); cout << string(34, ' ');
    gotoxy(62, 10); cout << line1;
    gotoxy(62, 11); cout << string(34, ' ');
    gotoxy(62, 11); cout << line2;

    SetColor(GRAY);
    cout << flush;
}

// ===================== [밭 도감] =====================
// 게임 시작 전(단계 선택 화면) 조작키 상자 아래에 기호 설명. 오른쪽 인트로 글(x=45~)과 안 겹치게 짧게
void Story::showLegend(int x, int y)
{
    SetColor(YELLOW);
    gotoxy(x, y);
    cout << "========= 밭 도감 =========";

    SetColor(GREEN);
    gotoxy(x, y + 2); cout << "■";
    SetColor(GRAY);   cout << " 작물 : 한 줄 채우면 수확(+돈)";

    SetColor(8);      // 돌 = 어두운 회색 (StoneBlock::color 와 같게)
    gotoxy(x, y + 3); cout << "●";
    SetColor(GRAY);   cout << " 돌   : 2번 수확해야 깨짐";

    SetColor(8);
    gotoxy(x, y + 4); cout << "◎";
    SetColor(GRAY);   cout << " 금간 돌 : 한 번 더 수확";

    SetColor(SKY_BLUE);   // 해충 = 하늘색 (PestBlock::color 와 같게)
    gotoxy(x, y + 5); cout << "※";
    SetColor(GRAY);   cout << " 해충 : 돈 절반, 옆으로 번짐";

    cout << flush;
}
