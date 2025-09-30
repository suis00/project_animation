
#include <GL/glut.h>
#include <stdio.h>
#include <math.h>
#include <ctime>
#include <vector>

GLfloat hammer = -20;
GLfloat updown = 0;
GLfloat arm = 0;
GLfloat arm2 = 0;
GLfloat rocket = 0;
GLfloat Mcolor = 0;
GLfloat BGC = 0;
GLfloat eye = 0;
GLfloat b = -1;
GLfloat a = 120;
GLfloat c = 0;
GLfloat times = 0;
GLint i = 0;
GLint hm = 0;
GLint arms = 0;
GLint ROK = 0;
GLint TIME = 0;
float moonPosX = -0.8f;  // 달의 초기 x 좌표
float moonAlpha = 0.0f;  // 달의 투명도 초기값 (완전 투명)
float bgColorR = 1.0f, bgColorG = 1.0f, bgColorB = 0.8f;  // 낮 배경 색상 (노란색)
float yReverseTriangle = -0.66f;  // ReverseTriangle의 Y 위치 (초기값)
float yRectangleOnTriangle = -0.66f + 2 * (0.1f / 3.0f) + 0.1f - 0.1f;  // RectangleOnTriangle의 Y 위치 (초기값)
float yTriangleOnRectangle = -0.66f + 2 * (0.1f / 3.0f) + 0.1f + 0.2f;  // TriangleOnRectangle의 Y 위치 (초기값)
int createRectangles = 0;  // 네모난 그림이 나타날 때까지 기다림 (0: 나타나지 않음, 1: 첫 번째, 2: 두 번째, 3: 세 번째)
int createTriangle = 0;
int createRectangleOnTriangle = 0;
int createTriangleOnRectangle = 0;
bool hmO = TRUE;
bool UP = FALSE;
bool TimeChan = FALSE;
bool TimeJin = FALSE;
bool TimeMin = FALSE;


