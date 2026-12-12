#include <GL/freeglut.h>
#include <clocale>
#include <cmath>
#include <cstdio>

using namespace std;

//КОНСТАНТЫ
const float G = 9.80665f;
const float PI = 3.141592653589793238f;

//ПЕРЕМЕННЫЕ
float alpha = 30.0f * PI / 180; //угол отклонения от нормали
float k = 200.0f; //жёсткость пружины
float length = 1.0f; //длина недеформированной пружины
float dx = 0.2f; //растяжение пружины
float m = 1.0f; //масса шарика

//ШАРИК
struct Ball {
	float ball_x; //координата x центра
	float ball_y; //координата y центра
	float rad = 0.2f; //радиус (по умолчанию всегда 20 см)
	float mass; //масса

	float vx = 0.0f; //скорость по оси Оx
	float vy = 0.0f; //скорость по оси Оy

	//функция отрисовки
	void drawBall() {
		glBegin(GL_TRIANGLE_FAN);
		glVertex2f(ball_x, ball_y);
		for (int i = 0; i <= 100; i++) {
			float angle = 2.0f * PI * static_cast<float>(i) / 100;
			float x = ball_x + rad * cos(angle);
			float y = ball_y + rad * sin(angle);
			glVertex2f(x, y);
		}
		glEnd();
	}
};

Ball ball;

//ПРУЖИНКА
struct Spirall {
	float stiff; //жёсткость пружины

	//функция отрисовки
	void drawSpiral(float len) {
		float y0 = 0 - len; //точка касания с шариком
		glLineWidth(1.5f);
		glBegin(GL_LINE_STRIP);
		for (float sy = 0; sy >= y0; sy -= 0.0005f) { //цикл от точки подвеса до точки касания с шариком
			float sx = ball.rad * sinf(-50.0f * PI * (sy - y0) / y0); //рассчёт синусоиды
			glVertex2f(sx, sy);
		}
		glEnd();
	}
};

Spirall sp;

//ОТРИСОВКА
void display() {
	glClear(GL_COLOR_BUFFER_BIT); //очистка предыдущих кадров

	//отрисовка крепления
	glColor3f(0.0f, 0.0f, 0.0f);
	glPointSize(12.0f);

	glBegin(GL_POINTS);
	glVertex2f(0.0f, 0.0f);
	glEnd();

	//отрисовка шарика
	glColor3f(1.0f, 0.0f, 0.0f);
	ball.drawBall();

	//отрисовка спирали
	glPushMatrix(); //создана новая матрица преобразований 

	float beta = atan2f(ball.ball_x, -ball.ball_y); //угло поворота системы координат
	float len = sqrt(ball.ball_x * ball.ball_x + ball.ball_y * ball.ball_y); //расстояние от центра шарика до подвеса
	glRotatef(beta * 180 / PI, 0.0f, 0.0f, 1.0f); //поворот системв координат на угол beta
	glColor3f(0.0f, 0.0f, 0.0f);
	sp.drawSpiral(len - ball.rad); //синусоида от подвеса до верхней точки шара вдоль оси Oy

	glPopMatrix(); //удаление матрицы преобразований и возвращение к изначальной системе координат

	glutSwapBuffers(); //вывод отрисованного кадра
}

//АНИМАЦИЯ
void timer(int) {

	float curr_len = sqrt(ball.ball_x * ball.ball_x + ball.ball_y * ball.ball_y); //длина пружины в данный момент
	float curr_dx = curr_len - length; //растяжение на данный момент
	float ax = -1 * sp.stiff * curr_dx * ball.ball_x / (ball.mass * curr_len); //ускорение по Ох
	float ay = (-1 * sp.stiff * curr_dx * ball.ball_y / (ball.mass * curr_len)) - G; //ускорение по Оу

	//ЗАТУХАНИЕ
	float c = 0.04f * sqrt(sp.stiff * ball.mass); //коэффициент сопротивления (коэфф. демпфирования = 0.02)
	ax -= c * ball.vx / ball.mass;
	ay -= c * ball.vy / ball.mass;

	//МЕТОД ЭЙЛЕРА
	float dt = 0.016f; //временной промежуток 

	//рассчёт скорости в данный момент
	ball.vx += ax * dt;
	ball.vy += ay * dt;

	//рассчёт координат
	ball.ball_x += ball.vx * dt;
	ball.ball_y += ball.vy * dt;


	glutPostRedisplay(); //флаг: нужно обновить кадр
	glutTimerFunc(16, timer, 0); //задаётся повтор рассчёта
}

//СОЗДАНИЕ СИСТЕМЫ КООРДИНАТ
void init() {
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f); //цвет фона
	glMatrixMode(GL_PROJECTION); //матрица проекции
	gluOrtho2D(-2, 2, -2, 2); //коорддинаты
	glMatrixMode(GL_MODELVIEW); //матрица вида
}

//ИЗМЕНЕНИЕ РАЗМЕРА ОКНА БЕЗ ДЕФОРМАЦИИ
void reshape(int w, int h) {
	if (h == 0) h = 1; //защита от деления на 0
	glViewport(0, 0, w, h); //обновляем размер окна
	glMatrixMode(GL_PROJECTION);

	glLoadIdentity(); //стираем прежние изменения окон
	float aspect = static_cast<float>(w) / h; //соотношение ширины и высоты нового окна
	if (w < h) {
		gluOrtho2D(-2, 2, -2 / aspect, 2 / aspect); //ширина < высота - меняем высоту
	}
	else {
		gluOrtho2D(-2 * aspect, 2 * aspect, -2, 2); //ширина > высота - меняем ширину
	}

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

//УСТАНОВКА ПЕРЕМЕННЫХ
void set_parameters() {
	float len = length + dx;
	sp.stiff = k;
	ball.ball_x = len * sinf(alpha);
	ball.ball_y = -1 * len * cosf(alpha);
	ball.mass = m;
}

int main(int argc, char** argv) {
	setlocale(LC_ALL, "Russian");

	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); //двойная буферизация + RGB

	glutInitWindowSize(600, 600);
	glutCreateWindow("Анимация шарика на пружинке");

	init();
	set_parameters();

	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	glutTimerFunc(16, timer, 0);

	glutMainLoop();

	return 0;
}
