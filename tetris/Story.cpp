#include "Story.h"
#include <windows.h>
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

void Story::gotoxy(int x, int y)
{
    COORD pos;
    pos.X = (SHORT)x;
    pos.Y = (SHORT)y;

    SetConsoleCursorPosition(
        GetStdHandle(STD_OUTPUT_HANDLE), pos
    );
}

void Story::SetColor(int color)
{
    SetConsoleTextAttribute(
        GetStdHandle(STD_OUTPUT_HANDLE), color
    );
}
void Story::showIntro()
{
    // [추가] 게임 스토리 출력

    SetColor(GREEN);
    gotoxy(60, 2);
    cout << "TETRIS FARM";

    SetColor(YELLOW);
    gotoxy(59, 4);
    cout << "젊은 농부의 꿈";

    SetColor(GRAY);

    gotoxy(45, 7);
    cout << "어느 작은 마을에 부자가 되는 꿈을 가진";

    gotoxy(45, 8);
    cout << "젊은 농부가 살고 있었습니다.";

    gotoxy(45, 10);
    cout << "하지만 농부의 앞에는 수많은 어려움이";

    gotoxy(45, 11);
    cout << "기다리고 있었습니다.";

    gotoxy(45, 13);
    cout << "밭에 가득한 돌, 작물을 위협하는 해충,";

    gotoxy(45, 14);
    cout << "등이 나올 겁니다!!!";

    gotoxy(45, 17);
    cout << "작물을 심고 수확하여 돈을 모으세요.";

    SetColor(GREEN);
    gotoxy(45, 20);
    cout << "모든 시련을 극복하고 부자가 되세요!";

    SetColor(GRAY);
    // [추가] 농부 캐릭터 출력

    SetColor(YELLOW);

    gotoxy(85, 7);
    cout << "    .--------.";
    gotoxy(85, 8);
    cout << "   [__________]";
    gotoxy(85, 9);
    cout << "     | o  o |┬┬┬┬┬";
    gotoxy(85, 10);
    cout << "     |  __  |└─┼─┘";
    gotoxy(85, 11);
    cout << "      `____'   |";
    gotoxy(85, 12);
    cout << "     --|  |----|";
    gotoxy(85, 13);
    cout << "       |__|    |";
    gotoxy(85, 14);
    cout << "       |  |    |";
    gotoxy(85, 15);
    cout << "      _|  |_   |";

    SetColor(GRAY);
}
void Story::showStory(int level)
{
    SetColor(14);

    gotoxy(62, 2);
    cout << "========== 농부의 이야기 ==========";

    SetColor(7);

    // 이전 스토리 지우기
    for (int i = 4; i <= 6; i++) {
        gotoxy(62, i);
        cout << string(48, ' ');
    }

    switch (level) {
    case 0:
        gotoxy(62, 4);
        cout << "밭에 돌이 너무 많아!";
        gotoxy(62, 5);
        cout << "돌을 제거하고 작물을 수확하자.";
        break;

    case 1:
        gotoxy(62, 4);
        cout << "해충으로부터 작물을 지켜야 해!";
        gotoxy(62, 5);
        cout << "이번에는 수확을 성공시키자.";
        break;

    case 2:
        gotoxy(62, 4);
        cout << "이제 곧 겨울이 다가올 거야.";
        gotoxy(62, 5);
        cout << "서둘러 작물을 수확하자!";
        break;

    case 3:
        gotoxy(62, 4);
        cout << "이제 마지막 수확이야!";
        gotoxy(62, 5);
        cout << "조금만 더 힘내자!";
        break;
    }
}
void Story::showFarmField(int level, int lines)
{
    SetColor(14);

    gotoxy(62, 8);
    cout << "========= 농작물 수확 현황 =========";

    for (int row = 0; row < 4; row++) {

        int y = 10 + row * 4;

        SetColor(7);
        gotoxy(62, y + 1);
        cout << row + 1 << "단계";

        for (int col = 0; col < 4; col++) {

            int x = 73 + col * 9;

            bool harvested =
                row < level ||
                (row == level && col < lines / 5);

            if (harvested) {
                SetColor(6);

                gotoxy(x, y);
                cout << "     ";

                gotoxy(x, y + 1);
                cout << "  |  ";

                gotoxy(x, y + 2);
                cout << " ___ ";
            }
            else {
                SetColor(10);

                gotoxy(x, y);
                cout << " `|' ";

                gotoxy(x, y + 1);
                cout << "  |  ";

                gotoxy(x, y + 2);
                cout << " _|_ ";
            }
        }
    }

    SetColor(7);
    cout << flush;
}

