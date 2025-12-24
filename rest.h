#pragma once
#include <string>
#include <iostream>

class RestActivity {
public:
	std::string name;
	int healthChange;
	int fatigueChange;
	int stressChange;

	RestActivity(std::string n, int hc, int fc, int sc);

	
	void Info();
};