#include "UI.h"
#include <iostream>

// 체력 소진 시 출력되는 사망 화면
void UI::drawDeathScreen_Health() {
    std::cout << "======================================\n";
    std::cout << "            † R.I.P †\n";
    std::cout << "         .--------------.\n";
    std::cout << "        /                \\\n";
    std::cout << "       /        차 승 우 　  \\\n";
    std::cout << "      |   체력이 다하여   |\n";
    std::cout << "      |    여기에 잠들다  |\n";
    std::cout << "      |                   |\n";
    std::cout << "      |                   |\n";
    std::cout << "      |___________________|\n";
    std::cout << "\n       GAME OVER\n";
    std::cout << "======================================\n";
}

// 근손실로 인한 사망 화면
void UI::drawDeathScreen_Muscle() {
    std::cout << "======================================\n";
    std::cout << "      모든 것을 잃은 표정\n";
    std::cout << "            ( T _ T ) \n";
    std::cout << "              \\ | / \n";
    std::cout << "               ||| \n";
    std::cout << "               ||| \n";
    std::cout << "\n    근육이 모두 사라져버렸다...\n";
    std::cout << "======================================\n";
}

// 메뉴 화면 출력
void UI::drawMenu(const std::string& title, const std::vector<std::string>& menuItems, const std::vector<std::string>& asciiArts) {
    std::cout << "--- " << title << " ---\n";

    for (size_t i = 0; i < menuItems.size(); ++i) {
        std::cout << "----------------------------------------\n";
        if (i < asciiArts.size() && !asciiArts[i].empty()) {
            std::cout << asciiArts[i];
        }
        std::cout << (i + 1) << ") " << menuItems[i] << "\n";
    }
    std::cout << "----------------------------------------\n";
    std::cout << "> ";
}

// 체지방 과다 시 출력되는 사망 화면
void UI::drawDeathScreen_Fat() {
    std::cout << "======================================\n";
    std::cout << "              GAME OVER\n\n";
    std::cout << "         _..._        \n";
    std::cout << "       .'     '.      \n";
    std::cout << "      /  o _ o  \\     \n";
    std::cout << "     |           |    \n";
    std::cout << "     |    \\_/    |    \n";
    std::cout << "      \\         /     \n";
    std::cout << "       '.'-'-'.'      \n\n";
    std::cout << "    헬창이 되려다 돼지가 되었습니다...\n";
    std::cout << "======================================\n";
}