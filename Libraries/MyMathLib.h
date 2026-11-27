#pragma once
#include <iostream>
using namespace std;

namespace MathLib {
	float Getfraction(float num) {
		return num - (int)num;
	}
	float abs(float num) {
		return num > 0 ? num : -num;
	}
	int round(float num) {
		return abs(Getfraction(num)) > 0.5 ? (num > 0 ? ++num : --num) : num;
	}
	int floor(float num) {
		return num > 0 ? num : --num;
	}
	int ceil(float num) {
		return abs(Getfraction(num)) > 0.0 ? (num > 0 ? ++num : num) : num;
	}
	float RoundTo2Decimals(float num) {
		return abs(Getfraction(num)) > 0.0 ? ((round(num) * 100) / 100) : num;
	}
	int GetRandom(int from, int to) {
		int randNum = rand() % (to - from + 1) + from;
		return randNum;
	}
}