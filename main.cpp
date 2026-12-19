#include <GL/freeglut.h>
#include <clocale>
#include <cmath>
#include <stdio.h>
#include "parameters.h"
#include "tests.h"

//ШАРИК
struct Ball {
	float ball_x; //координата x центра
	float ball_y; //координата y центра
	float rad = 0.1f; //радиус (по умолчанию всегда 10 см)
	float mass; //масса

	float vx; //скорость по оси Оx
	float vy; //скорость по оси Оy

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
	float l;

	//функция отрисовки
	void drawSpiral(float len) {
		if (len <= ball.rad) return;
		float y0 = -len + ball.rad; //точка касания с шариком
		glLineWidth(1.5f);
		glBegin(GL_LINE_STRIP);
		for (float sy = 0; sy >= y0; sy -= 0.005f) { //цикл от точки подвеса до точки касания с шариком
			float sx = ball.rad * sinf(-50.0f * PI * (sy - y0) / y0); //рассчёт синусоиды
			glVertex2f(sx, sy);
		}
		glEnd();
		glLineWidth(1.0f);
	}
};

Spirall sp;

//УСТАНОВКА ПЕРЕМЕННЫХ
void set_parameters() {
	Test curr = tests[test];
	float len = curr.length + curr.tension;
	sp.stiff = curr.stiffness;
	sp.l = curr.length;
	ball.ball_x = len * sinf(curr.angle);
	ball.ball_y = -1 * len * cosf(curr.angle);
	ball.mass = curr.mass;
	ball.vx = 0.0f;
	ball.vy = 0.0f;
}

//ТРАЕКТОРИЯ
float points_x[10000]; //координаты x
float points_y[10000]; //координаты y
int points_count = 0;

//функция отрисовки прямой по точкам
void draw_trajectory() {
	glBegin(GL_LINE_STRIP);
	for (int i = 0; i < points_count; i++) {
		glVertex2f(points_x[i], points_y[i]);
	}
	glEnd();
}

//ОДНА СТРОКА
void write_line(float x, float y, const char* str) {
	glRasterPos2f(x, y); //установление точки растра
	for (const char* letter = str; *letter; letter++) {
		glutBitmapCharacter(GLUT_BITMAP_9_BY_15, *letter);
	}
}

//ТЕКСТ ПАУЗЫ
void write_text(float x, float y) {
	write_line(x, y, "PAUSED");

	if (!show_hint) {
		char buf[32]; //буфер для новых строк
		const Test& curr = tests[test];

		snprintf(buf, sizeof(buf), "Mass: %.1f", curr.mass);
		write_line(x, y - 0.1f, buf);

		snprintf(buf, sizeof(buf), "Stiffness: %.0f", curr.stiffness);
		write_line(x, y - 0.2f, buf);

		snprintf(buf, sizeof(buf), "Length: %.2f", curr.length);
		write_line(x, y - 0.3f, buf);

		snprintf(buf, sizeof(buf), "Tension: %.2f", curr.tension);
		write_line(x, y - 0.4f, buf);

		snprintf(buf, sizeof(buf), "Angle: %.0f", curr.angle * 180 / PI);
		write_line(x, y - 0.5f, buf);

		snprintf(buf, sizeof(buf), "Test: %s", curr.name);
		write_line(x, y - 0.6f, buf);

		write_line(x + 2.6f, y, h_hint);
		return;
	} for (int i = 0; i < 9; i++) {
		y -= 0.1f;
		write_line(x, y, hints[i]);
	}
}

