#pragma once
#include <string>
#include <iostream>

class Workout {
public:
    std::string name;
    int healthChange;
    int muscleGain;
    int fatigueGain;
    int strengthGain;

    Workout(std::string n, int hc, int mg, int fg, int sg);

    void Info();
};