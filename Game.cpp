#include "Game.h"
#include "Player.h"
#include "Utils.h"
#include "Actions.h"
#include "Mart.h"
#include "StoreItem.h"
#include "rest.h"
#include "workout.h"
#include "UI.h"
#include <iostream>
#include <vector>
#include <string>
#include <conio.h>
#include <windows.h>
#include <cmath>

using namespace std;

// 콘솔 커서 제어 및 키 변환 함수
static void gotoxy_game(int x, int y) {
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

static string keyToString(int key) {
    switch (key) {
    case 72: return "↑"; case 80: return "↓"; case 75: return "←"; case 77: return "→";
    case 'W': return "W"; case 'A': return "A"; case 'S': return "S"; case 'D': return "D";
    default: return "?";
    }
}

// 1부: 개인 포징 심사
bool Game::runPoseStage(const std::string& poseName, const std::string& poseArt) {
    int trackLength = 25;
    int targetStartFrame = 10 + (rand() % 5);
    int targetEndFrame = targetStartFrame + 2;
    int userInput = 0;

    clearScreen();
    cout << "--- " << poseName << " 심사 ---" << endl;
    cout << "Frame: " << endl << endl;
    cout << "[";
    for (int j = 0; j < trackLength; ++j) {
        if (j >= targetStartFrame && j <= targetEndFrame) cout << "|";
        else cout << "=";
    }
    cout << "]" << endl << endl;
    cout << poseArt;
    cout << "\n아래 바가 |POSE| 구간에 있을 때의 프레임 번호 중 하나를 기억하세요!";
    Sleep(2000);

    for (int i = 0; i <= trackLength; ++i) {
        gotoxy_game(7, 1);
        cout << i << "  ";

        if (i > 0) {
            gotoxy_game(1 + (i - 1), 3);
            if ((i - 1) >= targetStartFrame && (i - 1) <= targetEndFrame) cout << "|";
            else cout << "=";
        }

        gotoxy_game(1 + i, 3);
        if (i >= targetStartFrame && i <= targetEndFrame) cout << "★";
        else cout << ">";
        Sleep(100);
    }

    gotoxy_game(0, 12);
    cout << "\n\n타이밍에 맞는 프레임 번호를 입력하세요!: ";
    cin >> userInput;
    if (cin.fail()) { clearInputBuffer(); userInput = 0; }

    if (userInput >= targetStartFrame && userInput <= targetEndFrame) {
        cout << "\nPERFECT! 완벽한 타이밍입니다!\n";
        waitForKeypress(); return true;
    }
    else {
        cout << "\nMISS... 타이밍이 어긋났습니다. (정답 구간: " << targetStartFrame << "~" << targetEndFrame << ")\n";
        waitForKeypress(); return false;
    }
}

// 2부: 심사위원 어필
bool Game::playQTEGame() {
    string atEaseArt = R"(
          |          
        <( o_o )>          
       /| \___/ |\        
         |   |          
        /     \          
       /       \        
)";

    vector<pair<string, string>> poses;

    poses.push_back(make_pair("프론트 더블 바이셉스", R"(
      (o)         (o)      
     /|'|_       _|'|\     
   / | | |\(o_o)/| | | \   
     | | |  \_/  | | |    
       \ '--' '--' /        
       '._______.'          
)"));

    poses.push_back(make_pair("사이드 체스트", R"(
           ,-.----.          
          /  o_o  |\         
         /   \_/  |_\        
        |    |  |'  '--'     
        |    '.'   |          
)"));

    poses.push_back(make_pair("백 더블 바이셉스", R"(
      (o)         (o)      
     /|'|_______|'|\     
   / | |  \o o/  | | | \   
     | | |  (Y)  | | |    
       \ '--' '--' /        
)"));

    int startLength = 4;
    for (size_t i = 0; i < poses.size(); ++i) {
        clearScreen();
        cout << "ROUND " << i + 1 << " - " << poses[i].first << "\n커맨드를 외우세요!\n\n";
        vector<int> seq;
        int opts[] = { 72, 80, 75, 77, 'W', 'A', 'S', 'D' };
        for (int j = 0; j < startLength + (int)i; ++j) {
            int k = opts[rand() % 8]; seq.push_back(k);
            cout << "[ " << keyToString(k) << " ] ";
        }
        cout << endl; Sleep(2000 + (i * 500));

        clearScreen();
        cout << "ROUND " << i + 1 << " - 커맨드를 입력하세요!\n\n" << atEaseArt << endl;
        vector<int> inputs;
        float timeL = (float)seq.size() * 1.5f;
        while (_kbhit()) (void)_getch();

        while (timeL > 0 && inputs.size() < seq.size()) {
            cout << "\rTIME: " << (int)ceil(timeL) << "  ";
            for (size_t k = 0; k < seq.size(); ++k) {
                if (k < inputs.size()) cout << "[ " << keyToString(inputs[k]) << " ] ";
                else cout << "[ ? ] ";
            }
            if (_kbhit()) {
                int in = _getch();
                if (in == 224) in = _getch(); else in = toupper(in);
                if (in == seq[inputs.size()]) inputs.push_back(in);
                else { cout << "\n\nWRONG KEY!\n"; waitForKeypress(); return false; }
            }
            Sleep(10); timeL -= 0.01f;
        }
        if (inputs.size() < seq.size()) { cout << "\n\nTIME OVER!\n"; waitForKeypress(); return false; }
        clearScreen(); cout << "포즈 완성!\n\n" << poses[i].second << "\nGOOD!\n"; Sleep(1500);
    }
    cout << "\nPERFECT! 심사위원들이 감명받았습니다!\n"; waitForKeypress(); return true;
}

// 올림피아 미니게임 총괄
bool Game::playOlympiaMinigame() {
    clearScreen();
    cout << "======================================\n      올림피아 최종 심사 - 1부\n======================================\n";
    waitForKeypress();

    // 심사 포즈 아트 정리
    string fArt = R"(
    _.-._         _.-._   
   | | | | _   _ | | | |  
   | | | |(o_o)| | | | |  
   | ' | | \_/ | | ' | |  
    \  '--'   '--'  /    
     '.___.'|'.___.'      
)";
    string sArt = R"(
      .--. 
     |o_o | \ 
     |\_/  |  \ 
    /| |   |'--' 
   / | |   | 
     | |   | 
)";
    string bArt = R"(
    _.-._         _.-._   
   | | | |_______| | | |  
   | | | |  _  | | | | |  
   | ' | | (o) | | ' | |  
    \  '--'   '--'  /    
     '.___.'|'.___.'      
)";

    if (!runPoseStage("프론트 더블 바이셉스", fArt)) return false;
    if (!runPoseStage("사이드 체스트", sArt)) return false;
    if (!runPoseStage("백 더블 바이셉스", bArt)) return false;

    clearScreen();
    cout << "======================================\n      올림피아 최종 심사 - 2부\n======================================\n";
    if (!playQTEGame()) return false;

    return true;
}

