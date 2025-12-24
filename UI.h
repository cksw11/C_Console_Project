#pragma once
#ifndef UI_H
#define UI_H

#include <string>
#include <vector>

class UI {
public:
    
    static void drawDeathScreen_Health();
    static void drawDeathScreen_Muscle();
    static void drawDeathScreen_Fat();

    static void drawMenu(const std::string& title, const std::vector<std::string>& menuItems, const std::vector<std::string>& asciiArts);
};

#endif 