void Story::showEnding()
{

    system("cls");

    SetColor(YELLOW);

    gotoxy(45, 3);
    cout << "★ FARM COMPLETE! ★";

    gotoxy(47, 6);
    cout << "    .--------.";
    gotoxy(47, 7);
    cout << "   [__________]";
    gotoxy(47, 8);
    cout << "     | ^  ^ |";
    gotoxy(47, 9);
    cout << "     | `--' |";
    gotoxy(47, 10);
    cout << "      `____'";
    gotoxy(47, 11);
    cout << "   ----|  |----";
    gotoxy(47, 12);
    cout << "       |__|";
    gotoxy(47, 13);
    cout << "       |  |";
    gotoxy(47, 14);
    cout << "      _|  |_";

    SetColor(WHITE);

    gotoxy(40, 17);
    cout << "모든 수확을 완료했습니다!";

    SetColor(GRAY);
    cout << flush;
}


// ===================== [아버지 한마디] =====================
// 오른쪽 아래(x=62~, y=8~21)에 아버지 대사와 밭 도감을 출력한다.
// (원래 수확 현황 그림 자리. 남은 줄 수는 왼쪽 "남은 수확"에 이미 나온다)

void Story::showFatherTalk(FatherEvent e, int level)
{
    // 계절 이름 (스테이지 1~4 = 겨울, 봄, 여름, 가을)
    static const char* season[4] = { "겨울", "봄", "여름", "가을" };
    if (level < 0 || level > 3) level = 0;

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
        line1 = "\"해충이 먹은 작물은";
        line2 = " 팔 수가 없단다...\"";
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
        line1 = string("\"") + season[level] + "이 왔구나.";
        line2 = " 이번 계절도 잘 해내 보거라.\"";
        break;
    }

    SetColor(YELLOW);
    gotoxy(62, 8);
    cout << "========== 아버지의 한마디 ==========";

    // 이전 대사 지우고 새 대사
    SetColor(WHITE);
    gotoxy(62, 10);
    cout << string(46, ' ');
    gotoxy(62, 10);
    cout << line1;
    gotoxy(62, 11);
    cout << string(46, ' ');
    gotoxy(62, 11);
    cout << line2;

    SetColor(GRAY);
    cout << flush;
}

void Story::showLegend(int x, int y)
{
    // [밭 도감] 게임 시작 전(단계 선택 화면)에 보여 주는 기호 설명
    //  인트로 글(x=45~)과 겹치지 않게 한 줄을 30칸 안쪽으로 짧게
    SetColor(YELLOW);
    gotoxy(x, y);
    cout << "========= 밭 도감 =========";

    SetColor(GREEN);
    gotoxy(x, y + 2);
    cout << "■";
    SetColor(GRAY);
    cout << " 작물 : 한 줄 채우면 수확(+돈)";

    SetColor(8);   // [돌 색] 어두운 회색 (StoneBlock::color 와 같게)
    gotoxy(x, y + 3);
    cout << "●";
    SetColor(GRAY);
    cout << " 돌   : 2번 수확해야 깨짐";

    SetColor(8);   // 어두운 회색
    gotoxy(x, y + 4);
    cout << "◎";
    SetColor(GRAY);
    cout << " 금간 돌 : 한 번 더 수확";

    SetColor(11);   // [작물 색] 해충 = 하늘색 (PestBlock::color 와 같게)
    gotoxy(x, y + 5);
    cout << "※";
    SetColor(GRAY);
    cout << " 해충 : 돈 0원, 옆으로 번짐";

    cout << flush;
}