// 메인 실행 루프
void Game::run() {
    showMainMenu();
    while (true) {
        HWND hWnd = GetConsoleWindow();
        SetWindowPos(hWnd, 0, 0, 0, 700, 800, SWP_NOMOVE | SWP_SHOWWINDOW);
        if (_kbhit()) {
            int choice = _getch();
            if (choice == 27) { std::cout << "프로그램 종료" << std::endl; return; }
            else { startGameLoop(); }
        }
    }
}

// 메인 메뉴 타이틀 및 캐릭터 출력
void printchacter() {
    cout << R"(
                        .~!??!7.     75??7^                  
                      ^?PJ75~.   ..:~J7^7Y!?7.               
                    ?7JJ:~J7:^ .^^7Y!.!Y.   ^Y~               
                   J7^Y! .!?7777!77^ :77     5^              
                  ~Y.J7:   .:::^^::. ^7!     :5              
                  .5^J?^           .~  :7J.     ?7            
                  ?PY7:           .7.   ~?5~    .P.           
                 .PP~            :?.     ~JP     ?7           
                 ?YJ   ^.      :?.        :J?    :P           
                .5J!  ^~      ^?.          .5:    Y~          
                7?Y: .?      ^?.      .~    !?    ~Y          
                5~5  ?:      ^~          ^!  .5.    P.          
               ^Y!? 7~      .           ~!  J~    Y~          
               Y~J^~!                    7~ ^Y    !J          
              .P.5^~                      ~7.5.    :P          
             ~J:5.                         :!Y~    P:          
             Y!J~                         .  !?    Y~          
             P5!         X             .:::  :5    ?7          
            :55^                  .:^~^:.    .:P.    !J          
            Y!5!:^^^^:::::..:~!77!!^^::^^^^:^P:    ^P          
           Y~ JJ!~^::....:..:^^:........:^~7J!      7J        
          ??:.!@@@@&#BBGGPY55555PPPPGBB#&@@B.        5^       
           7?.7?@@@@@@@@@@@J&@@@@@@@@@@@@@@@7 ^.      7J      
            .5~^Y@@@@@@@@@@@GYP#@@@@@@@@@@@@@B5?.   .:7J:     
             .~^J@@@@@@@@@@##BBPYBB#@@@@@@@@@@@#J!77!^        
                !@@@@@@@@@@@@@@@#@@@@@@@@@@@@@@@@@~          
                :5B&@@@@@@@@@@@&&@@@@@@@@@@@@@@&BP:          
                :5B&@@@@@@@@@@@&&@@@@@@@@@@@@@@&BP:          
                   .!G7?JJJ?7?5::~7?GBPGGGPY7G!.              
                    5.      :Y      ^Y        J~              
                    J7      .P       P:       !Y              
                    .P       5:      7?        5:             
                     Y~      Y~       P:       !J              
)" << endl;
}

