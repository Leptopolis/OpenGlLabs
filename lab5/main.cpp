// lab5.cpp
#include <GL/glut.h>
#include <math.h>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <ctime>

#define PI 3.14159265358979323846

// ==================== ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ ====================

float rotationAngle = 0.0f;
float lightAngle = 0.0f;
float lightRadius = 5.0f;
bool isExpanded = false;
bool isTransparent = false;
bool isTextured = true;
bool isLightingOn = true;
bool isAnimating = true;

// ==================== СТРУКТУРЫ ДАННЫХ ====================

struct Vertex {
    float x, y, z;
};

struct Triangle {
    int v1, v2, v3;
    float centerX, centerY, centerZ;
};

std::vector<Vertex> vertices;
std::vector<Triangle> triangles;
bool isInitialized = false;

// Текстурные ID (для 6 разных текстур)
GLuint textureIDs[6];

// ==================== ИНИЦИАЛИЗАЦИЯ ИКОСАЭДРА ====================

void initIcosahedron() {
    if (isInitialized) return;
    
    float phi = (1.0f + sqrt(5.0f)) / 2.0f;
    float a = 1.2f;
    
    // 12 вершин икосаэдра
    vertices.push_back({-a,  phi,  0.0f});
    vertices.push_back({ a,  phi,  0.0f});
    vertices.push_back({-a, -phi,  0.0f});
    vertices.push_back({ a, -phi,  0.0f});
    vertices.push_back({0.0f, -a,  phi});
    vertices.push_back({0.0f,  a,  phi});
    vertices.push_back({0.0f, -a, -phi});
    vertices.push_back({0.0f,  a, -phi});
    vertices.push_back({ phi, 0.0f, -a});
    vertices.push_back({ phi, 0.0f,  a});
    vertices.push_back({-phi, 0.0f, -a});
    vertices.push_back({-phi, 0.0f,  a});

    // 20 треугольных граней
    int indices[20][3] = {
        {0, 11, 5}, {0, 5, 1}, {0, 1, 7}, {0, 7, 10}, {0, 10, 11},
        {1, 5, 9}, {5, 11, 4}, {11, 10, 2}, {10, 7, 6}, {7, 1, 8},
        {3, 9, 4}, {3, 4, 2}, {3, 2, 6}, {3, 6, 8}, {3, 8, 9},
        {4, 9, 5}, {2, 4, 11}, {6, 2, 10}, {8, 6, 7}, {9, 8, 1}
    };

    for (int i = 0; i < 20; i++) {
        Triangle tri;
        tri.v1 = indices[i][0];
        tri.v2 = indices[i][1];
        tri.v3 = indices[i][2];
        
        // Вычисляем центр грани
        tri.centerX = (vertices[tri.v1].x + vertices[tri.v2].x + vertices[tri.v3].x) / 3.0f;
        tri.centerY = (vertices[tri.v1].y + vertices[tri.v2].y + vertices[tri.v3].y) / 3.0f;
        tri.centerZ = (vertices[tri.v1].z + vertices[tri.v2].z + vertices[tri.v3].z) / 3.0f;
        
        triangles.push_back(tri);
    }
    
    isInitialized = true;
}

// ==================== НОРМАЛИЗАЦИЯ ====================

void normalize(float &x, float &y, float &z) {
    float len = sqrt(x*x + y*y + z*z);
    if (len > 0.0001f) {
        x /= len; y /= len; z /= len;
    }
}

// ==================== СОЗДАНИЕ ТЕКСТУР ====================

void createTexture(int index, int r1, int g1, int b1, int r2, int g2, int b2) {
    int size = 64;
    unsigned char* data = new unsigned char[size * size * 3];
    
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            int idx = (i * size + j) * 3;
            // Шахматный узор
            bool isColor1 = ((i / 8) + (j / 8)) % 2 == 0;
            if (isColor1) {
                data[idx] = r1; 
                data[idx+1] = g1; 
                data[idx+2] = b1;
            } else {
                data[idx] = r2; 
                data[idx+1] = g2; 
                data[idx+2] = b2;
            }
        }
    }
    
    glBindTexture(GL_TEXTURE_2D, textureIDs[index]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, size, size, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    
    delete[] data;
}

void initTextures() {
    glGenTextures(6, textureIDs);
    
    // 6 разных цветных текстур (шахматка)
    createTexture(0, 255, 50, 50, 200, 200, 200);   // Красный
    createTexture(1, 50, 255, 50, 200, 200, 200);   // Зеленый
    createTexture(2, 50, 50, 255, 200, 200, 200);   // Синий
    createTexture(3, 255, 255, 50, 200, 200, 200);  // Желтый
    createTexture(4, 255, 50, 255, 200, 200, 200);  // Пурпурный
    createTexture(5, 50, 255, 255, 200, 200, 200);  // Голубой
}

