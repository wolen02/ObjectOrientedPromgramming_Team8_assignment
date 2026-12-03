#include "GameManager.h"
#include<iostream>
#include <windows.h>
// 콘솔에서 키보드가 눌린 상태인지 확인하는 _kbhit()함수 포함하는 헤더
#include<conio.h>
#include"CropBlock.h"
#include <cstdlib>
#include <ctime>
#include <utility>
#include <cstdio>
#include <cstring>

#define EXT_KEY			0xffffffe0	//확장키 인식값 
#define KEY_LEFT		0x4b
#define KEY_RIGHT		0x4d
#define KEY_UP			0x48
#define KEY_DOWN		0x50
using namespace std;

<<<<<<< HEAD
// [커서 숨김] 화면을 다시 그릴 때 콘솔 커서가 깜빡이지 않도록 숨긴다. (입력받을 때만 보이게)
static void setCursorVisible(bool visible)
{
	HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO ci;
	if (GetConsoleCursorInfo(h, &ci))
	{
		ci.bVisible = visible ? TRUE : FALSE;
		SetConsoleCursorInfo(h, &ci);
	}
}

// [입력 예외처리] 한 줄 문자열이 1~4 숫자 하나뿐이면 그 값을, 아니면 0을 돌려준다.
// 예) "3" -> 3, " 2 " -> 2, "a" / "12" / "3a" / "" -> 0
static int parseLevel(const char* line)
{
	char* end = nullptr;
	long v = strtol(line, &end, 10);
	if (end == line) return 0;                 // 숫자로 시작하지 않음
	while (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n') ++end;
	if (*end != '\0') return 0;               // 숫자 뒤에 다른 글자가 붙음
	if (v < 1 || v > 4) return 0;              // 범위 밖
	return (int)v;
}

=======
>>>>>>> 9aeeeb0dd51a526a82c610f789382b6c742e4e42
GameManager::GameManager()
	: score(0), level(0), is_gameover(0), lines(0), ab_x(5), ab_y(1)
{
	// 난수 설정
	srand((unsigned)time(NULL));

<<<<<<< HEAD
	// [커서 숨김] 게임 내내 커서를 숨긴다 (단계 선택 입력 때만 잠깐 보임)
	setCursorVisible(false);

=======
>>>>>>> 9aeeeb0dd51a526a82c610f789382b6c742e4e42
	// [디자인만] 팀원이 정의한 작물/계절 전용 색상 팔레트.
	// 게임 규칙과 점수 계산에는 영향을 주지 않는다.
	{
		HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
		CONSOLE_SCREEN_BUFFER_INFOEX info{};
		info.cbSize = sizeof(info);
		if (GetConsoleScreenBufferInfoEx(h, &info)) {
			info.ColorTable[5] = RGB(255, 140, 0);     // 당근: 주황
			info.ColorTable[13] = RGB(255, 170, 200);  // 봄: 분홍
			info.ColorTable[1] = RGB(170, 95, 40);    // 가을: 갈색
			info.srWindow.Right++;
			info.srWindow.Bottom++;
			SetConsoleScreenBufferInfoEx(h, &info);
		}
	}

	// Board는 멤버 생성 시 자동 초기화됨 (unique_ptr 때문에 대입 불가)

	// Stage 정보 저장.
	stage_data[0] = { 40, 20, 10 };
	stage_data[1] = { 38, 18, 50 };
	stage_data[2] = { 35, 18, 100 };
	stage_data[3] = { 30, 17, 200 };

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

	// [작물 기록] 이번에 착지한 작물 종류만 누적 (이동 중에는 세지 않음)
	const int shapeIndex = curBlock->getShape();
	if (shapeIndex >= 0 && shapeIndex < 7)
		++planted[shapeIndex];

	// 6. 현재 블록은 착지했으므로 고정된 상태
	// 완성된 줄 삭제
	// [스토리] 착지 직전 진행도를 저장해 실제 변경 시에만 화면 갱신
	int oldLevel = level;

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
			board.showBoard(level);
			boardDrawn = true;
		}

		SetColor(BLUE);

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

	// [점수 수정] 해충이 있는 줄도 수확 점수를 지급하되, 오염 패널티 50%를 적용한다.
	// 3·4단계에서 해충이 번진 줄을 지워도 점수가 0으로 고정되는 문제를 방지.
	const int pestLines = board.pestLineCleared();
	for (int k = 0; k < cleared; ++k)
	{
		int points = 100 + level * 10 + rand() % 10;
		if (k < pestLines)
			points /= 2;
		score += points;
	}
	// 현재 스테이지에서 획득한 점수
	int earnedScore = score - stageStartScore;

	// Story 진행도: 0~20
	lines = earnedScore * 20 / stage_data[level].clear_score;

	if (lines > 20)
		lines = 20;

	// [스테이지별 장애물] 3·4단계에서만 해충이 생성되고 번진다.
	// 1단계: 작물만 / 2단계: 돌만 / 3단계: 해충만 / 4단계: 돌+해충
	int spread = 0;        // [아버지 한마디] 이번에 번진 해충 수
	bool newPest = false;  // [아버지 한마디] 이번에 새 해충이 생겼는지
	if (level == 2 || level == 3)
	{
		spread = board.spreadPsets();

		// 기존 3·4단계 해충 생성 확률(20% / 25%)은 유지
		const int pestRate[4] = { 0, 0, 20, 25 };
		if (rand() % 100 < pestRate[level])
			newPest = board.spawnPest();
	}

	// [아버지 한마디] 이번 착지에서 일어난 일 중 가장 중요한 것 하나만 말한다
	if (pestLines > 0)        story.showFatherTalk(FatherEvent::PestLine, level);
	else if (cleared >= 3)    story.showFatherTalk(FatherEvent::BigHarvest, level);
	else if (cleared > 0)     story.showFatherTalk(FatherEvent::Harvest, level);
	else if (spread > 0)      story.showFatherTalk(FatherEvent::PestSpread, level);
	else if (newPest)         story.showFatherTalk(FatherEvent::PestAppear, level);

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
			return false;
		}
	}

	// [추가] 다음 스테이지 진입 시 새 돌을 빈칸에 생성
	if (oldLevel != level)
	{
		// [스토리] 이전 단계 클리어 장면 -> 새 단계 시작 장면.
		// 기존 레벨 판정, 점수, 돌 생성 순서는 그대로 유지.
		story.playStageClear(oldLevel);
		story.playStageStart(level);
		system("cls");

		// [스테이지 전환] 이전 단계의 작물, 돌, 해충을 모두 초기화
		// 점수(score), 단계(level), 다음 블록(nextBlock)은 유지
		board.initBoard();
		// 돌은 2단계(봄)와 4단계(가을)에만 생성
		if (level == 1 || level == 3)
			board.spawnStones(2 + level);
		// [스토리] 스테이지 변경 시 새 이야기 출력
		story.showStory(level);
		// [아버지 한마디] 새 계절 대사
		story.showFatherTalk(FatherEvent::NextSeason, level);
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
	// [커서 숨김] 컷신/화면 크기 변경 뒤에도 커서가 다시 보이지 않게 매번 확인
	setCursorVisible(false);

	// 콘솔 시작 위치로 커서 이동
	gotoxy(0, 0);

	// 현재 보드 상태 출력
	board.showBoard(level);

	// 다음 블록 출력
	show_next_block(*nextBlock);

	// 점수와 스테이지 출력
	show_gamestat();

	// [작물 기록] 작물 종류별 착지 횟수 표시
	show_planted();

	// 커서를 화면 바깥쪽으로 이동
	gotoxy(77, 23);
}

