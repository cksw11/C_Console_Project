#include <iostream>
#include <string>
#include <chrono>
#include <random>
#include <utility>
#include <conio.h>
#include <windows.h>
#include "game.h" 

using namespace std;

// 게임 설정: 제한 시간 10초, 스페이스바(VK_SPACE) 입력 감지
const int GAME_DURATION_SECONDS = 10;
const int TARGET_KEY = VK_SPACE;

// --- 콘솔 UI 제어 함수 ---

void clearScreen_game() {
    system("cls");
}

// 커서 위치 이동 (화면 깜빡임 방지용)
void gotoxy(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// 콘솔 커서 숨기기
void hideCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), { 0, 0 });
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

// 콘솔 커서 표시
void showCursor() {
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = true;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

// 그래픽 및 결과 출력
// 운동 애니메이션: 점수의 홀/짝 여부에 따라 팔 모양을 교차 출력
void drawLiftingAnimation(int score) {
    cout << "========================================" << endl;
    if (score % 2 == 0) {
        cout << "            |||                       \n";
        cout << "          ( o_o )                     \n";
        cout << "        //  |||  \\\\                   \n";
        cout << "            |||                       \n";
        cout << "           /   \\                      \n";
        cout << "          /     \\                     \n";
    }
    else {
        cout << "        \\\\  |||  //                   \n";
        cout << "          ( o_o )                     \n";
        cout << "            |||                       \n";
        cout << "            |||                       \n";
        cout << "           /   \\                      \n";
        cout << "          /     \\                     \n";
    }
    cout << "========================================" << endl;
}

// 최종 등급별 결과 이미지 출력
void displayResultArt(const string& title) {
    if (title == "약골") {
        cout << "            |||                       \n";
        cout << "          ( >_< )  <-- 힘들어..       \n";
        cout << "        //  |||  \\\\                   \n";
        cout << "            |||                       \n";
        cout << "           /   \\                      \n";
        cout << "          /     \\                     \n";
    }
    else if (title == "일반인") {
        cout << "            |||                       \n";
        cout << "          ( o_o )  <-- 이 정도쯤이야 \n";
        cout << "        //  |||  \\\\                   \n";
        cout << "            |||                       \n";
        cout << "           /   \\                      \n";
        cout << "          /     \\                     \n";
    }
    else if (title == "근육맨") {
        cout << "        \\\\  |||  //                   \n";
        cout << "          ( O_O )  <-- 가볍군!        \n";
        cout << "         [--|||--]                    \n";
        cout << "            |||                       \n";
        cout << "           /   \\                      \n";
        cout << "          /     \\                     \n";
    }
}

// 점수에 따른 등급 결정 및 랜덤 보정치 적용
pair<string, int> getResult(int finalScore) {
    string title;
    if (finalScore < 65) title = "약골";
    else if (finalScore < 85) title = "일반인";
    else title = "근육맨";

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> distrib(-10, 5);
    int modifiedScore = finalScore + distrib(gen);
    if (modifiedScore < 0) modifiedScore = 0;

    return { title, modifiedScore };
}

// 게임 흐름 제어 
// 게임 시작 전 3초 카운트다운
void runCountdown() {
    clearScreen_game();
    cout << "게임을 시작합니다!" << endl << endl;
    for (int i = 3; i > 0; --i) {
        cout << i << "..." << endl;
        Sleep(1000);
    }
    clearScreen_game();
    cout << " 시작! " << endl;
    Sleep(500);
}

// 메인 게임 루프: 실시간 입력 감지 및 점수 계산
int runGameLoop() {
    int score = 0;
    auto startTime = chrono::steady_clock::now();
    hideCursor();

    // 키를 꾹 누르고 있는 현상을 방지하기 위한 상태 플래그
    bool keyWasPressed = false;

    while (true) {
        auto currentTime = chrono::steady_clock::now();
        auto elapsedTime = chrono::duration_cast<chrono::seconds>(currentTime - startTime).count();

        // 제한 시간 종료 체크
        if (elapsedTime >= GAME_DURATION_SECONDS) {
            break;
        }

        // 비동기 키 입력을 통한 스페이스바 눌림 순간(Rising Edge) 감지
        bool keyIsPressed = GetAsyncKeyState(TARGET_KEY) & 0x8000;

        if (keyIsPressed && !keyWasPressed) {
            score++;
        }
        keyWasPressed = keyIsPressed;

        // 화면 갱신: 커서를 0,0으로 옮겨 깜빡임 없이 애니메이션 출력
        gotoxy(0, 0);
        drawLiftingAnimation(score);

        long long remainingTime = GAME_DURATION_SECONDS - elapsedTime;
        cout << "\n남은 시간: " << remainingTime << "초 | 현재 점수: " << score << "        " << endl;

        Sleep(16); // 약 60 FPS 유지
    }
    return score;
}

// 결과 화면 출력 및 시작 화면 복귀 대기
void showEndScreen(int finalScore) {
    showCursor();
    clearScreen_game();

    auto result = getResult(finalScore);
    string finalTitle = result.first;

    cout << "========================================" << endl;
    cout << "               게임을 종료합니다 " << endl;
    cout << "========================================" << endl;
    cout << endl;
    cout << "당신은... [ " << finalTitle << " ] 입니다!" << endl;
    cout << endl;

    displayResultArt(finalTitle);

    cout << endl;
    cout << "점수: " << finalScore << "점" << endl;
    cout << endl;
    cout << "아무 키나 누르면 시작 화면으로 돌아갑니다...";

    // 입력 버퍼 비우기  
    while (_kbhit()) {
        _getch();
    }

    // 스페이스바 이외의 키가 눌릴 때까지 대기
    while (1) {
        int flag = _getch();
        if (flag == 32) // Space
            continue;
        else return;
    }
}

// 미니게임 시작 함수
int startGame() {
    runCountdown();

    int finalScore = runGameLoop();
    showEndScreen(finalScore);
    return finalScore;
}