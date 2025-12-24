#include "Utils.h"
#include <iostream>

// 입력 버퍼 비우기: 잘못된 입력(문자 입력 등) 발생 시 스트림을 초기화하고 잔여 입력을 무시함
void clearInputBuffer() {
    std::cin.clear();
    std::cin.ignore(100, '\n');
}

// 콘솔 화면 초기화: 운영체제 확인 후 Windows(cls) 또는 Unix/Linux(clear) 명령 실행
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// 사용자 확인 대기: 메시지를 출력하고 사용자가 Enter 키를 누를 때까지 진행을 멈춤
void waitForKeypress() {
    std::cout << "\n(계속하려면 Enter 키를 누르세요...)";
    std::cin.get();
    if (std::cin.peek() == '\n') {
        std::cin.ignore();
    }
}