int GameManager::init()
{
	// 최초 시작 화면
	show_logo();

	// [스토리] 게임 시작 프롤로그. 기존 게임 로직은 변경하지 않음.
	story.playOpening();
	system("cls");

	// 게임 재시작 반복
	while (true)
	{
		// 1. 게임 데이터 초기화
		board.initBoard();

		score = 0;
		for (int k = 0; k < 7; ++k) planted[k] = 0;  // 새 게임에서만 초기화
		stageStartScore = 0;
		lines = 0;
		is_gameover = 0;
		is_win = false;  // [스토리] 새 게임에서는 승리 상태 초기화

		// 2. 시작 스테이지 선택
		input_data();

		// [스토리] 선택한 스테이지의 시작 컷신.
		story.playStageStart(level);
		system("cls");

		// 직접 2·4단계로 시작하는 경우에만 돌 배치
		if (level == 1 || level == 3)
			board.spawnStones(2 + level);



		// 3. 첫 블록과 다음 블록 생성
		curBlock = makeNewBlock();
		nextBlock = makeNewBlock();

		// 첫 블록을 보드에 저장
		if (!board.canPlace(*curBlock) ||
			board.place(*curBlock) != 0)
		{
			// [스토리] 첫 블록도 배치할 수 없다면 해당 단계 게임오버 컷신.
			story.playGameOver(level);
			system("cls");
			continue;
		}

		// 최초 화면 출력
		redraw();
		// [스토리] 게임 시작 시 선택된 단계 이야기 출력
		story.showStory(level);
		// [아버지 한마디] 시작 대사
		story.showFatherTalk(FatherEvent::Start, level);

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
			// [스토리] showEnding()은 각 페이지에서 이미 키 입력을 기다림.
			story.showEnding();
			system("cls");
		}
		else
		{
			// [스토리] 단계별 게임오버 컷신이 기존 GAME OVER 화면을 대체.
			story.playGameOver(level);
			system("cls");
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
	// [로고 ASCII] ◆ ┏ ┃ 같은 특수문자는 Windows 터미널에서 폭이 달라 상자가 깨져서 영어/기호만 사용
	SetColor(DARK_YELLOW);
	gotoxy(6, 3);
	printf("+----------------------------------------------------------------+");
	Sleep(100);
	gotoxy(6, 4);
	SetColor(DARK_YELLOW); printf("| ");
	SetColor(YELLOW);      printf("##### ##### ##### ####  #####  ####");
	printf("    ");
	SetColor(GREEN);       printf("#####  ###  ####  #   #");
	SetColor(DARK_YELLOW); printf(" |");
	Sleep(100);
	gotoxy(6, 5);
	SetColor(DARK_YELLOW); printf("| ");
	SetColor(YELLOW);      printf("  #   #       #   #   #   #   #    ");
	printf("    ");
	SetColor(GREEN);       printf("#     #   # #   # ## ##");
	SetColor(DARK_YELLOW); printf(" |");
	Sleep(100);
	gotoxy(6, 6);
	SetColor(DARK_YELLOW); printf("| ");
	SetColor(YELLOW);      printf("  #   ####    #   ####    #    ### ");
	printf("    ");
	SetColor(GREEN);       printf("####  ##### ####  # # #");
	SetColor(DARK_YELLOW); printf(" |");
	Sleep(100);
	gotoxy(6, 7);
	SetColor(DARK_YELLOW); printf("| ");
	SetColor(YELLOW);      printf("  #   #       #   #  #    #       #");
	printf("    ");
	SetColor(GREEN);       printf("#     #   # #  #  #   #");
	SetColor(DARK_YELLOW); printf(" |");
	Sleep(100);
	gotoxy(6, 8);
	SetColor(DARK_YELLOW); printf("| ");
	SetColor(YELLOW);      printf("  #   #####   #   #   # ##### #### ");
	printf("    ");
	SetColor(GREEN);       printf("#     #   # #   # #   #");
	SetColor(DARK_YELLOW); printf(" |");
	Sleep(100);
	gotoxy(6, 9);
	printf("+----------------------------------------------------------------+");
	SetColor(GRAY);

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
	// [디자인만] 다음 작물 미리보기 테두리를 현재 계절 색상으로 표시
	SetColor(GREEN);
	gotoxy(47, 0);
	printf("[ 다음 작물 ]");

	static const int boxColor[4] = { WHITE, VOILET, DARK_SKY_BLUE, DARK_BLUE };
	SetColor(boxColor[level]);
	for (int i = 1; i < 7; ++i)
	{
		gotoxy(47, i);
		for (int j = 0; j < 6; ++j)
		{
			if (i == 1 || i == 6 || j == 0 || j == 5)
				printf("■");
			else
				printf("  ");
		}
	}
	show_cur_block(b, 22, 1);
	return 0;
}

int GameManager::show_gameover()
{
	SetColor(RED);
	gotoxy(15, 8);
	printf("+--------------------------+");
	gotoxy(15, 9);
	printf("|**************************|");
	gotoxy(15, 10);
	printf("|*        GAME OVER       *|");
	gotoxy(15, 11);
	printf("|**************************|");
	gotoxy(15, 12);
	printf("+--------------------------+");
	fflush(stdin);
	Sleep(1000);

	_getche();
	system("cls");

	return 0;
}

int GameManager::show_gamestat()
{
	// [팀원 레이아웃] 스테이지 정보의 위치·라벨만 변경한다.
	// [계절 수정] 스테이지 1~4 = 겨울, 봄, 여름, 가을
	static const char* season[4] = { "겨울", "봄", "여름", "가을" };

	SetColor(GREEN);
	gotoxy(47, 8);
	printf("계절          ");
	SetColor(WHITE);
	gotoxy(47, 9);
	printf("  %d단계 %-6s   ", level + 1, season[level]);

	SetColor(YELLOW);
	gotoxy(47, 11);
	printf("수확한 돈      ");
	SetColor(WHITE);
	gotoxy(47, 12);
	printf("%8d원    ", score);

	// 기존 점수제: 해당 스테이지에서 획득한 점수만 목표에서 차감한다.
	int goal = stage_data[level].clear_score - (score - stageStartScore);
	if (goal < 0)
		goal = 0;

	SetColor(DARK_YELLOW);
	gotoxy(47, 14);
	printf("목표까지      ");
	SetColor(WHITE);
	gotoxy(47, 15);
	printf("%8d원    ", goal);

	SetColor(GRAY);
	return 0;
}

// [팀원 레이아웃] 게임판 오른쪽 아래 두 열에 7종 작물의 착지 누적 개수를 출력한다.
// 기존 Story의 농작물 수확 현황 패널은 다시 출력하지 않는다.
void GameManager::show_planted()
{
	SetColor(YELLOW);
	gotoxy(62, 14);
	printf("==== 우리 밭 작물 기록 ====");   // [화면 폭] 100칸 안에 들어오게 짧게

	for (int k = 0; k < 7; ++k)
	{
		CropBlock crop(k);
		const int x = 62 + (k % 2) * 17;   // [화면 폭] 64/84 -> 62/79 (오른쪽 끝이 95칸 안쪽)
		const int y = 16 + k / 2;

		gotoxy(x, y);
		SetColor(crop.color());
		printf("■ ");
		SetColor(GRAY);
		printf("%-6s %3d개", crop.name().c_str(), planted[k]);   // [화면 폭] 뒤 공백 제거
	}
	SetColor(GRAY);
}

int GameManager::input_data()
{
	int i = 0;
	SetColor(GRAY);
	gotoxy(10, 7);
	printf("+---------<GAME KEY>---------+");
	Sleep(10);
	gotoxy(10, 8);
	printf("| UP   : Rotate Block        |");
	Sleep(10);
	gotoxy(10, 9);
	printf("| DOWN : Move One-Step Down  |");
	Sleep(10);
	gotoxy(10, 10);
	printf("| SPACE: Move Bottom Down    |");
	Sleep(10);
	gotoxy(10, 11);
	printf("| LEFT : Move Left           |");
	Sleep(10);
	gotoxy(10, 12);
	printf("| RIGHT: Move Right          |");
	Sleep(10);
	gotoxy(10, 13);
	printf("+----------------------------+");


	// [스토리] 조작법과 함께 농부의 시작 이야기 출력
	story.showIntro();
	// [밭 도감] 게임 시작 전에 기호 설명 (조작키 상자 아래)
	story.showLegend(10, 16);

	// [입력 예외처리] 글자, 빈 입력, 범위 밖 숫자를 넣으면 경고를 띄우고 다시 입력받는다.
	// (기존 scanf_s 는 글자를 넣으면 입력이 버퍼에 남아 무한 반복되었음)
	setCursorVisible(true);   // [커서 숨김] 입력하는 동안만 커서 표시
	while (i < 1 || i > 4)
	{
		gotoxy(10, 3);
<<<<<<< HEAD
		printf("Select Start level[1-4]: %-30s", "");   // 이전에 입력한 글자 지우기
		gotoxy(35, 3);

		char line[64];
		if (fgets(line, sizeof(line), stdin) == nullptr)
		{
			clearerr(stdin);   // Ctrl+Z 등으로 입력이 끝난 경우
			continue;
		}
		// 64칸보다 길게 입력하면 남은 글자를 버린다
		if (strchr(line, '\n') == nullptr)
		{
			int c;
			while ((c = getchar()) != '\n' && c != EOF) {}
		}

		i = parseLevel(line);
		if (i == 0)
		{
			SetColor(RED);
			gotoxy(10, 5);
			printf("1~4 사이의 숫자만 입력하세요!");
			SetColor(GRAY);
		}
=======
		printf("Select Start level[1-4]:       \b\b\b\b\b\b\b");
		scanf_s("%d", &i);
>>>>>>> 9aeeeb0dd51a526a82c610f789382b6c742e4e42
	}
	setCursorVisible(false);


	level = i - 1;
	system("cls");
	return 0;
}


void GameManager::SetColor(int color)
{
	static HANDLE std_output_handle = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleTextAttribute(std_output_handle, color);
}
