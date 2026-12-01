#pragma once
#include <string>

// [아버지 한마디] 게임 중 일어나는 사건. GameManager 가 알려 주면 Story 가 알맞은 대사를 고른다
enum class FatherEvent {
    Start,        // 게임 시작
    Harvest,      // 줄 1~2개 수확
    BigHarvest,   // 줄 3개 이상 한 번에 수확
    PestLine,     // 해충 먹은 줄을 수확 (돈 절반)
    PestAppear,   // 해충이 새로 생김
    PestSpread,   // 해충이 옆으로 번짐
    NextSeason    // 다음 계절(단계)로 넘어감
};

// Story는 콘솔 컷신과 게임 화면 우측의 스토리 패널만 출력한다.
// 게임 상태 변경, 스테이지 판정, Board 처리는 GameManager 책임이다.
class Story {
private:
    enum {
        BLACK = 0, DARK_YELLOW = 6, GRAY = 7, GREEN = 10,
        RED = 12, YELLOW = 14, WHITE = 15, SKY_BLUE = 11
    };

    void gotoxy(int x, int y);
    void SetColor(int color);
    void prepareScreen();
    void clearScene();
    void writeAt(int x, int y, const std::wstring& text, int color = GRAY);
    void typeAt(int x, int y, const std::wstring& text, int color = WHITE, int speed = 11);
    void header(const std::wstring& chapter, const std::wstring& scene);
    void dialogue(const std::wstring& speaker,
        const std::wstring& line1,
        const std::wstring& line2 = L"",
        int speakerColor = GREEN);
    void waitNext();

    void farmer(int x, int y, int mood); // 0 보통, 1 우쭐, 2 기겁, 3 쓰러짐
    void father(int x, int y, bool pointing = false);
    void farmland(int season); // 0 겨울, 1 봄, 2 여름, 3 가을
    void laptop(int x, int y);
    void loanPaper();
    void animateThrownRocks();
    void animateBugs();
    void animateChaos();

public:
    // 기존 메서드는 삭제하지 않고 유지: 게임 UI 오른쪽 스토리 패널
    void showIntro();
    void showStory(int level);
    void showFarmField(int level, int progress);
    void showEnding();

    // 새 전체 화면 컷신: 매 페이지마다 아무 키를 눌러 진행
    void playOpening();
    void playStageStart(int level);       // 0~3
    void playStageClear(int level);       // 0~2, 마지막은 showEnding()
    void playGameOver(int level);         // 0~3

    // [아버지 한마디] 게임 화면 오른쪽(x=62, y=8~11)에 사건마다 바뀌는 아버지 대사
    void showFatherTalk(FatherEvent e, int level);
    // [밭 도감] 게임 시작 전(단계 선택 화면)에 기호 설명 (x, y = 왼쪽 위 위치)
    void showLegend(int x, int y);
};