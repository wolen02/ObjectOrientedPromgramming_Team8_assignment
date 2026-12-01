#pragma once
#include"Board.h"
#include"CropBlock.h"
#include "Story.h"  // [스토리] 스토리 출력 클래스
#include<memory>

class GameManager
{
private:
	// 우리는 4단계로 나눌거니까, 각 단계의 stage 정보를 저장할 공간 마련
	struct Stage {
		int speed;
		int stick_rate;
		int clear_score;
	};
	Stage stage_data[4];
	int score;
	int stageStartScore = 0;  // 현재 스테이지 시작 시점의 누적 기준 점수, 이 점수가 게임의 클리어 점수와 같으면 다음 스테이지로
	int level;
	int is_gameover;
	bool is_win = false;  // [스토리] 마지막 단계 클리어 여부
	int lines;
	int planted[7] = {};  // [작물 기록] 착지한 작물 7종의 누적 개수
	int ab_x;
	int ab_y;
	// 보드는 불러오면 알아서 초기화 되게 보드에서 만들기. 나는 그냥 사용만.
	Board board;
	Story story;  // [스토리] GameManager가 스토리 출력 시점 결정
	std::unique_ptr<CropBlock> curBlock;
	std::unique_ptr<CropBlock> nextBlock;

	enum {
		BLACK,      /*  0 : 까망 */
		DARK_BLUE,    /*  1 : 어두운 파랑 */
		DARK_GREEN,    /*  2 : 어두운 초록 */
		DARK_SKY_BLUE,  /*  3 : 어두운 하늘 */
		DARK_RED,    /*  4 : 어두운 빨강 */
		DARK_VOILET,  /*  5 : 어두운 보라 */
		DARK_YELLOW,  /*  6 : 어두운 노랑 */
		GRAY,      /*  7 : 회색 */
		DARK_GRAY,    /*  8 : 어두운 회색 */
		BLUE,      /*  9 : 파랑 */
		GREEN,      /* 10 : 초록 */
		SKY_BLUE,    /* 11 : 하늘 */
		RED,      /* 12 : 빨강 */
		VOILET,      /* 13 : 보라 */
		YELLOW,      /* 14 : 노랑 */
		WHITE,      /* 15 : 하양 */
	};
public:
	GameManager();
	~GameManager();

	// 새로운 블록 생성
	std::unique_ptr<CropBlock> makeNewBlock();

	// 한 칸 하강. 이동했다면 true, 착지하거나 게임 오버면 false
	bool moveDownOne();

	// 현재 보드와 UI를 같은 위치에 다시 출력
	void redraw();

	// 게임 시작시 실행화면 출력
	int init(); // 변수 초기화 => 생성자로 하면 될 듯
	int gotoxy(int x, int y);
	int show_logo();
	void SetColor(int color);

	int show_next_block(Block& b);
	int show_gameover();
	int show_gamestat();
	void show_planted();  // [작물 기록] 종류별 누적 개수와 작물 고유색 출력
	int input_data();
	int show_cur_block(Block& b, int x, int y);
};

