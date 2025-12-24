#pragma once
#ifndef STOREITEM_H
#define STOREITEM_H

#include <string>

class StoreItem {
public:
    std::string name;
    int price;
    int type;
    std::string description;

    StoreItem(std::string n, int p, int t, std::string d);    
};

#endif