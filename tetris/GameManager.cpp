#include "GameManager.h"
#include<iostream>
#include <windows.h>
// 콘솔에서 키보드가 눌린 상태인지 확인하는 _kbhit()함수 포함하는 헤더
#include<conio.h>
#include"CropBlock.h"
#include <cstdlib>
#include <ctime>
#include <utility>

#define EXT_KEY			0xffffffe0	//확장키 인식값 
#define KEY_LEFT		0x4b
#define KEY_RIGHT		0x4d
#define KEY_UP			0x48
#define KEY_DOWN		0x50
using namespace std;

GameManager::GameManager()
	: score(0), level(0), is_gameover(0), lines(0), ab_x(5), ab_y(1)
{
	// 난수 설정
	srand((unsigned)time(NULL));

	// Board는 멤버 생성 시 자동 초기화됨 (unique_ptr 때문에 대입 불가)

	// Stage 정보 저장.
	stage_data[0] = { 40, 20, 10 };
	stage_data[1] = { 38, 18, 2500 };
	stage_data[2] = { 35, 18, 3000 };
	stage_data[3] = { 30, 17, 3500 };

}

GameManager::~GameManager()
{
}

unique_ptr<CropBlock> GameManager::makeNewBlock()
{
	int rate = rand() % 100;
	int shape;

	if (rate <= stage_data[level].stick_rate)
		shape = 0;
	else
		shape = rand() % 6 + 1;

	return std::make_unique<CropBlock>(shape);
}

bool GameManager::moveDownOne()
{
	// 1. 현재 위치의 블록을 보드에서 삭제
	if (board.removeBlock(*curBlock) != 0)
	{
		is_gameover = 1;
		return false;
	}

	// 2. 한 칸 아래로 이동 시도
	curBlock->moveDown();

	// 3. 이동할 수 있다면 새 위치에 저장
	if (board.canPlace(*curBlock))
	{
		if (board.place(*curBlock) != 0)
			is_gameover = 1;

		return !is_gameover;
	}

	// 4. 이동할 수 없다면 이전 위치로 복구
	curBlock->moveUp();

	if (board.place(*curBlock) != 0)
	{
		is_gameover = 1;
		return false;
	}

	// 5. 블록이 보드 위쪽에 걸친 상태면 게임 오버
	if (curBlock->isAboveTop())
	{
		is_gameover = 1;
		return false;
	}

	// 6. 현재 블록은 착지했으므로 고정된 상태
	// 완성된 줄 삭제
	// [스토리] 착지 직전 진행도를 저장해 실제 변경 시에만 화면 갱신
	int oldLevel = level;
	int oldHarvest = lines / 5;

	// 교수님 원본 테트리스의 줄 삭제 효과
	bool boardDrawn = false;

	for (int y = 0; y < 20; y++)
	{
		bool isFull = true;

		// 한 줄이 전부 채워졌는지 검사
		for (int x = 1; x < 13; x++)
		{
			if (board.getCell(x, y) == 0)
			{
				isFull = false;
				break;
			}
		}

		if (!isFull)
			continue;

		// 착지한 블록까지 화면에 먼저 출력
		if (!boardDrawn)
		{
			gotoxy(0, 0);
			board.showBoard();
			boardDrawn = true;
		}

		SetColor(WHITE);

		// 1. 왼쪽부터 파란색 □ 출력
		for (int x = 1; x < 13; x++)
		{
			gotoxy(18 + x * 2, y + 2);
			printf("□");
			fflush(stdout);
			Sleep(10);
		}

		// 2. 왼쪽부터 공백으로 삭제
		for (int x = 1; x < 13; x++)
		{
			gotoxy(18 + x * 2, y + 2);
			printf("  ");
			fflush(stdout);
			Sleep(10);
		}
	}

	SetColor(GRAY);

	// 3. 애니메이션 종료 후 실제 보드 데이터 삭제
	int cleared = board.checkFullLine();

	// [추가] 해충이 포함된 줄은 점수 없음 (줄 수는 그대로 계산)
	int scoringLines = cleared - board.pestLineCleared();
	for (int k = 0; k < scoringLines; k++)
	{
		score += 100 + level * 10 + rand() % 10;
	}
	// 현재 스테이지에서 획득한 점수
	int earnedScore = score - stageStartScore;

	// Story 진행도: 0~20
	lines = earnedScore * 20 / stage_data[level].clear_score;

	if (lines > 20)
		lines = 20;

	// [추가] 블록 착지 때마다 기존 해충 턴을 진행시키고 번짐 처리
	board.spreadPsets();

	// [추가] 스테이지별 확률(10/15/20/25%)로 고정된 작물에 해충 생성
	const int pestRate[4] = { 10, 15, 20, 25 };
	if (rand() % 100 < pestRate[level])
		board.spawnPest();

	// 7. 점수 기반 스테이지 변경
	if (score - stageStartScore >= stage_data[level].clear_score)
	{
		if (level < 3)
		{
			// 클리어한 목표 점수만큼 기준점 이동
			stageStartScore += stage_data[level].clear_score;

			level++;

			// 새 스테이지의 수확 진행도 계산
			lines = (score - stageStartScore) * 20
				/ stage_data[level].clear_score;

			if (lines > 20)
				lines = 20;
		}
		else
		{
			is_win = true;
			story.showFarmField(level, 20);
			return false;
		}
	}

	// [추가] 다음 스테이지 진입 시 새 돌을 빈칸에 생성
	if (oldLevel != level)
	{
		board.spawnStones(2 + level);
		// [스토리] 스테이지 변경 시 새 이야기와 수확 현황 출력
		story.showStory(level);
		story.showFarmField(level, lines);
	}
	else if (oldHarvest != lines / 5)
	{
		// [스토리] 5줄 수확할 때마다 수확 현황 갱신
		story.showFarmField(level, lines);
	}

	// 8. 다음 블록을 현재 블록으로 변경
	curBlock = std::move(nextBlock);
	curBlock->resetPosition();

	// 새로운 다음 블록 생성
	nextBlock = makeNewBlock();

	// 9. 새 블록을 보드에 배치
	if (!board.canPlace(*curBlock) ||
		board.place(*curBlock) != 0)
	{
		is_gameover = 1;
	}

	// 이동이 아닌 착지 및 블록 교체가 발생했음
	return false;
}

