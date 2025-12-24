#include "Player.h"
#include <iostream>
#include <conio.h>  
#include "game.h" 
#include "UI.h"
#include <cstdlib> 
#include "Utils.h"

// 생성자 : 플레이어 이름 및 초기 능력치 세팅
Player::Player(std::string name) : name(name) {
    health = 100;
    muscleMass = 10;
    strength_3x = 500;
    fatigue = 0;
    stress = 10;
    bodyFat = 1;
    money = 50000;
    title = "약골";
    hasBelt = false;
    hasWraps = false;
    hasCreatine = false;
    hasEnergyDrink = false;
}

// 플레이어 상태 정보 반환 함수들
int Player::getMuscleMass() const { return muscleMass; }
int Player::getBodyFat() const { return bodyFat; }
int Player::getFatigue() const { return fatigue; }
int Player::getStress() const { return stress; }
int Player::getStrength3x() const { return strength_3x; }
bool Player::isDead() const { return health <= 0 || muscleMass <= 0; }

// 근육량에 따른 캐릭터 등급 갱신
void Player::updateTitle() {
    if (muscleMass <= 5) title = "약골";
    else if (muscleMass >= 50 && muscleMass < 95) title = "평범";
    else if (muscleMass >= 95) title = "헬창(알파메일)";
}

// 현재 등급에 맞는 캐릭터 외형 출력
void Player::displayCharacterArt() const {
    std::cout << "======================================================\n";
    if (title == "약골") {
        std::cout << "          |||           \n";
        std::cout << "        ( o_o )           \n";
        std::cout << "      // ||| \\\\         \n";
        std::cout << "          |||           \n";
        std::cout << "         /   \\          \n";
        std::cout << "        /     \\         \n";
    }
    else if (title == "평범") {
        std::cout << "          ||             \n";
        std::cout << "        ( O_O )           \n";
        std::cout << "     //|  ||  |\\\\          \n";
        std::cout << "        ||  ||             \n";
        std::cout << "        //  \\\\           \n";
        std::cout << "       //    \\\\          \n";
    }
    else { // 헬창
        std::cout << "           |               \n";
        std::cout << "        <( O_o )>          \n";
        std::cout << "       /| \\__/ |\\         \n";
        std::cout << "          |  |             \n";
        std::cout << "         /____\\           \n";
        std::cout << "        /      \\          \n";
    }
    std::cout << "======================================================\n";
}

// 플레이어의 주요 능력치 수치 출력
void Player::displayStats() const {
    std::cout << "-----------[" << title << "] " << name << "-----------" << std::endl;
    std::cout << "체력      : " << health << std::endl;
    std::cout << "근육량    : " << muscleMass << std::endl;
    std::cout << "3대 중량  : " << strength_3x << " kg" << std::endl;
    std::cout << "피로도    : " << fatigue << std::endl;
    std::cout << "스트레스  : " << stress << std::endl;
    std::cout << "체지방률  : " << bodyFat << " %" << std::endl;
    std::cout << "소지금    : " << money << " 원" << std::endl;
    std::cout << "------------------------------------" << std::endl;
}

// 음식 아이템 사용 및 스탯 변화 적용
void Player::eat(const Food& food) {
    clearScreen();
    std::cout << "\n\n";
    std::cout << "        냠냠쩝쩝.... 마시쪙!\n";
    std::cout << "    ==========================\n";
    std::cout << "          /)/)               \n";
    std::cout << "         ( . .) Zzz...        \n";
    std::cout << "         (   >o              \n";
    std::cout << "    ==========================\n\n";
    waitForKeypress();

    std::cout << food.name << "을(를) 먹습니다.\n";
    health += food.healthChange;
    muscleMass += food.muscleGain;
    stress += food.stressChange;
    bodyFat += food.bodyFatGain;
    fatigue += food.fatigueChange;

    if (stress < 0) stress = 0;
    if (fatigue < 0) fatigue = 0;
    if (bodyFat < 0) bodyFat = 0;
}

