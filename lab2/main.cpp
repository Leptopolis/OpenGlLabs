// lab2.cpp
#include <GL/glut.h>
#include <math.h>
#include <cstdlib>
#include <ctime>
#include <cstdio>

#define PI 3.14159265358979323846

// ==================== ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ ====================

bool isAnimating = true;
bool isNight = false;
float timeOfDay = 0.0f;
float sunRadius = 8.0f;

// ==================== МАССИВЫ ВЕРШИН ДЛЯ РАЗНЫХ ОБЪЕКТОВ ====================

// Массив для стены дома (4 вершины)
GLfloat houseWall[] = {
    -3.0f, -4.0f, 0.0f,
     3.0f, -4.0f, 0.0f,
     3.0f,  0.0f, 0.0f,
    -3.0f,  0.0f, 0.0f
};

// Массив для крыши дома (3 вершины)
GLfloat houseRoof[] = {
    -4.0f,  0.0f, 0.0f,
     4.0f,  0.0f, 0.0f,
     0.0f,  4.0f, 0.0f
};

// Массив для двери (4 вершины)
GLfloat houseDoor[] = {
    -0.8f, -4.0f, 0.0f,
     0.8f, -4.0f, 0.0f,
     0.8f, -2.0f, 0.0f,
    -0.8f, -2.0f, 0.0f
};

// Массив для окна (4 вершины)
GLfloat houseWindow[] = {
    -2.2f, -3.0f, 0.0f,
    -1.0f, -3.0f, 0.0f,
    -1.0f, -1.8f, 0.0f,
    -2.2f, -1.8f, 0.0f
};

// Массив для земли (4 вершины)
GLfloat ground[] = {
    -10.0f, -5.0f, 0.0f,
     10.0f, -5.0f, 0.0f,
     10.0f, -4.0f, 0.0f,
    -10.0f, -4.0f, 0.0f
};

// ==================== ФУНКЦИЯ ДЛЯ РИСОВАНИЯ ДЕРЕВА (ЧЕРЕЗ МАССИВЫ) ====================

void drawTree(float x, float y) {
    // Создаем локальный массив для ствола
    GLfloat trunk[] = {
        x - 0.3f, y,     0.0f,
        x + 0.3f, y,     0.0f,
        x + 0.2f, y+2.0f, 0.0f,
        x - 0.2f, y+2.0f, 0.0f
    };
    
    // Создаем локальный массив для кроны 1
    GLfloat crown1[] = {
        x - 1.5f, y+2.0f, 0.0f,
        x + 1.5f, y+2.0f, 0.0f,
        x,        y+5.0f, 0.0f
    };
    
    // Создаем локальный массив для кроны 2
    GLfloat crown2[] = {
        x - 1.2f, y+3.5f, 0.0f,
        x + 1.2f, y+3.5f, 0.0f,
        x,        y+5.8f, 0.0f
    };
    
    glEnableClientState(GL_VERTEX_ARRAY);
    
    // Рисуем ствол
    glColor3f(0.4f, 0.2f, 0.1f);
    glVertexPointer(3, GL_FLOAT, 0, trunk);
    glDrawArrays(GL_QUADS, 0, 4);
    
    // Рисуем крону 1
    glColor3f(0.0f, 0.6f, 0.1f);
    glVertexPointer(3, GL_FLOAT, 0, crown1);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    
    // Рисуем крону 2
    glVertexPointer(3, GL_FLOAT, 0, crown2);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    
    glDisableClientState(GL_VERTEX_ARRAY);
}

// ==================== РИСОВАНИЕ ДОМА ЧЕРЕЗ МАССИВЫ ====================

void drawHouse() {
    glEnableClientState(GL_VERTEX_ARRAY);
    
    // Стена
    glColor3f(0.8f, 0.6f, 0.4f);
    glVertexPointer(3, GL_FLOAT, 0, houseWall);
    glDrawArrays(GL_QUADS, 0, 4);
    
    // Крыша
    glColor3f(0.6f, 0.2f, 0.1f);
    glVertexPointer(3, GL_FLOAT, 0, houseRoof);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    
    // Дверь
    glColor3f(0.4f, 0.2f, 0.1f);
    glVertexPointer(3, GL_FLOAT, 0, houseDoor);
    glDrawArrays(GL_QUADS, 0, 4);
    
    // Окно
    glColor3f(0.3f, 0.6f, 0.9f);
    glVertexPointer(3, GL_FLOAT, 0, houseWindow);
    glDrawArrays(GL_QUADS, 0, 4);
    
    glDisableClientState(GL_VERTEX_ARRAY);
}

// ==================== РИСОВАНИЕ ЗЕМЛИ ====================

void drawGround() {
    glColor3f(0.2f, 0.6f, 0.1f);
    glEnableClientState(GL_VERTEX_ARRAY);
    glVertexPointer(3, GL_FLOAT, 0, ground);
    glDrawArrays(GL_QUADS, 0, 4);
    glDisableClientState(GL_VERTEX_ARRAY);
}

// ==================== РИСОВАНИЕ ЦВЕТОВ ====================

void drawFlowers() {
    glPointSize(4.0f);
    
    // Желтые цветы
    glColor3f(1.0f, 0.8f, 0.0f);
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

// ==================== РИСОВАНИЕ СОЛНЦА/ЛУНЫ ====================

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
        
        // Лучи солнца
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
    drawFlowers();
    
    // Рисуем деревья
    float treePositions[] = {-8.0f, -5.0f, 5.0f, 8.0f};
    for (int i = 0; i < 4; i++) {
        // Пропускаем позиции, где должен быть дом
        if (treePositions[i] > -4.5f && treePositions[i] < 4.5f) continue;
        drawTree(treePositions[i], -4.0f);
    }
    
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
        case ' ': // Пробел
            isAnimating = !isAnimating;
            printf("Анимация: %s\n", isAnimating ? "ЗАПУЩЕНА" : "ОСТАНОВЛЕНА");
            break;
        case 27: // ESC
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
    glutCreateWindow("Лабораторная №2: Массивы вершин");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-10, 10, -6, 8);
    glMatrixMode(GL_MODELVIEW);

    init();
    
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(0, timer, 0);

    printf("\n========== УПРАВЛЕНИЕ ==========\n");
    printf("Пробел  - Пауза/Возобновление анимации\n");
    printf("ESC     - Выход\n");
    printf("================================\n\n");

    glutMainLoop();
    return 0;
}