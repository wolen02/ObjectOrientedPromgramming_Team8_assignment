#pragma once
#include <string>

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
    void farmland(int season); // 0 겨울, 1 봄, 2 여름, 3 마지막 겨울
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
};