//ОТРИСОВКА
void display() {
	glClear(GL_COLOR_BUFFER_BIT); //очистка предыдущих кадров
	glLoadIdentity();

	if (!paused) {
		glColor3f(0.0f, 0.0f, 0.0f);
		write_line(-1.8, 1.8, "Press SPACE to pause");
	}
	
	//отрисовка траектории
	if (!hide_traj) {
		glColor3f(0.0f, 0.0f, 0.0f);
		draw_trajectory();
	}

	if (!hide_ball) {
		//отрисовка крепления
		glColor3f(0.0f, 0.0f, 0.0f);
		glPointSize(12.0f);

		glBegin(GL_POINTS);
		glVertex2f(0.0f, 0.0f);
		glEnd();

		glPointSize(1.0f);

		//отрисовка спирали
		glPushMatrix(); //создана новая матрица преобразований 

		float beta = atan2f(ball.ball_x, -ball.ball_y); //угло поворота системы координат
		float len = sqrt(ball.ball_x * ball.ball_x + ball.ball_y * ball.ball_y); //расстояние от центра шарика до подвеса
		glRotatef(beta * 180 / PI, 0.0f, 0.0f, 1.0f); //поворот системв координат на угол beta
		glColor3f(0.0f, 0.0f, 0.0f);
		sp.drawSpiral(len); //синусоида от подвеса до верхней точки шара вдоль оси Oy

		glPopMatrix(); //удаление матрицы преобразований и возвращение к изначальной системе координат

		//отрисовка шарика
		glColor3f(1.0f, 0.0f, 0.0f);
		ball.drawBall();
	}

	//отрисовка экрана паузы
	if (paused) {
		glColor3f(0.0f, 0.0f, 0.0f);
		write_text(-1.8f, 1.8f);
	}
	glutSwapBuffers(); //вывод отрисованного кадра
}

//АНИМАЦИЯ
void timer(int) {
	if (!paused) {
		float curr_len = sqrt(ball.ball_x * ball.ball_x + ball.ball_y * ball.ball_y); //длина пружины в данный момент
		curr_len = fmaxf(curr_len, 0.001f);
		float curr_dx = curr_len - sp.l; //растяжение на данный момент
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

		//добавление новой точки в траекторию
		if (points_count < 10000) {
			points_x[points_count] = ball.ball_x;
			points_y[points_count++] = ball.ball_y;
		}
	}
	else {
		set_parameters(); //устанавливаем в исходное положение
	}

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

//ИЗМЕНЕНИЕ ОКНА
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

//ФУНКЦИЯ ИЗМЕНЕНИЙ В ТЕСТЕ 0
void change_test0() {
	Test& t = tests[0];
	t.mass = m;
	t.stiffness = k;
	t.length = length;
	t.tension = dx;
	t.angle = alpha;
}

//ПАУЗА
void pause(unsigned char key, int x, int y) {
	//увеличение длины - заглавные буквы, уменьшение - строчные
	switch (key) {
	case ' ':
		paused = !paused;
		if (!paused) { //перезаписываем траекторию только после снятия с паузы
			points_count = 0;
			points_x[points_count] = ball.ball_x;
			points_y[points_count++] = ball.ball_y;
		}
		break;
	case 'b':
	case 'B':
		hide_ball = !hide_ball;
		break;
	case 't':
	case 'T':
		hide_traj = !hide_traj;
		break;
	case 'h':
	case 'H':
		if (paused) show_hint = !show_hint;
		break;
	case 'p':
		if (paused && test > 0) test--; break;
	case 'P':
		if (paused && test < TESTS_COUNT - 1) test++; break;
	case 27: //Esc
		glutLeaveMainLoop();
		break;
	}
	//клавиши изменения параметров
	if (paused && !show_hint && test == 0) {	
		switch (key) {

		case 'm': if (m > 0.1f && k / m < 2000.0f) m -= 0.1f; break;
		case 'k': if (k > 10.0f) k -= 10.0f; break;
		case 'l': length = fmaxf(length - 0.05f, fabsf(dx) + ball.rad - 0.05f); break;
		case 'd': dx = fmaxf(dx - 0.05f, -length + ball.rad - 0.05f); break;
		case 'a': alpha -= PI / 180; break;
		case 'M': if (m < 15.0f) m += 0.1f; break;
		case 'K': if (k < 2000.0f * m) k += 10.0f; break;
		case 'L': if (length < 1.95f) length += 0.05f; break;	
		case 'D': if (fabsf(dx) <= length) dx += 0.05f; break;
		case 'A': alpha += PI / 180; break;

		} change_test0();
	} glutPostRedisplay();
}

int main(int argc, char** argv) {
	setlocale(LC_ALL, "Russian");

	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); //двойная буферизация + RGB

	glutInitWindowSize(800, 800);
	glutCreateWindow("Анимация шарика на пружинке");

	set_parameters();
	init();

	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	glutKeyboardFunc(pause);
	glutTimerFunc(16, timer, 0);

	glutMainLoop();

	return 0;
}
