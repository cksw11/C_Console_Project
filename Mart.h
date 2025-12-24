#pragma once
#ifndef MART_H
#define MART_H

#include <vector>
#include "StoreItem.h"

class Player; // Player 클래스를 사용하므로 전방 선언

// 마트의 모든 기능과 데이터를 관리하는 클래스
class Mart {
private:
    std::vector<StoreItem> inventory; // 마트의 재고 목록

public:
    Mart(); // 생성자
    void enter(Player& player); // 마트 입장 및 전체 로직 처리
};

#endif