void Game::showMainMenu() {
    clearScreen();
    std::cout << "================================================================================\n\n";
    std::cout << "                        헬창이 되고 싶은 사나이\n\n";
    printchacter();
    std::cout << "================================================================================\n\n";
    std::cout << "      아무키나 입력.      게임 시작\n            ESC.           게임 종료\n\n";
}

// 게임 플레이 로직
void Game::startGameLoop() {
    Player seungwoo("차승우");
    Mart mart;
    Food chicken("치킨", 10, 0, -20, 3, -15);
    Food pizza("피자", 10, 0, -20, 4, -15);
    Food chickenBreast("닭가슴살", -5, 2, 5, -1, -5);
    Food proteinShake("단백질 쉐이크", 2, -3, 2, 0, -10);
    Workout benchPress("벤치프레스", 0, 2, 15, 5);
    Workout squat("스쿼트", 0, 2, 20, 5);
    Workout deadlift("데드리프트", 0, 3, 25, 5);
    RestActivity sleep("잠자기", 20, -50, -10);
    RestActivity stretch("스트레칭", 0, -10, -5);
    RestActivity playGame("게임하기", 0, 10, -30);
    Job sanghacha("상하차", 50000, 40, 20);
    Job convenienceStore("편의점알바", 20000, 20, 5);
    Job serving("서빙", 30000, 30, 10);

    int day = 1; int actionsToday = 0;

    while (true) {
        if (actionsToday >= 6) {
            day++; actionsToday = 0; clearScreen();
            std::cout << "\n\n\n======================================\n    피곤한 하루가 지나고 아침이 밝았다.\n======================================\n";
            waitForKeypress();
        }
        clearScreen();
        std::cout << "==================== DAY " << day << " ====================\n         (오늘 남은 행동: " << 6 - actionsToday << "번)\n";

        seungwoo.displayCharacterArt();
        seungwoo.displayStats();

        std::cout << "[1.밥먹기] [2.헬스장가기] [3.휴식하기] [4.알바] [5.마트] ";
        if (seungwoo.getMuscleMass() >= 100 && seungwoo.getBodyFat() <= 5) std::cout << "[6.올림피아]";
        std::cout << "\n무엇을 할까요? : ";

        int choice; std::cin >> choice;
        if (std::cin.fail()) { clearInputBuffer(); waitForKeypress(); continue; }

        int subChoice;
        switch (choice) {
        case 1: {
            // 음식 아스키 아트 리스트 정리
            vector<string> foodArts = {
                R"(   __
             /'--'\ 
            / (o_o)\
            |   ^  |
            \  '- /
            '-.__.-')",

                R"(   ___
            |' '| 
            |___| 
            (o o) 
             \ / 
              V)",

                R"(   >> 치킨 <<
             .--.
            /.''.\
            |.''.`|
            \.''. /
             `--'
              ||
              ||)",

                R"(  __
            // ""\ 
           ||  o  |
            \\__// 
             `--`)"
            };

            vector<string> menuItems = { chickenBreast.name, proteinShake.name, chicken.name, pizza.name };
            UI::drawMenu("무엇을 먹을까?", menuItems, foodArts);
            std::cin >> subChoice;
            if (subChoice == 1) seungwoo.eat(chickenBreast);
            else if (subChoice == 2) seungwoo.eat(proteinShake);
            else if (subChoice == 3) seungwoo.eat(chicken);
            else if (subChoice == 4) seungwoo.eat(pizza);
            break;
        }
        case 2:
            std::cout << "--- 어떤 운동을 할까? ---\n1) "; benchPress.Info();
            std::cout << "2) "; squat.Info();
            std::cout << "3) "; deadlift.Info();
            std::cout << "4) 뒤로가기\n> ";
            std::cin >> subChoice;
            if (subChoice == 1) seungwoo.train(benchPress);
            else if (subChoice == 2) seungwoo.train(squat);
            else if (subChoice == 3) seungwoo.train(deadlift);
            break;
        case 3:
            std::cout << "--- 어떻게 쉴까? ---\n1) "; sleep.Info();
            std::cout << "2) "; stretch.Info();
            std::cout << "3) "; playGame.Info();
            std::cout << "4) 뒤로가기\n> ";
            std::cin >> subChoice;
            if (subChoice == 1) seungwoo.rest(sleep);
            else if (subChoice == 2) seungwoo.rest(stretch);
            else if (subChoice == 3) seungwoo.rest(playGame);
            break;
        case 4:
            std::cout << "--- 무슨 알바를 할까? ---\n1) " << sanghacha.name << "\n2) " << convenienceStore.name << "\n3) " << serving.name << "\n4) 뒤로가기\n>> ";
            std::cin >> subChoice;
            if (subChoice == 1) seungwoo.work(sanghacha);
            else if (subChoice == 2) seungwoo.work(convenienceStore);
            else if (subChoice == 3) seungwoo.work(serving);
            break;
        case 5: mart.enter(seungwoo); break;
        case 6:
            if (seungwoo.getMuscleMass() >= 100 && seungwoo.getBodyFat() <= 5) {
                if (playOlympiaMinigame()) {
                    clearScreen();
                    std::cout << "***************************************************\n* 축하합니다! 차승우, 올림피아 우승! *\n***************************************************\n\n                    GAME CLEAR\n";
                    return;
                }
                else seungwoo.applyOlympiaPenalty();
            }
            break;
        default: std::cout << "잘못된 메뉴를 선택했습니다.\n"; actionsToday--; break;
        }
        actionsToday++;
        seungwoo.updateTitle();
        if (seungwoo.isDead()) { clearScreen(); seungwoo.showDeathMessage(); waitForKeypress(); return; }
        if (seungwoo.isFat()) { clearScreen(); seungwoo.showFatMessage(); waitForKeypress(); return; }
    }
}