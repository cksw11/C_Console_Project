#include "Actions.h"

// 음식 클래스 생성자
Food::Food(std::string n, int hc, int mg, int sc, int bfg, int fc) {
    name = n;
    healthChange = hc;
    muscleGain = mg;
    stressChange = sc;
    bodyFatGain = bfg;
    fatigueChange = fc;
}

// 아르바이트 클래스 생성자
Job::Job(std::string n, int mg, int fg, int sg) {
    name = n;
    moneyGain = mg;
    fatigueGain = fg;
    stressGain = sg;
}