// 운동 수행 및 미니게임 보너스/페널티 처리
void Player::train(const Workout& workout) {
    if (fatigue > 80) {
        std::cout << "너무 피곤해서 운동을 할 수 없습니다... 부상 위험이 높습니다.\n";
        std::cout << std::endl << "돌아가려면 스페이스바 아니면 나머지 키입력" << std::endl;
        int ch = _getch();
        if (ch == ' ')
            return;
        health -= 10; stress += 10;
    }

    std::cout << workout.name << "을(를) 합니다!\n";

    std::cout << "\n운동을 더 효율적으로 하기 위해 미니게임을 진행하시겠습니까?\n";
    std::cout << "  [1] 미니게임 시작 (성공 시 보너스 획득!)" << std::endl;
    std::cout << "  [2] 그냥 하기 (기본 효과만 적용)" << std::endl;

    int choice = 0;
    while (_kbhit()) { _getch(); }
    while (choice != '1' && choice != '2') {
        choice = _getch();
    }

    int finalStrengthGain = workout.strengthGain;
    int finalMuscleGain = workout.muscleGain;

    if (choice == '1') {
        int gameScore = startGame();
        if (gameScore >= 85) {
            std::cout << "\n완벽한 자세입니다! 운동 효과가 극대화됩니다!\n";
            finalStrengthGain += 5;
            finalMuscleGain += 2;
        }
        else if (gameScore >= 65) {
            std::cout << "\n성공적으로 운동을 마쳤습니다! 추가 운동 효과를 얻습니다.\n";
            finalStrengthGain += 3;
            finalMuscleGain += 1;
        }
        else {
            std::cout << "\n자세가 불안정합니다... 운동 효과가 감소합니다.\n";
            finalStrengthGain /= 2;
            finalMuscleGain = 0;
        }
    }
    else {
        std::cout << "\n기본 자세로 운동을 진행합니다.\n";
    }

    if (hasCreatine) finalStrengthGain += 2;
    if (hasEnergyDrink) fatigue -= 10;

    std::cout << "\n[운동 결과]" << std::endl;
    std::cout << "근육량    : +" << finalMuscleGain << std::endl;
    std::cout << "3대 중량  : +" << finalStrengthGain << std::endl;

    health += workout.healthChange;
    muscleMass += finalMuscleGain;
    fatigue += workout.fatigueGain;
    strength_3x += finalStrengthGain;

    if (fatigue > 100) fatigue = 100;
}

// 휴식 활동을 통한 체력 회복 및 수치 감소
void Player::rest(const RestActivity& activity) {
    std::cout << activity.name << " 활동을 합니다.\n";
    health += activity.healthChange;
    fatigue += activity.fatigueChange;
    stress += activity.stressChange;

    if (fatigue < 0) fatigue = 0;
    if (stress < 0) stress = 0;
    if (health > 100) health = 100;
}

// 아르바이트 수행 및 확률적 이벤트 발생 로직
void Player::work(const Job& job) {
    clearScreen();
    std::cout << "\n\n";
    std::cout << "        오늘도 열심히 돈을 벌자... \n";
    std::cout << "    ================================\n";
    std::cout << "        \\( o_o )/   \\( o_o )/       \n";
    std::cout << "          ( | | )     ( | | )         \n";
    std::cout << "          /   \\       /   \\         \n";
    std::cout << "    ================================\n\n";
    waitForKeypress();
    std::cout << job.name << " 알바를 합니다!\n";

    int eventRoll = rand() % 100;
    int finalMoneyGain = job.moneyGain;
    bool eventOccurred = true;

    if (job.name == "서빙") {
        if (eventRoll < 15) {
            std::cout << "\n\n";
            std::cout << "    손님이 팁을 주셨다! 기분 최고!\n";
            std::cout << "    ================================\n";
            std::cout << "           \\(^_^)/                 \n";
            std::cout << "            ( | | )                  \n";
            std::cout << "            /   \\                  \n";
            std::cout << "     [ ? ]-->-(^_^ )                \n";
            std::cout << "    ================================\n\n";
            finalMoneyGain *= 2;
            std::cout << "손님이 친절하다며 팁을 줬다! (수입 2배)\n";
        }
        else if (eventRoll < 30) {
            std::cout << "\n\n";
            std::cout << "    으악! 손이 미끄러져 접시를 엎질렀다...\n";
            std::cout << "    ================================\n";
            std::cout << "          /)/)       와장창!        \n";
            std::cout << "         (o_O; )  !!              \n";
            std::cout << "         (   >--o                  \n";
            std::cout << "          `--'                     \n";
            std::cout << "    ================================\n\n";
            finalMoneyGain /= 2;
            stress += 15;
            std::cout << "으악! 접시를 엎질렀다... (수입 절반, 스트레스 증가)\n";
        }
        else {
            eventOccurred = false;
        }
    }
    else if (job.name == "편의점알바") {
        if (eventRoll < 10) {
            std::cout << "\n\n";
            std::cout << "    손님이 내 번호를 물어봤다! 자신감 UP!\n";
            std::cout << "    ================================\n";
            std::cout << "          (*'▽'*)  ♥♡♥♡           \n";
            std::cout << "          ( >   )⊃ ----           \n";
            std::cout << "           `--'   [폰]            \n";
            std::cout << "                                 \n";
            std::cout << "    ================================\n\n";
            fatigue = 0;
            health += 20;
            std::cout << "손님이 번호를 물어봤다. 자신감이 생겨 피로가 싹 가신다! (피로도 초기화, 체력 회복)\n";
        }
        else if (eventRoll < 25) {
            std::cout << "\n\n";
            std::cout << "    \"내가 누군지 알아!?\" 말도 안되는 진상이다...\n";
            std::cout << "    ================================\n";
            std::cout << "          (＃｀皿´)      (땀;; o_o) \n";
            std::cout << "           < )      )       ( | | )   \n";
            std::cout << "           / \\      / \\     /   \\   \n";
            std::cout << "          [진상]          [나]      \n";
            std::cout << "    ================================\n\n";
            stress += 30;
            std::cout << "말도 안되는 트집을 잡는 진상 손님을 만났다... (스트레스 대폭 증가)\n";
        }
        else {
            eventOccurred = false;
        }
    }
    else if (job.name == "상하차") {
        if (eventRoll < 20) {
            std::cout << "\n\n";
            std::cout << "    달달한 야간 수당! 피곤하지만 참을 수 있다.\n";
            std::cout << "    ================================\n";
            std::cout << "       * .* *.                  \n";
            std::cout << "      * (月)  * ?? UP!         \n";
            std::cout << "       * '*'  * .                 \n";
            std::cout << "      \\( o_o)/                    \n";
            std::cout << "    ================================\n\n";
            finalMoneyGain *= 2;
            std::cout << "야간 근무 수당으로 급여가 2배! (수입 2배)\n";
        }
        else if (eventRoll < 35) {
            std::cout << "\n\n";
            std::cout << "    무리하게 짐을 들다가 허리를 삐끗했다...윽\n";
            std::cout << "    ================================\n";
            std::cout << "          ( > x < )  ?            \n";
            std::cout << "         / | | \\--o                \n";
            std::cout << "           /   \\                  \n";
            std::cout << "          [상자]                  \n";
            std::cout << "    ================================\n\n";
            health -= 10;
            std::cout << "무리하게 짐을 옮기다 근육통이 왔다... (체력 감소)\n";
        }
        else {
            eventOccurred = false;
        }
    }
    else {
        eventOccurred = false;
    }

    if (!eventOccurred) {
        std::cout << "\n\n";
        std::cout << "    특별한 일 없이 무사히 알바를 마쳤다.\n";
        std::cout << "    ================================\n";
        std::cout << "          (￣^￣)?  (땀뻘뻘)      \n";
        std::cout << "          ( | | )                   \n";
        std::cout << "          /   \\                   \n";
        std::cout << "                                 \n";
        std::cout << "    ================================\n\n";
        std::cout << "결과: 기본 수입과 피로도, 스트레스를 얻습니다.\n";
    }

    waitForKeypress();

    money += finalMoneyGain;
    fatigue += job.fatigueGain;
    stress += job.stressGain;

    if (fatigue > 100) fatigue = 100;
}