void GameManager::redraw()
{
	// 콘솔 시작 위치로 커서 이동
	gotoxy(0, 0);

	// 현재 보드 상태 출력
	board.showBoard();

	// 다음 블록 출력
	show_next_block(*nextBlock);

	// 점수와 스테이지 출력
	show_gamestat();

	// 커서를 화면 바깥쪽으로 이동
	gotoxy(77, 23);
}

int GameManager::init()
{
	// 최초 시작 화면
	show_logo();

	// 게임 재시작 반복
	while (true)
	{
		// 1. 게임 데이터 초기화
		board.initBoard();

		score = 0;
		stageStartScore = 0;
		lines = 0;
		is_gameover = 0;
		is_win = false;  // [스토리] 새 게임에서는 승리 상태 초기화

		// 2. 시작 스테이지 선택
		input_data();

		// [추가] 아래쪽 빈칸에 무작위 돌 배치
		board.spawnStones(2 + level);



		// 3. 첫 블록과 다음 블록 생성
		curBlock = makeNewBlock();
		nextBlock = makeNewBlock();

		// 첫 블록을 보드에 저장
		if (!board.canPlace(*curBlock) ||
			board.place(*curBlock) != 0)
		{
			show_gameover();
			continue;
		}

		// 최초 화면 출력
		redraw();
		// [스토리] 게임 시작 시 선택된 단계 이야기와 수확 현황 출력
		story.showStory(level);
		story.showFarmField(level, lines);

		// 4. 게임 진행
		for (int tick = 1; ; tick++)
		{
			bool changed = false;

			// 키보드 입력 처리
			if (_kbhit())
			{
				int keytemp = _getch();

				// 확장키 확인
				if (keytemp == 0 || keytemp == 224)
				{
					int direction = _getch();

					switch (direction)
					{
					case KEY_UP: // 회전
					{
						if (board.removeBlock(*curBlock) != 0)
						{
							is_gameover = 1;
							break;
						}

						curBlock->rotateCW();

						if (!board.canPlace(*curBlock))
							curBlock->rotateCCW();

						if (board.place(*curBlock) != 0)
							is_gameover = 1;

						changed = true;
						break;
					}

					case KEY_LEFT: // 왼쪽 이동
					{
						if (board.removeBlock(*curBlock) != 0)
						{
							is_gameover = 1;
							break;
						}

						curBlock->moveLeft();

						if (!board.canPlace(*curBlock))
							curBlock->moveRight();

						if (board.place(*curBlock) != 0)
							is_gameover = 1;

						changed = true;
						break;
					}

					case KEY_RIGHT: // 오른쪽 이동
					{
						if (board.removeBlock(*curBlock) != 0)
						{
							is_gameover = 1;
							break;
						}

						curBlock->moveRight();

						if (!board.canPlace(*curBlock))
							curBlock->moveLeft();

						if (board.place(*curBlock) != 0)
							is_gameover = 1;

						changed = true;
						break;
					}

					case KEY_DOWN: // 한 칸 하강
					{
						moveDownOne();
						changed = true;
						break;
					}
					}
				}

				// 스페이스바: 바닥까지 하강
				else if (keytemp == ' ')
				{
					while (!is_gameover && !is_win && moveDownOne())
					{
						// 블록이 착지할 때까지 반복
					}

					changed = true;
				}
			}

			// 게임 오버 확인
			if (is_gameover || is_win)
				break;

			// 5. 자동 하강
			if (tick % stage_data[level].speed == 0)
			{
				moveDownOne();
				changed = true;
			}

			if (is_gameover || is_win)
				break;

			// 6. 화면이 변경되었을 때만 다시 출력
			if (changed)
			{
				redraw();
			}

			Sleep(15);
		}

		// 7. [스토리] 마지막 단계 클리어와 게임 오버를 구분
		if (is_win)
		{
			story.showEnding();
			while (_kbhit()) _getch();  // 대기 중인 입력 비우기
			_getch();                   // 아무 키를 누르면 새 게임으로
			system("cls");
		}
		else
		{
			show_gameover();
		}
	}

	return 0;
}