// ==================== РИСОВАНИЕ ФИГУРЫ С ТЕКСТУРАМИ ====================

void drawIcosahedron() {
    if (!isInitialized) initIcosahedron();

    glPushMatrix();
    glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);
    glRotatef(rotationAngle * 0.7f, 1.0f, 0.0f, 0.0f);

    float scale = 1.5f;
    float expand = isExpanded ? 2.0f : 1.0f;

    // Настройка материала (только если включено освещение)
    if (isLightingOn) {
        GLfloat matSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        GLfloat matShininess[] = { 50.0f };
        glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
        glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);
    }

    // Включаем прозрачность если нужно
    if (isTransparent) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
    }

    // Включаем текстуры если нужно
    if (isTextured) {
        glEnable(GL_TEXTURE_2D);
        // Режим модуляции - текстура смешивается с освещением
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    }

    // Рисуем каждую грань
    for (size_t i = 0; i < triangles.size(); i++) {
        Triangle &tri = triangles[i];
        
        // Координаты вершин с учетом раздвигания
        float v1x = vertices[tri.v1].x * scale + tri.centerX * expand * 0.4f;
        float v1y = vertices[tri.v1].y * scale + tri.centerY * expand * 0.4f;
        float v1z = vertices[tri.v1].z * scale + tri.centerZ * expand * 0.4f;
        
        float v2x = vertices[tri.v2].x * scale + tri.centerX * expand * 0.4f;
        float v2y = vertices[tri.v2].y * scale + tri.centerY * expand * 0.4f;
        float v2z = vertices[tri.v2].z * scale + tri.centerZ * expand * 0.4f;
        
        float v3x = vertices[tri.v3].x * scale + tri.centerX * expand * 0.4f;
        float v3y = vertices[tri.v3].y * scale + tri.centerY * expand * 0.4f;
        float v3z = vertices[tri.v3].z * scale + tri.centerZ * expand * 0.4f;

        // Вычисляем нормаль к грани
        float ax = v2x - v1x, ay = v2y - v1y, az = v2z - v1z;
        float bx = v3x - v1x, by = v3y - v1y, bz = v3z - v1z;
        float nx = ay * bz - az * by;
        float ny = az * bx - ax * bz;
        float nz = ax * by - ay * bx;
        normalize(nx, ny, nz);

        // Применяем текстуру (используем только для первых 6 граней)
        if (isTextured && i < 6) {
            glBindTexture(GL_TEXTURE_2D, textureIDs[i % 6]);
        }

        // Если прозрачность включена - используем альфа-канал
        if (isTransparent) {
            // Для текстурированных граней делаем их полупрозрачными
            if (isTextured && i < 6) {
                glColor4f(1.0f, 1.0f, 1.0f, 0.6f);
            } else {
                float r = 0.4f + 0.6f * fabs(nx);
                float g = 0.4f + 0.6f * fabs(ny);
                float b = 0.4f + 0.6f * fabs(nz);
                glColor4f(r, g, b, 0.6f);
            }
        } else {
            if (!isTextured || i >= 6) {
                float r = 0.4f + 0.6f * fabs(nx);
                float g = 0.4f + 0.6f * fabs(ny);
                float b = 0.4f + 0.6f * fabs(nz);
                glColor3f(r, g, b);
            } else {
                glColor3f(1.0f, 1.0f, 1.0f);
            }
        }

        glBegin(GL_TRIANGLES);
            glNormal3f(nx, ny, nz);
            
            // Для текстур задаем координаты
            if (isTextured && i < 6) {
                glTexCoord2f(0.0f, 0.0f);
                glVertex3f(v1x, v1y, v1z);
                glTexCoord2f(1.0f, 0.0f);
                glVertex3f(v2x, v2y, v2z);
                glTexCoord2f(0.5f, 1.0f);
                glVertex3f(v3x, v3y, v3z);
            } else {
                glVertex3f(v1x, v1y, v1z);
                glVertex3f(v2x, v2y, v2z);
                glVertex3f(v3x, v3y, v3z);
            }
        glEnd();

        // Отключаем текстуру для этой грани
        if (isTextured && i < 6) {
            // Не отключаем, чтобы не делать лишних вызовов
        }
    }

    if (isTextured) {
        glDisable(GL_TEXTURE_2D);
    }

    if (isTransparent) {
        glDepthMask(GL_TRUE);
        glDisable(GL_BLEND);
    }

    glPopMatrix();
}