//김진우 소스코드 시작
void drawEllipse(float centerX, float centerY, float a, float b, int c) { // 타원형 토끼귀 구현하는 부분
	glBegin(GL_POLYGON); // 색을 채우기위해 polygon으로 지정
	for (int i = 0; i < c; i++) {
		float theta = 2.0f * 3.14f * float(i) / float(c);
		float x = a * cosf(theta);
		float y = b * sinf(theta);
		glVertex3f(-centerX + x, -centerY + y, 0.0);
	}
	glEnd();
}
void JinDisplay() { // 2번째 부분 (김진우, 주인공이 달을보며 달토끼 떡을 먹고싶은 장면구현)
	glPushMatrix(); //집 내부 배경화면
	glColor3f(1, 1, 0.8);
	glBegin(GL_POLYGON);
	glVertex3f(-1, -1, 0.0);
	glVertex3f(1, -1, 0.0);
	glVertex3f(1., 1, 0.0);
	glVertex3f(-1, 1, 0.0);
	glEnd();
	glPopMatrix();

	glPushMatrix(); // 창문 (주황색)
	glColor3f(1, 0.6, 0.0);
	glBegin(GL_POLYGON);
	glVertex3f(-0.05, -0.35, 0.0);
	glVertex3f(1, -0.35, 0.0);
	glVertex3f(1, 1, 0.0);
	glVertex3f(-0.05, 1, 0.0);
	glEnd();
	glPopMatrix();

	glPushMatrix(); // 밖 배경화면 (검정색)
	glColor3f(0.0, 0.0, 0.0);
	glBegin(GL_POLYGON);
	glVertex3f(0.0, -0.3, 0.0);
	glVertex3f(1, -0.3, 0.0);
	glVertex3f(1, 1, 0.0);
	glVertex3f(0, 1, 0.0);
	glEnd();
	glPopMatrix();

	glPushMatrix(); // 침대 밑부분
	glColor3f(0.3, 0.2, 0.18);
	glBegin(GL_POLYGON);
	glVertex3f(-1, -1, 0.0);
	glVertex3f(0.3, -1, 0.0);
	glVertex3f(0.3, -0.75, 0.0);
	glVertex3f(-1, -0.75, 0.0);
	glEnd();
	glPopMatrix();

	glPushMatrix(); // 침대 윗부분
	glColor3f(0.3, 0.2, 0.18);
	glBegin(GL_POLYGON);
	glVertex3f(-1, -0.75, 0.0);
	glVertex3f(-0.8, -0.75, 0.0);
	glVertex3f(-0.8, -0.5, 0.0);
	glVertex3f(-1, -0.5, 0.0);
	glEnd();
	glPopMatrix();

	glPushMatrix(); // 달
	glColor3f(1, 1, 0);
	glTranslatef(0.7, 0.7, 0.0);
	glutSolidSphere(0.2, 30, 30);
	glPopMatrix();

	glPushMatrix(); // 얼굴
	glTranslatef(0.0 + b, -0.35, 0.0);
	//glRotatef(c, 0, 0, 1.0);
	glColor3f(1.0, 0.8, 0.7);
	glutSolidSphere(0.2, 30, 30);
	glPopMatrix();

	if (b < 0) {
		glPushMatrix(); //눈동자
		glColor3f(0, 0, 0);
		glTranslatef(0.1 + b, -0.28, 0.0);
		//glRotatef(c, 0, 0, 1.0);
		glutSolidSphere(0.02, 30, 30);
		glPopMatrix();

		glPushMatrix(); // 입
		glLineWidth(2);
		glColor3f(0, 0, 0);
		glTranslatef(0.1 + b, -0.36, 0.0);
		glBegin(GL_LINE_STRIP);
		glVertex3f(0, 0, 0.0);
		glVertex3f(0.1, 0.0, 0.0);
		glEnd();
		glPopMatrix();
	}
	else if (b > 0) {
		glPushMatrix(); //눈동자
		glColor3f(0, 0, 0);
		glTranslatef(0.1 + b, -0.28 + 0.05, 0.0);
		glutSolidSphere(0.02, 30, 30);
		glPopMatrix();

		glPushMatrix(); // 입
		glLineWidth(2);
		glColor3f(0, 0, 0);
		glTranslatef(0.1 + b, -0.36, 0.0);
		glBegin(GL_LINE_STRIP);
		glVertex3f(0, 0, 0.0);
		glVertex3f(0.1, 0.0, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 침
		glColor3f(0.6, 0.8, 0.9);
		glTranslatef(0.1 + b, -0.36, 0.0);
		glBegin(GL_POLYGON);
		glVertex3f(0.02, -0.0, 0.0);
		glVertex3f(0.06, -0.0, 0.0);
		glVertex3f(0.06, -0.08, 0.0);
		glVertex3f(0.02, -0.08, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 침대 윗부분
		glColor3f(0.3, 0.2, 0.18);
		glBegin(GL_POLYGON);
		glVertex3f(-1, -0.75, 0.0);
		glVertex3f(-0.8, -0.75, 0.0);
		glVertex3f(-0.8, -0.5, 0.0);
		glVertex3f(-1, -0.5, 0.0);
		glEnd();
		glPopMatrix();
	}

	glPushMatrix(); // 몸통
	glColor3f(0.0, 1, 0.0);
	glBegin(GL_POLYGON);
	glVertex3f(-0.12 + b, -0.53, 0.0); // glutTimerFunc(30) 이용, 즉 왼쪽에서 오른쪽으로 오는방향
	glVertex3f(-0.12 + b, -1, 0.0);
	glVertex3f(0.12 + b, -1, 0.0);
	glVertex3f(0.12 + b, -0.53, 0.0);
	glEnd();
	glPopMatrix();

	glPushMatrix(); // 팔부분
	glColor3f(0.0, 0.0, 0.7);
	glTranslatef(-0.04 + b, -0.55, 0.0);
	glRotatef(c, 0.0f, 0.0f, 1.0f); //glutTimerFunc(30) 이용, 팔이 왔다갔다 하는 부분
	glBegin(GL_POLYGON);
	glVertex3f(-0.04, -0.0, 0.0); //-0.04 0 0
	glVertex3f(-0.04, -0.39, 0.0); // -0.04 -0.39 0
	glVertex3f(0.12, -0.39, 0.0); // 0.12 -0.39 0
	glVertex3f(0.12, -0.0, 0.0); // 0.12 0 0
	glEnd();
	glPopMatrix();

	glPushMatrix(); // 시계테두리원
	glColor3f(0.3, 0.2, 0.18);
	glTranslatef(-0.6, 0.5, 0.0);
	glutSolidSphere(0.18, 30, 30);
	glPopMatrix();

	glPushMatrix(); // 시계
	glLineWidth(2);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.70, 0.60, 0.0);
	glVertex3f(-0.60, 0.75, 0.0);
	glVertex3f(-0.50, 0.60, 0.0);
	glVertex3f(-0.60, 0.75, 0.0);
	glEnd();
	glColor3f(1, 1, 1);
	glTranslatef(-0.6, 0.5, 0.0);
	glutSolidSphere(0.15, 30, 30);
	glPopMatrix();

	glPushMatrix(); // 시계 시침/분침/초침
	glColor3f(0.0, 0.0, 0.0);
	glLineWidth(10);
	glBegin(GL_LINE_STRIP);
	glVertex3f(-0.6, 0.63, 0.0);
	glVertex3f(-0.6, 0.50, 0.0);
	glVertex3f(-0.50, 0.50, 0.0);
	glEnd();
	glLineWidth(6);

	// 회전 적용 전 기준점 이동
	glTranslatef(-0.6, 0.5, 0.0); // 초침 회전의 중심으로 이동
	glRotatef(a, 0.0f, 0.0f, 1.0f); // 초침 회전

	// 초침 (회전한 후에 그리기)
	glBegin(GL_LINES);
	glVertex3f(0.0, 0.0, 0.0); // 회전 후 초침의 시작점 (기준점)
	glVertex3f(0.0, 0.12, 0.0); // 회전 후 초침의 끝점
	glEnd();
	glPopMatrix();

	if (b > 0 && times < 200) {
		glPushMatrix(); //말풍선
		glColor3f(0.8, 0.8, 0.8);
		glBegin(GL_POLYGON);
		glVertex3f(-1, 1, 0.0);
		glVertex3f(-1, 0.1, 0.0);
		glVertex3f(-0.8, 0.05, 0.0);
		glVertex3f(-0.6, -0.02, 0.0);
		glVertex3f(-0.4, -0.05, 0.0);
		glVertex3f(-0.15, -0.04, 0.0);
		glVertex3f(-0.07, -0.08, 0.0);
		glVertex3f(-0.04, -0.08, 0.0);
		glVertex3f(0, 0, 0.0);
		glVertex3f(0.2, 0.5, 0.0);
		glVertex3f(0.3, 0.8, 0.0);
		glVertex3f(0.3, 1, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 우주
		glColor3f(0, 0, 0.0);
		glBegin(GL_POLYGON);
		glVertex3f(-1, 1, 0.0);
		glVertex3f(-1, 0.6, 0.0);
		glVertex3f(0.235, 0.6, 0.0);
		glVertex3f(0.3, 0.8, 0.0);
		glVertex3f(0.3, 1, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 지구
		glColor3f(0, 0, 1);
		glTranslatef(-0, 0.8, 0.0);
		glutSolidSphere(0.12, 30, 30);
		glPopMatrix();

		glPushMatrix(); // 지구대륙 (초록색) 북쪽
		glColor3f(0, 1, 0.0);
		glTranslatef(0, 0.8, 0.0);
		glBegin(GL_POLYGON);
		glVertex3f(0.12, 0, 0.0);
		glVertex3f(0.07, -0.04, 0.0);
		glVertex3f(-0.03, 0.02, 0.0);
		glVertex3f(0.0, 0.03, 0.0);
		glVertex3f(0.03, 0.06, 0.0);
		glVertex3f(0.1, 0.076, 0.0);
		glVertex3f(0.11, 0.05, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 지구대륙 (초록색) 남쪽
		glColor3f(0, 1, 0.0);
		glTranslatef(-0, 0.8, 0.0);
		glBegin(GL_POLYGON);
		glVertex3f(0.0, -0.12, 0.0);
		glVertex3f(0.0, -0.06, 0.0);
		glVertex3f(-0.02, -0.04, 0.0);
		glVertex3f(-0.07, -0.05, 0.0);
		glVertex3f(-0.09, -0.04, 0.0);
		glVertex3f(-0.11, -0.01, 0.0);
		glVertex3f(-0.096, -0.08, 0.0);
		glVertex3f(-0.076, -0.1, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 얼굴
		glTranslatef(-0.6, 0.6, 0.0);
		glColor3f(1, 0.7, 0.8);
		glutSolidSphere(0.12, 30, 30);
		glPopMatrix();

		glPushMatrix(); // 왼쪽눈 (토끼)
		glLineWidth(2);
		glColor3f(0, 0, 0);
		glTranslatef(-0.6, 0.6, 0.0);
		glBegin(GL_LINE_STRIP);
		glVertex3f(-0.06, 0.02, 0.0);
		glVertex3f(-0.04, 0.04, 0.0);
		glVertex3f(-0.02, 0.02, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 오른쪽눈 (토끼)
		glLineWidth(2);
		glColor3f(0, 0, 0);
		glTranslatef(-0.6, 0.6, 0.0);
		glBegin(GL_LINE_STRIP);
		glVertex3f(0.04, 0.02, 0.0);
		glVertex3f(0.06, 0.04, 0.0);
		glVertex3f(0.08, 0.02, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 토끼 입
		glLineWidth(2);
		glColor3f(0, 0, 0);
		glTranslatef(-0.5, 0.6, 0.0);
		glBegin(GL_LINE_STRIP);
		glVertex3f(-0.18, -0.02, 0.0);
		glVertex3f(0, -0.02, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 토끼 오른쪽이빨
		glColor3f(1, 1, 1);
		glTranslatef(-0.52, 0.578, 0.0);
		glBegin(GL_POLYGON);
		glVertex3f(0.0, 0.0, 0.0);
		glVertex3f(-0.03, 0, 0.0);
		glVertex3f(-0.03, -0.05, 0.0);
		glVertex3f(0.0, -0.05, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 토끼 왼쪽이빨
		glColor3f(1, 1, 1);
		glTranslatef(-0.63, 0.578, 0.0);
		glBegin(GL_POLYGON);
		glVertex3f(0.0, 0.0, 0.0);
		glVertex3f(-0.03, 0, 0.0);
		glVertex3f(-0.03, -0.05, 0.0);
		glVertex3f(0.0, -0.05, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 토끼 왼쪽팔
		glColor3f(1, 0.7, 0.8);
		glTranslatef(-0.88, 0.67, 0.0);
		glRotatef(45, 0.0f, 0.0f, 1.0f);
		glBegin(GL_POLYGON);
		glVertex3f(-0.04, -0.14, 0.0);
		glVertex3f(-0.04, -0.33, 0.0);
		glVertex3f(0.04, -0.33, 0.0);
		glVertex3f(0.04, -0.14, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 토끼 오른쪽팔
		glColor3f(1, 0.7, 0.8);
		glTranslatef(-0.68, 0.32, 0.0);
		glRotatef(135, 0.0f, 0.0f, 1.0f);
		glBegin(GL_POLYGON);
		glVertex3f(-0.04, -0.14, 0.0);
		glVertex3f(-0.04, -0.35, 0.0);
		glVertex3f(0.04, -0.35, 0.0);
		glVertex3f(0.04, -0.14, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 토끼 왼쪽다리
		glColor3f(1, 0.7, 0.8);
		glTranslatef(-0.72, 0, 0.0);
		glRotatef(160, 0.0f, 0.0f, 1.0f);
		glBegin(GL_POLYGON);
		glVertex3f(-0.035, -0.14, 0.0);
		glVertex3f(-0.035, -0.30, 0.0);
		glVertex3f(0.035, -0.30, 0.0);
		glVertex3f(0.035, -0.14, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 토끼 오른쪽다리
		glColor3f(1, 0.7, 0.8);
		glTranslatef(-0.475, 0, 0.0);
		glRotatef(200, 0.0f, 0.0f, 1.0f);
		glBegin(GL_POLYGON);
		glVertex3f(-0.035, -0.14, 0.0);
		glVertex3f(-0.035, -0.30, 0.0);
		glVertex3f(0.035, -0.30, 0.0);
		glVertex3f(0.035, -0.14, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 왼쪽 귀
		glTranslatef(-0.68, 0.75, 0.0);
		glColor3f(1, 0.7, 0.8);
		glRotatef(-45, 0.0f, 0.0f, 1.0f);
		drawEllipse(0, 0, 0.08, 0.04, 100);
		glPopMatrix();

		glPushMatrix(); // 오른쪽 귀
		glTranslatef(-0.52, 0.75, 0.0);
		glColor3f(1, 0.7, 0.8);
		glRotatef(45, 0.0f, 0.0f, 1.0f);
		drawEllipse(0, 0, 0.08, 0.04, 100);
		glPopMatrix();

		glPushMatrix(); // 토끼 몸통
		glColor3f(1, 0.7, 0.8);
		glTranslatef(-0.6, 0.6, 0.0);
		glBegin(GL_POLYGON);
		glVertex3f(-0.07, -0.10, 0.0);
		glVertex3f(-0.07, -0.34, 0.0);
		glVertex3f(0.07, -0.34, 0.0);
		glVertex3f(0.07, -0.10, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 토끼 몸통 배
		glColor3f(1, 1, 1);
		glTranslatef(-0.6, 0.6, 0.0);
		glBegin(GL_POLYGON);
		glVertex3f(-0.04, -0.14, 0.0);
		glVertex3f(-0.04, -0.30, 0.0);
		glVertex3f(0.04, -0.30, 0.0);
		glVertex3f(0.04, -0.14, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 떡
		glTranslatef(-0.5, 0.6, 0.0);
		glColor3f(1, 0.5, 0);
		glRotatef(180, 0.0f, 0.0f, 1.0f);
		drawEllipse(0.2, -0.47, 0.07, 0.04, 100);
		drawEllipse(0.3, -0.47, 0.07, 0.04, 100);
		drawEllipse(0.4, -0.47, 0.07, 0.04, 100);
		drawEllipse(0.24, -0.41, 0.07, 0.04, 100);
		drawEllipse(0.36, -0.41, 0.07, 0.04, 100);
		glPopMatrix();

		glPushMatrix(); // 절구
		glColor3f(1, 0.9, 0.8);
		glTranslatef(-0.83, 0.15, 0.0);
		glRotatef(200, 0.0f, 0.0f, 1.0f);
		glBegin(GL_POLYGON);
		glVertex3f(-0.035, -0.14, 0.0);
		glVertex3f(-0.035, -0.43, 0.0);
		glVertex3f(0.035, -0.43, 0.0);
		glVertex3f(0.035, -0.14, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); //절구통
		glTranslatef(-0.9, 0.1, 0.0);
		glColor3f(0.3, 0.2, 0.18);
		glBegin(GL_POLYGON);
		glVertex3f(0, 0, 0.0);
		glVertex3f(0.1, 0, 0.0);
		glVertex3f(0.15, 0.23, 0.0);
		glVertex3f(-0.05, 0.23, 0.0);
		glEnd();
		glPopMatrix();
	}

	if (times > 200) {

		glPushMatrix(); //말풍선
		glColor3f(0.8, 0.8, 0.8);
		glBegin(GL_POLYGON);
		glVertex3f(-1, 1, 0.0);
		glVertex3f(-1, 0.1, 0.0);
		glVertex3f(-0.8, 0.05, 0.0);
		glVertex3f(-0.6, -0.02, 0.0);
		glVertex3f(-0.4, -0.05, 0.0);
		glVertex3f(-0.15, -0.04, 0.0);
		glVertex3f(-0.07, -0.08, 0.0);
		glVertex3f(-0.04, -0.08, 0.0);
		glVertex3f(0, 0, 0.0);
		glVertex3f(0.2, 0.5, 0.0);
		glVertex3f(0.3, 0.8, 0.0);
		glVertex3f(0.3, 1, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 문자 H (HOW?의 H)
		glLineWidth(4);
		glColor3f(0, 0, 0);
		glTranslatef(-0.8, 0.1, 0.0);
		glBegin(GL_LINES);
		glVertex3f(0.0, 0.0, 0.0);
		glVertex3f(0.0, 0.2, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 문자 H (HOW?의 H)
		glLineWidth(4);
		glColor3f(0, 0, 0);
		glTranslatef(-0.8, 0.1, 0.0);
		glBegin(GL_LINES);
		glVertex3f(0.0, 0.1, 0.0);
		glVertex3f(0.1, 0.1, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // 문자 H (HOW?의 H)
		glLineWidth(4);
		glColor3f(0, 0, 0);
		glTranslatef(-0.8, 0.1, 0.0);
		glBegin(GL_LINES);
		glVertex3f(0.1, 0.0, 0.0);
		glVertex3f(0.1, 0.2, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); //문자 O (HOW?의 O)
		glColor3f(0, 0, 0);
		glTranslatef(-0.48, 0.18, 0.0);
		glutSolidSphere(0.08, 30, 30);
		glPopMatrix();

		glPushMatrix(); //문자 W (HOW?의 W)
		glLineWidth(4);
		glColor3f(0, 0, 0);
		glTranslatef(-0.3, 0.3, 0.0);
		glBegin(GL_LINE_STRIP);
		glVertex3f(0.0, 0.0, 0.0);
		glVertex3f(0.03, -0.2, 0.0);
		glVertex3f(0.06, 0.0, 0.0);
		glVertex3f(0.09, -0.2, 0.0);
		glVertex3f(0.12, 0.0, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // ? (HOW?의 ?)
		glLineWidth(4);
		glColor3f(0, 0, 0);
		glTranslatef(0, 0.3, 0.0);
		glBegin(GL_LINE_STRIP);
		glVertex3f(-0.1, 0.0, 0.0);
		glVertex3f(-0.06, -0.05, 0.0);
		glVertex3f(-0.11, -0.1, 0.0);
		glVertex3f(-0.07, -0.14, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); // ?의 동그라미 (HOW?의 ?)6
		glColor3f(0, 0, 0);
		glTranslatef(-0.08, 0.12, 0.0);
		glutSolidSphere(0.025, 30, 30);
		glPopMatrix();

		if (times < 300) {
			glPushMatrix(); // 흰색전구
			glColor3f(0, 0, 0);
			glTranslatef(-0.47, 0.7, 0.0);
			glutSolidSphere(0.15, 30, 30);
			glPopMatrix();
		}
		if (times > 300) {
			glPushMatrix(); // 노랑전구
			glColor3f(1, 1, 0);
			glTranslatef(-0.47, 0.7, 0.0);
			glutSolidSphere(0.15, 30, 30);
			glPopMatrix();
		}
		glPushMatrix(); //전구상자
		glTranslatef(-0.65, 0.4, 0.0);
		glColor3f(0.3, 0.2, 0.18);
		glBegin(GL_POLYGON);
		glVertex3f(0, 0, 0.0);
		glVertex3f(0.35, 0, 0.0);
		glVertex3f(0.35, 0.15, 0.0);
		glVertex3f(0.0, 0.15, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); //윗전구상자
		glTranslatef(-0.6, 0.4, 0.0);
		glColor3f(0.3, 0.2, 0.18);
		glBegin(GL_POLYGON);
		glVertex3f(0, 0, 0.0);
		glVertex3f(0.25, 0, 0.0);
		glVertex3f(0.25, 0.2, 0.0);
		glVertex3f(0.0, 0.2, 0.0);
		glEnd();
		glPopMatrix();

		glPushMatrix(); //전구심
		glTranslatef(-0.49, 0.6, 0.0);
		glColor3f(1, 1, 1);
		glBegin(GL_POLYGON);
		glVertex3f(0, 0, 0.0);
		glVertex3f(0.04, 0, 0.0);
		glVertex3f(0.04, 0.06, 0.0);
		glVertex3f(0.0, 0.06, 0.0);
		glEnd();
		glPopMatrix();

	}

	glPushMatrix(); // 서랍
	glColor3f(0.0, 1.0, 0.0);
	glBegin(GL_POLYGON);
	glVertex3f(0.4, -1, 0.0);
	glVertex3f(0.4, -0.4, 0.0);
	glVertex3f(0.95, -0.4, 0.0);
	glVertex3f(0.95, -1, 0.0);
	glEnd();
	glPopMatrix();

	glPushMatrix(); // 서랍 윗손잡이
	glColor3f(1.0, 1.0, 0.0);
	glBegin(GL_POLYGON);
	glVertex3f(0.58, -0.6, 0.0);
	glVertex3f(0.58, -0.5, 0.0);
	glVertex3f(0.78, -0.5, 0.0);
	glVertex3f(0.78, -0.6, 0.0);
	glEnd();
	glPopMatrix();

	glPushMatrix(); // 서랍 아래손잡이
	glColor3f(1.0, 1.0, 0.0);
	glBegin(GL_POLYGON);
	glVertex3f(0.58, -0.85, 0.0);
	glVertex3f(0.58, -0.75, 0.0);
	glVertex3f(0.78, -0.75, 0.0);
	glVertex3f(0.78, -0.85, 0.0);
	glEnd();
	glPopMatrix();
	glFlush();
}
void Jin() {
	if (b < 0) {
		b = b + 0.01;
	}
	if (i == 0) {
		c = c + 1;
		if (c > 15) {
			i = 1;
		}
	}
	if (i == 1) {
		c = c - 1;
		if (c < -8) {
			i = 0;
		}
	}

	times = times + 1;

}
//김진우 소스코드 끝

//이주찬 소스코드 시작
void Rocket() {		//로켓

	if (ROK >= 1) {		// 로켓의 아랫부분 생성 (첫 번째 망치질)
		glPushMatrix();
		glTranslatef(0.0, 0.0, 0.0);
		glBegin(GL_POLYGON);
		glColor3f(1, 0, 0);
		glVertex3f(-0.13, -0.56, 0);
		glVertex3f(-0.23, -0.7, 0);
		glVertex3f(-0.16, -0.9, 0);
		glVertex3f(-0.1, -0.8, 0);
		glEnd();//left_leg

		glTranslatef(0.0, 0.0, 0.0);
		glBegin(GL_POLYGON);
		glColor3f(1, 0, 0);
		glVertex3f(0.33, -0.56, 0);
		glVertex3f(0.43, -0.7, 0);
		glVertex3f(0.37, -0.9, 0);
		glVertex3f(0.3, -0.8, 0);
		glEnd();//right_leg

		glTranslatef(0.0, 0.0, 0.0);
		glBegin(GL_POLYGON);
		glColor3f(1, 0, 0);
		glVertex3f(0.05, -0.75, 0);
		glVertex3f(0.1, -0.6, 0);
		glVertex3f(0.15, -0.75, 0);
		glVertex3f(0.1, -0.9, 0);
		glEnd();
		glPopMatrix();
	}

	if (ROK >= 3) {		// 로켓의 중간과 아랫부분 생성 (두 번째 망치질)
		glPushMatrix();


		glBegin(GL_POLYGON);
		glColor3f(1, 1, 1);
		glVertex3f(-0.1, 0, 0);
		glVertex3f(-0.15, -0.4, 0);
		glVertex3f(-0.1, -0.8, 0);
		glVertex3f(0.3, -0.8, 0);
		glVertex3f(0.35, -0.4, 0);
		glVertex3f(0.3, 0, 0);
		glEnd(); //rocket_body

		glColor3f(0, 0, 0);
		glTranslatef(0.1, -0.2, 0.0);
		glutSolidSphere(0.13, 100, 100); //rocket_window1

		glColor3f(0.7, 0.7, 1);
		glutSolidSphere(0.1, 100, 100); //rocket_window2

		glTranslatef(-0.1, 0.2, 0.0);
		glBegin(GL_POLYGON);
		glColor3f(1, 0, 0);
		glVertex3f(-0.13, -0.56, 0);
		glVertex3f(-0.23, -0.7, 0);
		glVertex3f(-0.16, -0.9, 0);
		glVertex3f(-0.1, -0.8, 0);
		glEnd();//left_leg

		glTranslatef(0.0, 0.0, 0.0);
		glBegin(GL_POLYGON);
		glColor3f(1, 0, 0);
		glVertex3f(0.33, -0.56, 0);
		glVertex3f(0.43, -0.7, 0);
		glVertex3f(0.37, -0.9, 0);
		glVertex3f(0.3, -0.8, 0);
		glEnd();//right_leg

		glTranslatef(0.0, 0.0, 0.0);
		glBegin(GL_POLYGON);
		glColor3f(1, 0, 0);
		glVertex3f(0.05, -0.75, 0);
		glVertex3f(0.1, -0.6, 0);
		glVertex3f(0.15, -0.75, 0);
		glVertex3f(0.1, -0.9, 0);
		glEnd();
		glPopMatrix();
	}

	if (ROK >= 5) {		// 로켓 전체 생성 (세 번째 망치질)
		glPushMatrix();
		glColor3f(1, 0, 0);
		glBegin(GL_POLYGON);
		glVertex3f(0.1, 0.4, 0);
		glVertex3f(-0.1, 0, 0);
		glVertex3f(0.3, 0, 0);
		glEnd(); //rocket_head


		glBegin(GL_POLYGON);
		glColor3f(1, 1, 1);
		glVertex3f(-0.1, 0, 0);
		glVertex3f(-0.15, -0.4, 0);
		glVertex3f(-0.1, -0.8, 0);
		glVertex3f(0.3, -0.8, 0);
		glVertex3f(0.35, -0.4, 0);
		glVertex3f(0.3, 0, 0);
		glEnd(); //rocket_body

		glColor3f(0, 0, 0);
		glTranslatef(0.1, -0.2, 0.0);
		glutSolidSphere(0.13, 100, 100); //rocket_window1

		glColor3f(0.7, 0.7, 1);
		glutSolidSphere(0.1, 100, 100); //rocket_window2

		glTranslatef(-0.1, 0.2, 0.0);
		glBegin(GL_POLYGON);
		glColor3f(1, 0, 0);
		glVertex3f(-0.13, -0.56, 0);
		glVertex3f(-0.23, -0.7, 0);
		glVertex3f(-0.16, -0.9, 0);
		glVertex3f(-0.1, -0.8, 0);
		glEnd();//left_leg

		glTranslatef(0.0, 0.0, 0.0);
		glBegin(GL_POLYGON);
		glColor3f(1, 0, 0);
		glVertex3f(0.33, -0.56, 0);
		glVertex3f(0.43, -0.7, 0);
		glVertex3f(0.37, -0.9, 0);
		glVertex3f(0.3, -0.8, 0);
		glEnd();//right_leg

		glTranslatef(0.0, 0.0, 0.0);
		glBegin(GL_POLYGON);
		glColor3f(1, 0, 0);
		glVertex3f(0.05, -0.75, 0);
		glVertex3f(0.1, -0.6, 0);
		glVertex3f(0.15, -0.75, 0);
		glVertex3f(0.1, -0.9, 0);
		glEnd();
		glPopMatrix();
	}

}
void Desk() {		//작업장
	glPushMatrix();
	glColor3f(1, 1, 1);
	glBegin(GL_POLYGON);	 //작업장 왼쪽 기둥(사각형)
	glVertex3f(-0.9, -0.9, 0);
	glVertex3f(-0.9, 0.6, 0);
	glVertex3f(-0.83, 0.6, 0);
	glVertex3f(-0.83, -0.9, 0);
	glEnd();

	glBegin(GL_POLYGON);	//작업장 오른쪽 기둥(사각형)
	glVertex3f(0.6, -0.9, 0);
	glVertex3f(0.6, 0.6, 0);
	glVertex3f(0.53, 0.6, 0);
	glVertex3f(0.53, -0.9, 0);
	glEnd();

	glBegin(GL_POLYGON);	//작업장 천장(삼각형)
	glVertex3f(-0.9, 0.6, 0);
	glVertex3f(-0.1, 0.9, 0);
	glVertex3f(0.6, 0.6, 0);
	glEnd();
	glPopMatrix();
}
void Moon() {		//해와 달

	glPushMatrix();
	if (UP == FALSE) {		//해가 떨어지는 중
		glColor3f(1, 0 + Mcolor, 0);
		glTranslatef(0.8, 0.8 - updown, 0.0);
		glutSolidSphere(0.13, 100, 100);
	}

	if (UP == TRUE) {		//달이 떠오르는 중
		glColor3f(1, 0 + Mcolor, 0);
		glTranslatef(0.8, -2 + updown, 0.0);
		glutSolidSphere(0.13, 100, 100);
	}
	glPopMatrix();

}
void BG() {		//배경
	glPushMatrix();
	glColor3f(0.3 - BGC, 0.5 - BGC, 0.9 - BGC);		//처음엔 낮이었다가 점점 밤이 됨
	glBegin(GL_POLYGON);
	glVertex3f(-1, -1, 0);
	glVertex3f(-1, 1, 0);
	glVertex3f(1, 1, 0);
	glVertex3f(1, -1, 0);
	glEnd();
	glPopMatrix();

}
void Man() {
	glPushMatrix();
	glColor3f(1, 0.8, 0.6);
	glTranslatef(-0.55, -0.4, 0.0);
	glRotatef(-30 + eye, 0, 0, 1);	//로켓의 높이에 따라 눈을 듬
	glutSolidSphere(0.1, 100, 100); //머리

	glColor3f(0.0, 0.0, 0.0);
	glTranslatef(0.05, 0.02, 0.0);
	glutSolidSphere(0.015, 100, 100); //눈
	glPopMatrix();

	glPushMatrix();
	glColor3f(0.0, 0.5, 0.0);
	glTranslatef(-0.55, -0.6, 0.0);
	glBegin(GL_POLYGON);
	glVertex3f(-0.1, -0.15, 0);
	glVertex3f(-0.1, 0.1, 0);
	glVertex3f(0.1, 0.1, 0);
	glVertex3f(0.1, -0.15, 0);
	glEnd(); //상의

	glColor3f(0.6, 0.6, 0.6);
	glTranslatef(0.0, -0.2, 0.0);
	glBegin(GL_POLYGON);
	glVertex3f(-0.1, 0.1, 0);
	glVertex3f(0.1, 0.1, 0);
	glVertex3f(0.1, -0.05, 0);
	glVertex3f(0.04, -0.05, 0);
	glVertex3f(0.00, 0.0, 0);
	glVertex3f(-0.04, -0.05, 0);
	glVertex3f(-0.1, -0.05, 0);
	glEnd(); //하의

	glColor3f(0.0, 0.0, 0.0);
	glTranslatef(0.04, -0.05, 0.0);
	glBegin(GL_POLYGON);
	glVertex3f(0.0, 0.0, 0);
	glVertex3f(0.06, 0.0, 0);
	glVertex3f(0.1, -0.05, 0);
	glVertex3f(0.0, -0.05, 0); //오른쪽 신발
	glEnd();

	glColor3f(0.0, 0.0, 0.0);
	glTranslatef(-0.14, 0.0, 0.0);
	glBegin(GL_POLYGON);
	glVertex3f(0.0, 0.0, 0);
	glVertex3f(0.06, 0.0, 0);
	glVertex3f(0.1, -0.05, 0);
	glVertex3f(0.0, -0.05, 0); //왼쪽 신발
	glEnd();
	glPopMatrix();

	if (hmO == TRUE) {		//망치질 하는중


		glColor3f(0.0, 0.5, 0.0);
		glTranslatef(-0.75, -0.8, 0.0);
		glBegin(GL_POLYGON);		//왼쪽 팔
		glVertex3f(0.1, 0.3, 0);
		glVertex3f(0.1, 0.2, 0);
		glVertex3f(0.0, 0.1, 0);
		glVertex3f(0.0, 0.2, 0);
		glEnd();

		glColor3f(1, 0.8, 0.6);
		glTranslatef(0.0, 0.15, 0.0);
		glutSolidSphere(0.05, 100, 100); //왼쪽 손


		if (arms == 0) {
			glColor3f(0.0, 0.5, 0.0);
			glTranslatef(0.4, -0.15, 0.0);
			glBegin(GL_POLYGON);		//오른쪽 팔
			glVertex3f(-0.1, 0.3, 0);
			glVertex3f(-0.1, 0.2, 0);
			glVertex3f(0.0, 0.1 + arm, 0);
			glVertex3f(0.0, 0.2 + arm, 0);
			glEnd();
		}

		if (hm % 2 == 0) {		//망치를 내리침
			glColor3f(1, 0.8, 0.6);
			glTranslatef(0.0, 0.15 + arm, 0.0);
			glRotatef(0 - hammer, 0, 0, 1);
			glutSolidSphere(0.05, 100, 100); //오른쪽 손
		}
		else if (hm % 2 == 1) {		//망치를 들어올림
			glColor3f(1, 0.8, 0.6);
			glTranslatef(0.0, 0.15 + arm, 0.0);
			glRotatef(-40 + hammer, 0, 0, 1);
			glutSolidSphere(0.05, 100, 100); //오른쪽 손
		}


		glPushMatrix();
		glColor3f(0.6, 0.3, 0.1);
		glTranslatef(0.0, 0.08, 0.0);
		glRotatef(20, 0, 0, -1);
		glBegin(GL_POLYGON);	//망치 손잡이 
		glVertex3f(0.0, 0.1, 0);
		glVertex3f(0.05, 0.1, 0);
		glVertex3f(0.05, -0.1, 0);
		glVertex3f(0.0, -0.1, 0);
		glEnd();

		glColor3f(0.6, 0.6, 0.6);
		glTranslatef(0.0, 0.075, 0.0);
		glBegin(GL_POLYGON);	//망치 머리
		glVertex3f(-0.05, 0.01, 0);
		glVertex3f(0.1, 0.01, 0);
		glVertex3f(0.1, -0.05, 0);
		glVertex3f(-0.05, -0.05, 0);
		glEnd();
		glPopMatrix();
	}
	if (hmO == FALSE) {		//망치질 끝
		glPushMatrix();
		glColor3f(0.0, 0.5, 0.0);
		glTranslatef(-0.75, -0.8, 0.0);
		glBegin(GL_POLYGON);		//왼쪽 팔
		glVertex3f(0.1, 0.3, 0);
		glVertex3f(0.1, 0.2, 0);
		glVertex3f(0.0, 0.1 + arm2, 0);		//팔을 듬
		glVertex3f(0.0, 0.2 + arm2, 0);
		glEnd();

		glColor3f(1, 0.8, 0.6);
		glTranslatef(0.0, 0.15 + arm2, 0.0);	//손을 듬
		glutSolidSphere(0.05, 100, 100); //왼쪽 손
		glPopMatrix();

		glPushMatrix();
		glColor3f(0.0, 0.5, 0.0);
		glTranslatef(-0.35, -0.8, 0.0);
		glBegin(GL_POLYGON);		//오른쪽 팔
		glVertex3f(-0.1, 0.3, 0);
		glVertex3f(-0.1, 0.2, 0);
		glVertex3f(0.0, 0.1 + arm2, 0);		//팔을 듬
		glVertex3f(0.0, 0.2 + arm2, 0);
		glEnd();

		glColor3f(1, 0.8, 0.6);
		glTranslatef(0.0, 0.15 + arm2, 0.0);	//손을 듬
		glutSolidSphere(0.05, 100, 100); //오른쪽 손
		glPopMatrix();
	}
}
void ChanDisplay() {	//이주찬의 화면세팅

	BG();
	Moon();
	Desk();
	Rocket();
	Man();

}
void Chan() {	//이주찬의 타이머 세팅
	updown += 0.012;	//해와 달이 움직이는 속도
	hammer += 1;	//망치를 움직이는 각도
	if ((hm == 2 && eye <= 15) || (hm == 4 && eye <= 30))eye += 1;	//눈을 위로 드는 각도 

	if (hammer >= 40) {		//망치 타이머
		hm += 1;	//망치를 움직이는 횟수
		hammer = 0;		//망치 타이머 값 초기화
		ROK += 1;	// 망치질 한 번에 로켓 값 증가
	}

	if (hm > 4) {
		hmO = FALSE;	//망치질 끝
	}

	if (updown >= 1.4) UP = TRUE;	// 해와 달 이동 값

	if (updown >= 2.8) updown = 2.8;	// 떠오른 달 위치 고정

	if (hmO == TRUE && (ROK == 1 && arm < 0.1) || (ROK == 3 && arm < 0.2))arm += 0.003;	//로켓이 생성됨에 따라 팔 높이 증가

	if (hmO == FALSE && arm2 < 0.2) arm2 += 0.005;	//로켓 완성 후 만세

	if (Mcolor < 1)Mcolor += 0.005;	//	해와 달 바꾸기

	if (BGC < 0.4)BGC += 0.002;	//배경 색 변경 낮 -> 밤

}
//이주찬 소스코드 끝

//김민수 소스코드 시작
void incrementRectangles(int value) {
	if (createRectangles < 3) {
		createRectangles++;  // 네모난 그림을 하나씩 나타냄
	}
	glutPostRedisplay();  // 화면 갱신
}
void startRectangleCreation() {
	// 첫 번째 층 (1초 뒤)
	if (createRectangles == 0) {
		glutTimerFunc(1000, incrementRectangles, 0);  // 1초 뒤에 첫 번째 층
	}

	// 두 번째 층 (첫 번째 층 이후 0.5초 뒤)
	if (createRectangles == 1) {
		glutTimerFunc(500, incrementRectangles, 0);  // 0.4초 뒤에 두 번째 층
	}

	// 세 번째 층 (두 번째 층 이후 0.5초 뒤)
	if (createRectangles == 2) {
		glutTimerFunc(500, incrementRectangles, 0);  // 0.4초 뒤에 세 번째 층
	}
}
void drawRectangles() {
	float baseWidth = 0.2f;  // 네모난 그림의 기본 너비
	float baseHeight = 0.1f / 3.0f;  // 네모난 그림의 기본 높이를 3분의 1로 설정

	// 네모난 그림 색상 통일 (가장 아래 색상으로 설정)
	glColor3f(0.6f, 0.2f, 0.2f);  // 붉은 색

	if (createRectangles >= 1) {
		// 첫 번째 층 (가장 큰 직사각형)
		glPushMatrix();
		glBegin(GL_POLYGON);
		glVertex3f(-baseWidth, -0.66f, 0.0f);  // 땅과 맞닿게 설정
		glVertex3f(baseWidth, -0.66f, 0.0f);
		glVertex3f(baseWidth, -0.66f + baseHeight, 0.0f);  // 높이만큼 올려서 그리기
		glVertex3f(-baseWidth, -0.66f + baseHeight, 0.0f);
		glEnd();
		glPopMatrix();
	}

	if (createRectangles >= 2) {
		// 두 번째 층 (첫 번째 층보다 작음)
		float newWidth = baseWidth * 0.8f;
		float newHeight = baseHeight * 0.8f;  // 높이도 비례적으로 줄임

		glPushMatrix();
		glBegin(GL_POLYGON);
		glVertex3f(-newWidth, -0.66f + baseHeight, 0.0f);  // 첫 번째 층 위에 올리기
		glVertex3f(newWidth, -0.66f + baseHeight, 0.0f);
		glVertex3f(newWidth, -0.66f + baseHeight + newHeight, 0.0f);  // 높이만큼 올려서 그리기
		glVertex3f(-newWidth, -0.66f + baseHeight + newHeight, 0.0f);
		glEnd();
		glPopMatrix();
	}

	if (createRectangles >= 3) {
		// 세 번째 층 (두 번째 층보다 더 작음)
		float newWidth = baseWidth * 0.6f;
		float newHeight = baseHeight * 0.6f;  // 높이도 비례적으로 줄임

		glPushMatrix();
		glBegin(GL_POLYGON);
		glVertex3f(-newWidth, -0.66f + baseHeight + newHeight, 0.0f);  // 두 번째 층 위에 올리기
		glVertex3f(newWidth, -0.66f + baseHeight + newHeight, 0.0f);
		glVertex3f(newWidth, -0.66f + baseHeight + 2 * newHeight, 0.0f);  // 높이만큼 올려서 그리기
		glVertex3f(-newWidth, -0.66f + baseHeight + 2 * newHeight, 0.0f);
		glEnd();
		glPopMatrix();
	}
}

void incrementTriangle(int value) {
	if (createTriangle == 0) {
		createTriangle = 1;
	}
	glutPostRedisplay();
}
void startTriangleCreation() {

	if (createTriangle == 0) {
		glutTimerFunc(3000, incrementTriangle, 0);
	}
}
void drawReverseTriangle() {
	if (createTriangle == 1 && createRectangles >= 3) {  // 세 번째 발판이 생성된 후 역삼각형 생성
		glPushMatrix();

		glColor3f(0.0f, 0.0f, 1.0f);  // 파란색

		// 역삼각형을 세 번째 발판 위로 이동
		glBegin(GL_TRIANGLES);
		glVertex3f(-0.1f, yReverseTriangle, 0.0f);  // 왼쪽
		glVertex3f(0.1f, yReverseTriangle, 0.0f);   // 오른쪽
		glVertex3f(0.0f, yReverseTriangle + 0.1f, 0.0f); // 위쪽 (높이를 주어 역삼각형 모양)
		glEnd();

		glPopMatrix();
	}
}

void incrementRectangleOnTriangle(int value) {
	if (createRectangleOnTriangle == 0) {
		createRectangleOnTriangle = 1;
	}
	glutPostRedisplay();
}
void startRectangleOnTriangleCreation() {

	if (createRectangleOnTriangle == 0 && createTriangle == 1) {
		glutTimerFunc(10, incrementRectangleOnTriangle, 0);
	}
}
void drawRectangleOnTriangle() {
	if (createRectangleOnTriangle == 1 && createTriangle == 1) {
		glPushMatrix();

		glColor3f(0.0f, 0.0f, 0.5f);


		glBegin(GL_POLYGON);
		glVertex3f(-0.05f, yRectangleOnTriangle, 0.0f);  // 아래 왼쪽
		glVertex3f(0.05f, yRectangleOnTriangle, 0.0f);   // 아래 오른쪽
		glVertex3f(0.05f, yRectangleOnTriangle + 0.1f + 0.2f, 0.0f); // 위 오른쪽 (세로로 긴 높이)
		glVertex3f(-0.05f, yRectangleOnTriangle + 0.1f + 0.2f, 0.0f); // 위 왼쪽
		glEnd();

		glPopMatrix();
	}
}


void incrementTriangleOnRectangle(int value) {
	if (createTriangleOnRectangle == 0) {
		createTriangleOnRectangle = 1;  // 삼각형을 생성하도록 상태 변경
	}
	glutPostRedisplay();  // 화면 갱신
}
void startTriangleOnRectangleCreation() {
	// 2초 뒤에 삼각형을 생성하도록 타이머 설정
	if (createTriangleOnRectangle == 0 && createRectangleOnTriangle == 1) {
		glutTimerFunc(10, incrementTriangleOnRectangle, 0);  // 500ms 뒤에 삼각형 생성
	}
}
void drawTriangleOnRectangle() {
	if (createTriangleOnRectangle == 1 && createRectangleOnTriangle == 1) {
		glPushMatrix();

		glColor3f(1.0f, 1.0f, 1.0f);  // 

		// 사각형 위에 삼각형을 그리기
		glBegin(GL_TRIANGLES);
		glVertex3f(-0.05f, yTriangleOnRectangle, 0.0f);  // 삼각형 왼쪽
		glVertex3f(0.05f, yTriangleOnRectangle, 0.0f);   // 삼각형 오른쪽
		glVertex3f(0.0f, yTriangleOnRectangle + 0.1f, 0.0f); // 삼각형 위쪽
		glEnd();

		glPopMatrix();
	}
}


void drawGround() {
	glPushMatrix();
	glColor3f(0.25f, 0.15f, 0.2f);  // Darker earthy color to match mountain shades
	glBegin(GL_POLYGON);
	glVertex3f(-1.0f, -1.0f, 0.0f);
	glVertex3f(1.0f, -1.0f, 0.0f);
	glVertex3f(1.0f, -0.66f, 0.0f);
	glVertex3f(-1.0f, -0.66f, 0.0f);
	glEnd();
	glPopMatrix();

	// Background Mountain Layer
	glPushMatrix();
	glColor3f(0.18f, 0.12f, 0.28f);  // Dark navy-blue color for distant mountains

	// Background Mountain 1
	glBegin(GL_POLYGON);
	glVertex3f(-1.2f, -0.66f, 0.0f);
	glVertex3f(-0.9f, 0.3f, 0.0f);
	glVertex3f(-0.6f, -0.66f, 0.0f);
	glEnd();

	// Background Mountain 2
	glBegin(GL_POLYGON);
	glVertex3f(-0.5f, -0.66f, 0.0f);
	glVertex3f(0.0f, 0.5f, 0.0f);
	glVertex3f(0.5f, -0.66f, 0.0f);
	glEnd();

	// Background Mountain 3
	glBegin(GL_POLYGON);
	glVertex3f(0.3f, -0.66f, 0.0f);
	glVertex3f(0.8f, 0.4f, 0.0f);
	glVertex3f(1.2f, -0.66f, 0.0f);
	glEnd();

	glPopMatrix();
}

// 별 구조체 정의
struct Star {
	float x, y, alpha;  // 별의 좌표와 투명도
	float lifetime;      // 별의 생명 주기 (사라지는 시간)
};

std::vector<Star> stars;  // 별을 저장할 벡터
unsigned int lastTime = std::time(0);  // 마지막 업데이트 시간

// 별 업데이트 함수
void updateStars() {
	unsigned int currentTime = std::time(0);  // 현재 시간

	// 일정 시간마다 별을 추가 (예: 1초마다 새로운 별을 추가)
	if (currentTime - lastTime >= 1) {
		Star newStar;
		newStar.x = (rand() % 100 - 50) / 100.0f;  // -0.5 ~ 0.5 범위의 랜덤 x
		newStar.y = (rand() % 100 - 50) / 100.0f;  // -0.5 ~ 0.5 범위의 랜덤 y
		newStar.alpha = 1.0f;  // 새로 생성된 별은 완전히 보임
		newStar.lifetime = 5.0f;

		stars.push_back(newStar);
		lastTime = currentTime;  // 마지막 업데이트 시간 갱신
	}

	// 별의 생명 주기에 따라 점차 사라지도록 처리
	for (auto& star : stars) {
		if (star.lifetime > 0) {
			star.lifetime -= 0.1f;  // 0.1초마다 별의 생명 주기를 감소
			star.alpha = star.lifetime / 5.0f;  // 남은 시간에 비례해 투명도 조정
		}
	}

	// 사라진 별은 벡터에서 제거
	stars.erase(
		std::remove_if(stars.begin(), stars.end(), [](const Star& s) { return s.lifetime <= 0; }),
		stars.end());
}


void drawStars() {
	srand(time(NULL));
	int numStars = 50;
	glPointSize(2.0f);  // 별 크기 설정
	glBegin(GL_POINTS);
	for (int i = 0; i < numStars; i++) {
		float x = (rand() % 2000 - 1000) / 1000.0f;  // -1.0 ~ 1.0 범위로 무작위 좌표
		float y = (rand() % 1000) / 500.0f;          // 상부쪽 y 값 무작위 좌표
		glColor3f(1.0f, 1.0f, 1.0f);
		glVertex3f(x, y, 0.0f);
	}
	glEnd();
}

/*struct Star {
	float x, y, alpha;  // 별의 좌표와 투명도
	float lifetime;      // 별의 생명 주기 (사라지는 시간)
};

std::vector<Star> stars;  // 별을 저장할 벡터
unsigned int lastTime = std::time(0);  // 마지막 업데이트 시간

// 별 업데이트 함수
void updateStars() {
	unsigned int currentTime = std::time(0);  // 현재 시간

	// 일정 시간마다 별을 추가 (예: 1초마다 새로운 별을 추가)
	if (currentTime - lastTime >= 1) {
		Star newStar;
		newStar.x = (rand() % 200 - 100) / 100.0f;  // -1.0 ~ 1.0 범위의 랜덤 x
		newStar.y = (rand() % 200 - 100) / 100.0f;  // -1.0 ~ 1.0 범위의 랜덤 y
		newStar.alpha = 1.0f;  // 새로 생성된 별은 완전히 보임
		newStar.lifetime = 5.0f;  // 별의 생명 주기는 5초

		stars.push_back(newStar);
		lastTime = currentTime;  // 마지막 업데이트 시간 갱신
	}

	// 별의 생명 주기에 따라 점차 사라지도록 처리
	for (auto& star : stars) {
		if (star.lifetime > 0) {
			star.lifetime -= 0.05f;  // 0.05초마다 별의 생명 주기를 감소
			star.alpha = star.lifetime / 5.0f;  // 남은 시간에 비례해 투명도 조정
		}
	}

	// 사라진 별은 벡터에서 제거
	stars.erase(
		std::remove_if(stars.begin(), stars.end(), [](const Star& s) { return s.lifetime <= 0; }),
		stars.end());
}


void drawStars() {
	glPushMatrix();
	for (const auto& star : stars) {
		glColor4f(1.0f, 1.0f, 1.0f, star.alpha);  // 별의 알파값을 적용

		glBegin(GL_POINTS);
		glVertex3f(star.x, star.y, 0.0f);  // 별 그리기
		glEnd();
	}
	glPopMatrix();
}*/

void drawMoon() {
	glPushMatrix();
	glColor3f(0.95f, 0.95f, 0.85f);
	glTranslatef(moonPosX, 0.8f, 0.0f);
	glutSolidSphere(0.15f, 50, 50);

	glColor3f(0.85f, 0.85f, 0.75f);

	// 첫 번째 크레이터 (상대적 위치)
	glPushMatrix();
	glTranslatef(-0.05f, 0.06f, 0.1f);
	glutSolidSphere(0.025f, 20, 20);
	glPopMatrix();

	/* 두 번째 크레이터(상대적 위치)
	glPushMatrix();
	glTranslatef(0.05f, -0.05f, 0.1f);  // 위치를 달의 다른 부분에 설정
	glutSolidSphere(0.02f, 20, 20);  // 두 번째 크레이터 그리기
	glPopMatrix();

	// 세 번째 크레이터
	glPushMatrix();
	glTranslatef(moonPosX + 0.03f, 0.05f, 0.1f);  // 달과 함께 이동
	glutSolidSphere(0.015f, 20, 20);
	glPopMatrix();

	// 네 번째 크레이터
	glPushMatrix();
	glTranslatef(moonPosX - 0.02f, -0.06f, 0.1f);  // 달과 함께 이동
	glutSolidSphere(0.02f, 20, 20);
	glPopMatrix();
	*/

	glPopMatrix();
}

void drawMountains() {
	glPushMatrix();
	glColor3f(0.3f, 0.15f, 0.5f);  // Darker violet color for closer mountains

	// Mountain 1
	glPushMatrix();
	glColor3f(0.4f, 0.25f, 0.55f);  // Midnight blue color for mountain peaks

	// Mountain 1
	glBegin(GL_POLYGON);
	glVertex3f(-1.0f, -0.66f, 0.0f);
	glVertex3f(-0.8f, 0.2f, 0.0f);
	glVertex3f(-0.6f, -0.66f, 0.0f);
	glEnd();

	// Mountain 2
	glBegin(GL_POLYGON);
	glVertex3f(-0.7f, -0.66f, 0.0f);
	glVertex3f(-0.4f, 0.4f, 0.0f);
	glVertex3f(-0.1f, -0.66f, 0.0f);
	glEnd();

	// Mountain 3
	glBegin(GL_POLYGON);
	glVertex3f(0.0f, -0.66f, 0.0f);
	glVertex3f(0.3f, 0.3f, 0.0f);
	glVertex3f(0.6f, -0.66f, 0.0f);
	glEnd();

	// Mountain 4
	glBegin(GL_POLYGON);
	glVertex3f(0.5f, -0.66f, 0.0f);
	glVertex3f(0.8f, 0.5f, 0.0f);
	glVertex3f(1.0f, -0.66f, 0.0f);
	glEnd();

	glPopMatrix();
}

void drawHouse() {
	glPushMatrix();
	// Draw house base
	glColor3f(0.9f, 0.5f, 0.2f);
	glBegin(GL_POLYGON);
	glVertex3f(0.4f, -0.66f, 0.0f);
	glVertex3f(0.7f, -0.66f, 0.0f);
	glVertex3f(0.7f, -0.3f, 0.0f);
	glVertex3f(0.4f, -0.3f, 0.0f);
	glEnd();

	// Draw roof
	glColor3f(0.6f, 0.0f, 0.0f);
	glBegin(GL_POLYGON);
	glVertex3f(0.35f, -0.3f, 0.0f);
	glVertex3f(0.55f, -0.1f, 0.0f);
	glVertex3f(0.75f, -0.3f, 0.0f);
	glEnd();

	// Draw door
	glColor3f(0.3f, 0.2f, 0.1f);
	glBegin(GL_POLYGON);
	glVertex3f(0.52f, -0.66f, 0.0f);
	glVertex3f(0.58f, -0.66f, 0.0f);
	glVertex3f(0.58f, -0.45f, 0.0f);
	glVertex3f(0.52f, -0.45f, 0.0f);
	glEnd();

	// Draw window
	glColor3f(1.0f, 1.0f, 0.8f);
	glBegin(GL_POLYGON);
	glVertex3f(0.47f, -0.53f, 0.0f);
	glVertex3f(0.63f, -0.53f, 0.0f);
	glVertex3f(0.63f, -0.37f, 0.0f);
	glVertex3f(0.47f, -0.37f, 0.0f);
	glEnd();


	glColor3f(0.0f, 0.0f, 0.0f);
	glBegin(GL_LINES);
	glVertex3f(0.55f, -0.53f, 0.0f);
	glVertex3f(0.55f, -0.37f, 0.0f);
	glEnd();


	glBegin(GL_LINES);
	glVertex3f(0.47f, -0.45f, 0.0f);
	glVertex3f(0.63f, -0.45f, 0.0f);
	glEnd();

	glPopMatrix();
}

void MinDisplay() {
	glClearColor(bgColorR, bgColorG, bgColorB, 1.0f);
	drawGround();
	drawMountains();
	drawMoon();
	drawHouse();
	drawRectangles();
	drawReverseTriangle();
	drawRectangleOnTriangle();
	drawTriangleOnRectangle();
	drawStars();
}
void Min() {
	// 달이 오른쪽 끝에 도달하면 멈추게 설정
	if (moonPosX < 1.0f) {
		moonPosX += 0.016f;  // 2초 동안 1.6단위 이동 (1초에 0.8단위씩 이동)
	}

	// 달의 투명도 증가 (0에서 1로)
	if (moonAlpha < 1.0f) {
		moonAlpha += 0.01f;  // 투명도 증가
	}

	// 배경 색상 변화 (낮에서 밤으로)
	if (bgColorR > 0.0f) {
		bgColorR -= 0.01f;
		bgColorG -= 0.01f;
		bgColorB -= 0.01f;
	}
	// 달이 오른쪽 끝에 도달했을 때 네모난 그림들을 차례로 나타내기
	if (moonPosX >= 1.0f && createRectangles < 3) {
		createRectangles++;  // 네모난 그림을 하나씩 나타냄
	}
	startTriangleCreation();
	startRectangleOnTriangleCreation();
	startTriangleOnRectangleCreation();


	// 도형들이 위로 이동하도록 Y 값 갱신 (이 부분을 추가)
	if (createTriangleOnRectangle == 1) {
		if (yTriangleOnRectangle < 1.0f) {
			yTriangleOnRectangle += 0.005f;  // yTriangleOnRectangle을 서서히 위로
		}
	}

	if (createRectangleOnTriangle == 1) {
		if (yRectangleOnTriangle < 1.0f) {
			yRectangleOnTriangle += 0.005f;  // yRectangleOnTriangle을 서서히 위로
		}
	}

	if (createTriangle == 1) {
		if (yReverseTriangle < 1.0f) {
			yReverseTriangle += 0.005f;  // yReverseTriangle을 서서히 위로
		}
	}
}
//김민수 소스코드 끝

void mydisplay() {
	glClear(GL_COLOR_BUFFER_BIT);
	glViewport(0, 0, 720, 720);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	//TRUE, FALSE 사용하여 장면전환
	if (TimeJin == TRUE)JinDisplay();
	if (TimeChan == TRUE)ChanDisplay();
	if (TimeMin == TRUE)MinDisplay();
	glFlush();
}

void MyTimer(int Value) {	//장면 전환 방법을 생각해낸 사람: 이주찬
	TIME += 1;

	//김진우 장면
	if (0 < TIME && TIME <= 350) {
		TimeJin = TRUE;
		Jin();
	}
	else TimeJin = FALSE;	//본인의 시간이 아닐 시 FALSE

	//이주찬 장면
	if (350 < TIME && TIME <= 680) {
		TimeChan = TRUE;
		Chan();
	}
	else TimeChan = FALSE;

	//김민수 장면
	if (680 < TIME && TIME <= 1120) {
		TimeMin = TRUE;
		Min();
	}
	else TimeMin = FALSE;

	glutPostRedisplay();
	glutTimerFunc(30, MyTimer, 1);
}

int main(int argc, char* argv[]) {
	glutInit(&argc, argv);
	glutInitWindowSize(720, 720);
	glutCreateWindow("달토끼 떡을 찾아서");
	glutDisplayFunc(mydisplay);

	glutTimerFunc(30, MyTimer, 1);

	glutMainLoop();

	return 0;

}