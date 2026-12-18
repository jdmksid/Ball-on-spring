#pragma once

//КОНСТАНТЫ
const float G = 9.80665f;
const float PI = 3.141592653589793238f;

//ПЕРЕМЕННЫЕ
float alpha = 60.0f * PI / 180; //угол отклонения от нормали, радианы
float k = 200.0f; //жёсткость пружины
float length = 1.0f; //длина недеформированной пружины
float dx = 0.3f; //растяжение пружины
float m = 1.0f; //масса шарика
const int TESTS_COUNT = 4; //количество тестов

//ФЛАГИ СОСТОЯНИЯ
bool paused = false; //остановить шарик
bool hide_ball = false; //скрыть шарик
bool hide_traj = false; //скрыть траекторию
int test = 0; //если 0 - теста нет