// ==================== ОТРИСОВКА СЦЕНЫ ====================

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 1.0f, 0.1f, 30.0f);
    
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(6, 4, 8, 0, 0, 0, 0, 1, 0);

    // Настройка освещения
    if (isLightingOn) {
        glEnable(GL_LIGHTING);
        glEnable(GL_LIGHT0);
        
        // Позиция источника света (вращается вокруг фигуры)
        float lx = lightRadius * cos(lightAngle * PI / 180.0f);
        float lz = lightRadius * sin(lightAngle * PI / 180.0f);
        GLfloat lightPos[] = { lx, 3.0f, lz, 1.0f };
        glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
        
        GLfloat ambient[] = { 0.3f, 0.3f, 0.3f, 1.0f };
        GLfloat diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
        GLfloat specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
        glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    } else {
        glDisable(GL_LIGHTING);
    }

    glEnable(GL_DEPTH_TEST);
    drawIcosahedron();

    // Рисуем источник света (желтая сфера)
    if (isLightingOn) {
        float lx = lightRadius * cos(lightAngle * PI / 180.0f);
        float lz = lightRadius * sin(lightAngle * PI / 180.0f);
        glPushMatrix();
        glTranslatef(lx, 3.0f, lz);
        glDisable(GL_LIGHTING);
        glColor3f(1.0f, 1.0f, 0.0f);
        glutSolidSphere(0.3f, 8, 8);
        glEnable(GL_LIGHTING);
        glPopMatrix();
    }

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);

    glutSwapBuffers();
}

// ==================== ОБРАБОТЧИК КЛАВИАТУРЫ ====================

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'e':
        case 'E':
            isExpanded = !isExpanded;
            printf("Раздвигание граней: %s\n", isExpanded ? "ВКЛ" : "ВЫКЛ");
            break;
            
        case 't':
        case 'T':
            isTextured = !isTextured;
            printf("Текстуры: %s\n", isTextured ? "ВКЛ" : "ВЫКЛ");
            break;
            
        case 'l':
        case 'L':
            isLightingOn = !isLightingOn;
            printf("Освещение: %s\n", isLightingOn ? "ВКЛ" : "ВЫКЛ");
            break;
            
        case 'p':
        case 'P':
            isTransparent = !isTransparent;
            printf("Прозрачность: %s\n", isTransparent ? "ВКЛ" : "ВЫКЛ");
            break;
            
        case ' ': // Пробел
            isAnimating = !isAnimating;
            printf("Анимация: %s\n", isAnimating ? "ЗАПУЩЕНА" : "ОСТАНОВЛЕНА");
            break;
            
        case 27: // ESC
            exit(0);
            break;
    }
}

// ==================== ОБРАБОТЧИК СПЕЦИАЛЬНЫХ КЛАВИШ ====================

void specialKeys(int key, int x, int y) {
    switch (key) {
        case GLUT_KEY_UP:
            rotationAngle += 5.0f;
            break;
        case GLUT_KEY_DOWN:
            rotationAngle -= 5.0f;
            break;
        case GLUT_KEY_LEFT:
            lightAngle -= 10.0f;
            break;
        case GLUT_KEY_RIGHT:
            lightAngle += 10.0f;
            break;
    }
}

// ==================== ТАЙМЕР (АНИМАЦИЯ) ====================

void timer(int value) {
    if (isAnimating) {
        rotationAngle += 0.5f;
        lightAngle += 0.8f;
        
        if (rotationAngle >= 360.0f) rotationAngle -= 360.0f;
        if (lightAngle >= 360.0f) lightAngle -= 360.0f;
    }
    
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// ==================== ИНИЦИАЛИЗАЦИЯ ====================

void init() {
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);
    
    initIcosahedron();
    initTextures();
}

// ==================== MAIN ====================

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 700);
    glutCreateWindow("Лабораторная №5: 3D фигура с текстурами");

    init();
    
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(0, timer, 0);

    printf("\n========== ЛАБОРАТОРНАЯ №5 ==========\n");
    printf("E       - Раздвигание граней (вкл/выкл)\n");
    printf("T       - Текстуры (вкл/выкл)\n");
    printf("L       - Освещение (вкл/выкл)\n");
    printf("P       - Прозрачность (вкл/выкл)\n");
    printf("Пробел  - Пауза/Возобновление анимации\n");
    printf("↑/↓     - Вращение фигуры\n");
    printf("←/→     - Вращение источника света\n");
    printf("ESC     - Выход\n");
    printf("====================================\n\n");

    glutMainLoop();
    return 0;
}