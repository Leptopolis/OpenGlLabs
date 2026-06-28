#include <cstdio>
#include <GL/glut.h>
#include <math.h>
#include <cstdlib>
#include <ctime>

#define PI 3.14159265358979323846

// Глобальные переменные
bool isAnimating = true;
bool isNight = false;
float timeOfDay = 0.0f; // 0-360 градусов
float sunRadius = 8.0f;
bool showSun = true;

// ==================== РИСОВАНИЕ СЦЕНЫ ====================

void drawHouse() {
    // Стена
    glColor3f(0.8f, 0.6f, 0.4f);
    glBegin(GL_QUADS);
        glVertex2f(-3.0f, -4.0f);
        glVertex2f( 3.0f, -4.0f);
        glVertex2f( 3.0f,  0.0f);
        glVertex2f(-3.0f,  0.0f);
    glEnd();

    // Крыша
    glColor3f(0.6f, 0.2f, 0.1f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-4.0f, 0.0f);
        glVertex2f( 4.0f, 0.0f);
        glVertex2f( 0.0f, 4.0f);
    glEnd();

    // Дверь
    glColor3f(0.4f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(-0.8f, -4.0f);
        glVertex2f( 0.8f, -4.0f);
        glVertex2f( 0.8f, -2.0f);
        glVertex2f(-0.8f, -2.0f);
    glEnd();

    // Окно
    glColor3f(0.3f, 0.6f, 0.9f);
    glBegin(GL_QUADS);
        glVertex2f(-2.2f, -3.0f);
        glVertex2f(-1.0f, -3.0f);
        glVertex2f(-1.0f, -1.8f);
        glVertex2f(-2.2f, -1.8f);
    glEnd();

    // Рама
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
        glVertex2f(-1.6f, -3.0f);
        glVertex2f(-1.6f, -1.8f);
        glVertex2f(-2.2f, -2.4f);
        glVertex2f(-1.0f, -2.4f);
    glEnd();

    // Дымоход
    glColor3f(0.5f, 0.2f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(1.5f, 1.5f);
        glVertex2f(2.5f, 1.5f);
        glVertex2f(2.5f, 3.0f);
        glVertex2f(1.5f, 3.0f);
    glEnd();
}

void drawTrees() {
    for (int i = 0; i < 5; i++) {
        float x = -8.0f + i * 4.0f;
        if (fabs(x) < 4.5f) continue;
        
        // Ствол
        glColor3f(0.4f, 0.2f, 0.1f);
        glBegin(GL_QUADS);
            glVertex2f(x - 0.3f, -4.0f);
            glVertex2f(x + 0.3f, -4.0f);
            glVertex2f(x + 0.2f, -2.0f);
            glVertex2f(x - 0.2f, -2.0f);
        glEnd();

        // Крона (два треугольника)
        glColor3f(0.0f, 0.6f, 0.1f);
        glBegin(GL_TRIANGLES);
            glVertex2f(x - 1.5f, -2.0f);
            glVertex2f(x + 1.5f, -2.0f);
            glVertex2f(x, 1.0f);
        glEnd();
        
        glBegin(GL_TRIANGLES);
            glVertex2f(x - 1.2f, -0.5f);
            glVertex2f(x + 1.2f, -0.5f);
            glVertex2f(x, 1.8f);
        glEnd();
    }
}

void drawGround() {
    // Трава
    glColor3f(0.2f, 0.6f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(-10.0f, -5.0f);
        glVertex2f( 10.0f, -5.0f);
        glVertex2f( 10.0f, -4.0f);
        glVertex2f(-10.0f, -4.0f);
    glEnd();

    // Цветы
    glColor3f(1.0f, 0.8f, 0.0f);
    glPointSize(4.0f);
    glBegin(GL_POINTS);
        for (int i = 0; i < 30; i++) {
            float x = -9.0f + (rand() % 180) * 0.1f;
            float y = -4.8f + (rand() % 8) * 0.1f;
            glVertex2f(x, y);
        }
    glEnd();
    
    // Красные цветы
    glColor3f(1.0f, 0.0f, 0.0f);
    glBegin(GL_POINTS);
        for (int i = 0; i < 15; i++) {
            float x = -9.0f + (rand() % 180) * 0.1f;
            float y = -4.8f + (rand() % 8) * 0.1f;
            glVertex2f(x, y);
        }
    glEnd();
}

void drawSun(float angle) {
    float x = sunRadius * cos(angle * PI / 180.0f);
    float y = sunRadius * sin(angle * PI / 180.0f) + 2.0f;

    if (y < -5.0f) return;

    if (!isNight) {
        // Солнце
        glColor3f(1.0f, 0.8f, 0.0f);
        glBegin(GL_TRIANGLE_FAN);
            for (int i = 0; i <= 360; i += 10) {
                float rad = i * PI / 180.0f;
                glVertex2f(x + 1.2f * cos(rad), y + 1.2f * sin(rad));
            }
        glEnd();

        // Лучи
        glColor3f(1.0f, 0.9f, 0.3f);
        glLineWidth(2.0f);
        glBegin(GL_LINES);
            for (int i = 0; i < 360; i += 30) {
                float rad = i * PI / 180.0f;
                float r1 = 1.5f, r2 = 2.2f;
                glVertex2f(x + r1 * cos(rad), y + r1 * sin(rad));
                glVertex2f(x + r2 * cos(rad), y + r2 * sin(rad));
            }
        glEnd();
    } else {
        // Луна
        glColor3f(0.8f, 0.8f, 0.9f);
        glBegin(GL_TRIANGLE_FAN);
            for (int i = 0; i <= 360; i += 10) {
                float rad = i * PI / 180.0f;
                glVertex2f(x + 1.0f * cos(rad), y + 1.0f * sin(rad));
            }
        glEnd();
        
        // Серп луны
        glColor3f(0.1f, 0.1f, 0.15f);
        glBegin(GL_TRIANGLE_FAN);
            for (int i = 0; i <= 360; i += 10) {
                float rad = i * PI / 180.0f;
                glVertex2f(x + 0.6f * cos(rad) + 0.4f, y + 0.8f * sin(rad));
            }
        glEnd();

        // Звезды
        glColor3f(1.0f, 1.0f, 1.0f);
        glPointSize(2.0f);
        glBegin(GL_POINTS);
            for (int i = 0; i < 50; i++) {
                float sx = -9.0f + (rand() % 180) * 0.1f;
                float sy = 3.0f + (rand() % 50) * 0.1f;
                glVertex2f(sx, sy);
            }
        glEnd();
    }
}

// ==================== ОСНОВНАЯ ФУНКЦИЯ ОТРИСОВКИ ====================

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawGround();
    drawTrees();
    drawHouse();
    drawSun(timeOfDay);

    // Затемнение при ночи
    if (isNight) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.0f, 0.0f, 0.1f, 0.5f);
        glBegin(GL_QUADS);
            glVertex2f(-10.0f, -6.0f);
            glVertex2f( 10.0f, -6.0f);
            glVertex2f( 10.0f,  8.0f);
            glVertex2f(-10.0f,  8.0f);
        glEnd();
        glDisable(GL_BLEND);
    }

    glutSwapBuffers();
}

// ==================== КЛАВИАТУРА ====================

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case ' ': // Пробел - пауза
            isAnimating = !isAnimating;
            break;
        case 27: // ESC - выход
            exit(0);
            break;
    }
}

// ==================== ТАЙМЕР ====================

void timer(int value) {
    if (isAnimating) {
        timeOfDay += 0.5f;
        if (timeOfDay >= 360.0f) timeOfDay -= 360.0f;
        
        float y = sunRadius * sin(timeOfDay * PI / 180.0f) + 2.0f;
        isNight = (y < -2.0f);
    }
    
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// ==================== INIT ====================

void init() {
    glClearColor(0.3f, 0.5f, 0.8f, 1.0f);
    srand((unsigned)time(NULL));
}

// ==================== MAIN ====================

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Лабораторная №1: 2D анимация дня и ночи");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-10, 10, -6, 8);
    glMatrixMode(GL_MODELVIEW);

    init();
    
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, timer, 0);

    printf("\n========== УПРАВЛЕНИЕ ==========\n");
    printf("Пробел  - Пауза/Возобновление\n");
    printf("ESC     - Выход\n");
    printf("================================\n\n");

    glutMainLoop();
    return 0;
}