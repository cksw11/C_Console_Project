#include "rest.h"

RestActivity::RestActivity(std::string n, int hc, int fc, int sc) {
	this->name=n;
	this->healthChange=hc;
	this->fatigueChange=fc;
	this->stressChange = sc;
}

void RestActivity::Info() {
	std::cout << "(" << name << " >> 스트레스" << stressChange
		<< ", 피로도" << ((fatigueChange >=1)?"+":"")<<fatigueChange
		<< ", 체력" << healthChange <<")" << std::endl;
}