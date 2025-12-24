#ifndef PLAYER_H
#define PLAYER_H

#include <string>
#include "Actions.h" // 행동 클래스들의 설계도를 가져옴
#include "StoreItem.h"
#include"workout.h"
#include "rest.h"
// Player 클래스: 차승우의 모든 상태와 행동을 관리합니다.
class Player {
private:
    std::string name;
    int health;            
    int muscleMass;
    int strength_3x;
    int fatigue;
    int stress;
    int bodyFat;
    int money;
    std::string title;

    bool hasBelt;
    bool hasWraps;
    bool hasCreatine;
    bool hasEnergyDrink;

public:
    Player(std::string name);

    // Getter 함수
    int getMuscleMass() const;
    int getBodyFat() const;
    int getFatigue() const;
    int getStress() const;
    int getStrength3x() const;

    bool isDead() const;
    bool isFat() const;

    // 핵심기능 함수
    void eat(const Food& food);
    void train(const Workout& workout);
    void rest(const RestActivity& activity);
    void work(const Job& job);
    void buy(const StoreItem& item);

    // UI 관련 함수
    void updateTitle();
    void displayCharacterArt() const;
    void displayStats() const;
    void showFatMessage() const; 
    void showDeathMessage() const;

    void applyOlympiaPenalty();

};

#endif
