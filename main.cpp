#include <GL/freeglut.h>
#include <cmath>

using namespace std;

const float G = 9.80665f;
const float PI = 3.141592653589793238f;

float alpha = 32.0f * PI / 180;
float k = 1000.0f;
float length = 1.0f;
float dx = 0.1f;
float m = 50.0f;

//ШАРИК
struct Ball {

	float ball_x;
	float ball_y;
	float rad = 0.1f;
	float mass;

	float vx = 0.0f;
	float vy = 0.0f;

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
	float stiff;

	void drawSpiral(float len) {
		float y0 = 0 - len + ball.rad; //точка касания с шариком
		glLineWidth(1.5f);
		glBegin(GL_LINE_STRIP);
		for (float sy = 0; sy >= y0; sy -= 0.0005f) { //в начале — точка подвеса
			float sx = ball.rad * sinf(-32.0f * PI * (sy - y0) / y0);
			glVertex2f(sx, sy);
		}
		glEnd();
	}
};

Spirall sp;

//ОТРИСОВКА
void display() {
	glClear(GL_COLOR_BUFFER_BIT);
	glLoadIdentity();

	glColor3f(1.0f, 0.0f, 0.0f);
	ball.drawBall();

	glPushMatrix();

	//glTranslatef(0.0f, 0.0f, 1.0f);
	float beta = atan2f(ball.ball_x, -ball.ball_y);
	float len = sqrt(ball.ball_x * ball.ball_x + ball.ball_y * ball.ball_y);
	glRotatef(beta * 180 / PI, 0.0f, 0.0f, 1.0f);
	glColor3f(0.0f, 0.0f, 0.0f);
	sp.drawSpiral(len);

	glPopMatrix();

	glutSwapBuffers();
}

//АНИМАЦИЯ
void timer(int) {

	float curr_len = sqrt(ball.ball_x * ball.ball_x + ball.ball_y * ball.ball_y); //длина пружины в данный момент
	float curr_dx = curr_len - length;
	float ax = -1 * sp.stiff * curr_dx * ball.ball_x / (ball.mass * curr_len); //ускорение по Ох
	float ay = (-1 * sp.stiff * curr_dx * ball.ball_y / (ball.mass * curr_len)) - G; //ускорение по Оу

	//МЕТОД ЭЙЛЕРА
	float dt = 0.009f;

	ball.vx = ball.vx + ax * dt;
	ball.vy = ball.vy + ay * dt;

	ball.ball_x = ball.ball_x + ball.vx * dt;
	ball.ball_y = ball.ball_y + ball.vy * dt;

	glutPostRedisplay();
	glutTimerFunc(16, timer, 0);
}

//СОЗДАНИЕ СИСТЕМЫ КООРДИНАТ
void init() {
	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	//glLoadIdentity();
	glMatrixMode(GL_PROJECTION);
	gluOrtho2D(-2, 2, -2, 0);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

int main(int argc, char** argv) {

	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

	glutInitWindowSize(1000, 500);
	glutCreateWindow("Анимация шарика на пружинке");

	init();

	float len = length + dx;
	sp.stiff = k;
	ball.ball_x = len * sinf(alpha);
	ball.ball_y = -1 * len * cosf(alpha);
	ball.mass = 1.0f;

	glutDisplayFunc(display);
	glutTimerFunc(16, timer, 0);

	glutMainLoop();

	return 0;
}