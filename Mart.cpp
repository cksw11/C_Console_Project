#include "Mart.h"
#include "Player.h"
#include "Utils.h"
#include <iostream>

// 마트 재고 초기화
Mart::Mart() {
    inventory.push_back(StoreItem("허리벨트", 30000, 1, "3대 운동 시 부상 위험을 줄여줍니다."));
    inventory.push_back(StoreItem("손목보호대", 15000, 2, "프레스 운동 시 손목을 보호합니다."));
    inventory.push_back(StoreItem("크레아틴", 25000, 3, "운동 시 근력 증가량이 상승합니다."));
    inventory.push_back(StoreItem("에너지드링크", 2000, 4, "운동 전 피로도를 줄여줍니다."));
}

// 마트 입장 및 구매 로직 처리
void Mart::enter(Player& player) {
    bool isShopping = true;
    while (isShopping) {
        clearScreen();
        player.displayStats();

        std::cout << "--- 무엇을 살까? --- (뒤로가기: 0)\n";

        // 판매 중인 아이템 목록 출력
        for (int i = 0; i < inventory.size(); ++i) {
            std::cout << i + 1 << ") " << inventory[i].name
                << " (" << inventory[i].price << "원) - "
                << inventory[i].description << "\n";
        }

        std::cout << "> ";
        int choice;
        std::cin >> choice;

        // 입력 예외 처리
        if (std::cin.fail()) {
            std::cout << "숫자만 입력해주세요.\n";
            clearInputBuffer();
            waitForKeypress();
            continue;
        }

        // 상점 나가기
        if (choice == 0) {
            isShopping = false;
        }
        // 아이템 선택 및 구매 처리
        else if (choice > 0 && choice <= (int)inventory.size()) {
            player.buy(inventory[choice - 1]);
            waitForKeypress();
        }
        else {
            std::cout << "선택지에 없는 번호입니다.\n";
            waitForKeypress();
        }
    }
}