// 아이템 상점 구매 및 소지 여부 업데이트
void Player::buy(const StoreItem& item) {
    if (money < item.price) {
        std::cout << "돈이 부족합니다...\n";
        return;
    }

    bool alreadyOwned = false;
    switch (item.type) {
    case 1: if (hasBelt) alreadyOwned = true; break;
    case 2: if (hasWraps) alreadyOwned = true; break;
    case 3: if (hasCreatine) alreadyOwned = true; break;
    case 4: if (hasEnergyDrink) alreadyOwned = true; break;
    }

    if (alreadyOwned) {
        std::cout << "이미 가지고 있는 아이템입니다.\n";
        return;
    }

    money -= item.price;
    switch (item.type) {
    case 1: hasBelt = true; break;
    case 2: hasWraps = true; break;
    case 3: hasCreatine = true; break;
    case 4: hasEnergyDrink = true; break;
    }
    std::cout << item.name << "을(를) 구매했습니다!\n";
}

// 게임 종료 시 사망 원인 메시지 출력
void Player::showDeathMessage() const {
    std::cout << "\n\n\n";
    if (health <= 0) {
        std::cout << "      GAME OVER\n";
        std::cout << "======================\n";
        std::cout << "체력이 다 떨어져 차승우가 죽었다...\n";
    }
    else if (muscleMass <= 0) {
        std::cout << "      GAME OVER\n";
        std::cout << "======================\n";
        std::cout << "근육이 없어 수치심으로 죽었다...\n";
    }
    std::cout << "======================\n\n";
}

// 체지방 과다 상태에 따른 게임 오버 처리
void Player::showFatMessage() const {
    UI::drawDeathScreen_Fat();
}

// 미니게임 실패에 따른 근육량 감소 페널티 적용
void Player::applyOlympiaPenalty() {
    int penalty = muscleMass * 0.05;
    if (penalty < 1) {
        penalty = 1;
    }
    muscleMass -= penalty;
    std::cout << "\n올림피아 탈락의 충격으로 근육량이 " << penalty << "만큼 감소했습니다...\n";
}

// 체지방률 한계 도달 확인
bool Player::isFat() const {
    return bodyFat >= 40;
}