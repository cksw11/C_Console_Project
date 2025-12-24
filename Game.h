#ifndef GAME_H
#define GAME_H

#include <string>

// workupgame.cpp에 정의된 운동 미니게임을 호출하기 위한 외부 함수 선언
int startGame();

class Game {
public:
    // 전체 게임 프로그램 실행 제어
    void run();

private:
    // 메인 메뉴 UI 출력
    void showMainMenu();

    // 플레이어 행동 선택 및 게임 데이터 관리 루프
    void startGameLoop();

    // 올림피아 전체 프로세스(1부, 2부) 통합 관리
    bool playOlympiaMinigame();

    // 1부: 타이밍 기반 개인 포징 심사 단계 실행
    bool runPoseStage(const std::string& poseName, const std::string& poseArt);

    // 2부: 커맨드 암기 및 순발력 테스트(QTE) 심사 실행
    bool playQTEGame();

    // ===================================================
};

#endif