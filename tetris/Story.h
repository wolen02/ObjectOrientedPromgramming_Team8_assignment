#pragma once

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
};