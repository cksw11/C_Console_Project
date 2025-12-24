#ifndef ACTIONS_H
#define ACTIONS_H

#include <string>

class Food {
public:
    std::string name;
    int healthChange;
    int muscleGain;
    int stressChange;
    int bodyFatGain;
    int fatigueChange;

    Food(std::string n, int hc, int mg, int sc, int bfg, int fc);
};

class Job {
public:
    std::string name;
    int moneyGain;
    int fatigueGain;
    int stressGain;

    Job(std::string n, int mg, int fg, int sg);
};

#endif
