#pragma once
#include "parameters.h"

struct Test {
	const char* name;
	float mass;
	float stiffness;
	float length;
	float tension;
	float angle;
};

inline Test tests[TESTS_COUNT]{ { "0 (No tests)", m, k, length, dx, alpha }, 
								{ "1 (Zero angle)", 1.0f, 200.0f, 1.0f, 0.3f, 0.0f }, 
								{ "2 (90 degrees angle)", 1.0f, 200.0f, 1.0f, 0.3f, 90.0f * PI / 180 }, 
								{ "3 (179 degrees angle)", 3.5f, 200.0f, 1.0f, -0.3f, 179.0f * PI / 180 } };
void change_test0();