// 커서를 이동시키는 거임
int GameManager::gotoxy(int x, int y)
{
	// #include windows.h를 통해 표준 입출력, 표준 에러의 handle을 가져올 수 있음
	// handle은 os의 handle table의 값을 가져옴
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	COORD pos;
	pos.Y = y;
	pos.X = x;
	SetConsoleCursorPosition(hConsole, pos);
	return 0;
}

int GameManager::show_logo()
{
	int i, j;
	gotoxy(13, 3);
	printf("┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓");
	Sleep(100);
	gotoxy(13, 4);
	printf("┃◆◆◆  ◆◆◆  ◆◆◆   ◆◆     ◆   ◆◆◆ ┃");
	Sleep(100);
	gotoxy(13, 5);
	printf("┃  ◆    ◆        ◆     ◆ ◆    ◆   ◆     ┃");
	Sleep(100);
	gotoxy(13, 6);
	printf("┃  ◆    ◆◆◆    ◆     ◆◆     ◆     ◆   ┃");
	Sleep(100);
	gotoxy(13, 7);
	printf("┃  ◆    ◆        ◆     ◆ ◆    ◆       ◆ ┃");
	Sleep(100);
	gotoxy(13, 8);
	printf("┃  ◆    ◆◆◆    ◆     ◆  ◆   ◆   ◆◆◆ ┃");
	Sleep(100);
	gotoxy(13, 9);
	printf("┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛");

	gotoxy(28, 20);
	printf("Please Press Any Key~!");

	for (i = 0;i >= 0;i++) {
		if (i % 40 == 0)
		{
			for (j = 0;j < 5;j++)
			{
				gotoxy(18, 14 + j);
				printf("                                                          ");
			}
			CropBlock tempBlock = CropBlock(rand() % 7);
			show_cur_block(tempBlock, 6, 14);
			tempBlock = CropBlock(rand() % 7);
			show_cur_block(tempBlock, 12, 14);
			tempBlock = CropBlock(rand() % 7);
			show_cur_block(tempBlock, 19, 14);
			tempBlock = CropBlock(rand() % 7);
			show_cur_block(tempBlock, 24, 14);
		}
		if (_kbhit())
			break;
		Sleep(30);
	}
	// 키보드로부터 문자를 즉시 입력받는 함수(아무키나 눌렀던 걸 비우는 거구나)
	_getche();
	system("cls");

	return 0;
}

