#pragma once

// [아버지 한마디] 게임 중 일어나는 사건. GameManager 가 알려 주면 Story 가 알맞은 대사를 고른다
enum class FatherEvent {
    Start,        // 게임 시작
    Harvest,      // 줄 1~2개 수확
    BigHarvest,   // 줄 3개 이상 한 번에 수확
    PestLine,     // 해충 먹은 줄을 수확 (돈 없음)
    PestAppear,   // 해충이 새로 생김
    PestSpread,   // 해충이 옆으로 번짐
    NextSeason    // 다음 계절(단계)로 넘어감
};

class Story {
private:
    enum {
        BLACK = 0,
        DARK_YELLOW = 6,
        GRAY = 7,
        GREEN = 10,
        RED = 12,
        YELLOW = 14,
        WHITE = 15
    };
    void gotoxy(int x, int y);
    void SetColor(int color);

public:
    void showIntro();
    void showStory(int level);
    void showFarmField(int level, int lines);
    void showEnding();

    // [아버지 한마디] 오른쪽 아래: 사건마다 바뀌는 아버지 대사
    void showFatherTalk(FatherEvent e, int level);
    // [밭 도감] 게임 시작 전 화면에 기호 설명 (x, y = 왼쪽 위 위치)
    void showLegend(int x, int y);
};