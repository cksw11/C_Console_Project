#include "workout.h"

Workout::Workout(std::string n, int hc, int mg, int fg, int sg) {
    this->name=n;
    this->healthChange=hc;
    this->muscleGain=mg;
    this->fatigueGain=fg;
    this->strengthGain = sg;
}

void Workout::Info() {
    std::cout << "(" << name << " >> 근육+" << muscleGain
        << ", 피로도-" << fatigueGain
        << ", 3대+" << strengthGain << "kg)"<<std::endl;
}