int GameManager::show_cur_block(Block& b, int x, int y)
{
	// 블록 종류에 따른 색상
	SetColor(b.color());

	for (int row = 0; row < Block::SIZE; row++)
	{
		for (int col = 0; col < Block::SIZE; col++)
		{
			if (!b.isFilled(row, col))
				continue;

			// 화면 위에 있는 부분은 출력하지 않음
			if (row + y < 0)
				continue;

			gotoxy(
				(col + x) * 2 + ab_x,
				row + y + ab_y
			);

			printf("%s", b.symbol());
		}
	}

	SetColor(GRAY);
	gotoxy(77, 23);

	return 0;
}

// 오른쪽 위에 다음에 올 블록 표시
int GameManager::show_next_block(Block& b)
{
	int i, j;
	SetColor((level + 1) % 6 + 1);
	for (i = 1;i < 7;i++)
	{
		gotoxy(47, i);
		for (j = 0;j < 6;j++)
		{
			if (i == 1 || i == 6 || j == 0 || j == 5)
			{
				printf("■");
			}
			else {
				printf("  ");
			}
		}
	}
	// 15->20
	show_cur_block(b, 22, 1);
	return 0;
}

int GameManager::show_gameover()
{
	SetColor(RED);
	gotoxy(15, 8);
	printf("┏━━━━━━━━━━━━━━━━━━━━━━━━━━┓");
	gotoxy(15, 9);
	printf("┃**************************┃");
	gotoxy(15, 10);
	printf("┃*        GAME OVER       *┃");
	gotoxy(15, 11);
	printf("┃**************************┃");
	gotoxy(15, 12);
	printf("┗━━━━━━━━━━━━━━━━━━━━━━━━━━┛");
	fflush(stdin);
	Sleep(1000);

	_getche();
	system("cls");

	return 0;
}

int GameManager::show_gamestat()
{
	static int printed_text = 0;
	SetColor(GRAY);
	if (printed_text == 0)
	{
		gotoxy(47, 7);
		printf("STAGE");

		gotoxy(47, 9);
		printf("SCORE");

		gotoxy(47, 12);
		printf("GOAL");

	}
	gotoxy(47, 8);
	printf("%10d", level + 1);
	gotoxy(47, 10);
	printf("%10d", score);
	gotoxy(47, 13);
	int goal = stage_data[level].clear_score
		- (score - stageStartScore);

	if (goal < 0)
		goal = 0;

	printf("%10d", goal);
	return 0;
}

int GameManager::input_data()
{
	int i = 0;
	SetColor(GRAY);
	gotoxy(10, 7);
	printf("┏━━━━━━━━━<GAME KEY>━━━━━━━━━┓");
	Sleep(10);
	gotoxy(10, 8);
	printf("┃ UP   : Rotate Block        ┃");
	Sleep(10);
	gotoxy(10, 9);
	printf("┃ DOWN : Move One-Step Down  ┃");
	Sleep(10);
	gotoxy(10, 10);
	printf("┃ SPACE: Move Bottom Down    ┃");
	Sleep(10);
	gotoxy(10, 11);
	printf("┃ LEFT : Move Left           ┃");
	Sleep(10);
	gotoxy(10, 12);
	printf("┃ RIGHT: Move Right          ┃");
	Sleep(10);
	gotoxy(10, 13);
	printf("┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛");


	// [스토리] 조작법과 함께 농부의 시작 이야기 출력
	story.showIntro();

	while (i < 1 || i>4)
	{
		gotoxy(10, 3);
		printf("Select Start level[1-4]:       \b\b\b\b\b\b\b");
		scanf_s("%d", &i);
	}


	level = i - 1;
	system("cls");
	return 0;
}


void GameManager::SetColor(int color)
{
	static HANDLE std_output_handle = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(std_output_handle, color);
}
