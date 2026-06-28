// lab4.cpp
#include <GL/glut.h>
#include <math.h>
#include <vector>
#include <cstdio>

#define PI 3.14159265358979323846

// ==================== ГЛОБАЛЬНЫЕ ПЕРЕМЕННЫЕ ====================

float rotationAngle = 0.0f;
float lightAngle = 0.0f;
float lightRadius = 5.0f;
bool isExpanded = false;
bool isTransparent = false;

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

// ==================== ИНИЦИАЛИЗАЦИЯ ИКОСАЭДРА ====================

void initIcosahedron() {
    if (isInitialized) return;
    
    float phi = (1.0f + sqrt(5.0f)) / 2.0f;
    float a = 1.2f;
    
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
        
        tri.centerX = (vertices[tri.v1].x + vertices[tri.v2].x + vertices[tri.v3].x) / 3.0f;
        tri.centerY = (vertices[tri.v1].y + vertices[tri.v2].y + vertices[tri.v3].y) / 3.0f;
        tri.centerZ = (vertices[tri.v1].z + vertices[tri.v2].z + vertices[tri.v3].z) / 3.0f;
        
        triangles.push_back(tri);
    }
    
    isInitialized = true;
}

void normalize(float &x, float &y, float &z) {
    float len = sqrt(x*x + y*y + z*z);
    if (len > 0.0001f) {
        x /= len; y /= len; z /= len;
    }
}

// ==================== РИСОВАНИЕ ФИГУРЫ ====================

void drawIcosahedron() {
    if (!isInitialized) initIcosahedron();

    glPushMatrix();
    glRotatef(rotationAngle, 0.0f, 1.0f, 0.0f);
    glRotatef(rotationAngle * 0.7f, 1.0f, 0.0f, 0.0f);

    float scale = 1.5f;
    float expand = isExpanded ? 2.0f : 1.0f;

    GLfloat matSpecular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat matShininess[] = { 50.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpecular);
    glMaterialfv(GL_FRONT, GL_SHININESS, matShininess);

    // Если включена прозрачность - включаем смешивание
    if (isTransparent) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE); // Отключаем запись в z-буфер для прозрачных объектов
    }

    for (size_t i = 0; i < triangles.size(); i++) {
        Triangle &tri = triangles[i];
        
        float v1x = vertices[tri.v1].x * scale + tri.centerX * expand * 0.4f;
        float v1y = vertices[tri.v1].y * scale + tri.centerY * expand * 0.4f;
        float v1z = vertices[tri.v1].z * scale + tri.centerZ * expand * 0.4f;
        
        float v2x = vertices[tri.v2].x * scale + tri.centerX * expand * 0.4f;
        float v2y = vertices[tri.v2].y * scale + tri.centerY * expand * 0.4f;
        float v2z = vertices[tri.v2].z * scale + tri.centerZ * expand * 0.4f;
        
        float v3x = vertices[tri.v3].x * scale + tri.centerX * expand * 0.4f;
        float v3y = vertices[tri.v3].y * scale + tri.centerY * expand * 0.4f;
        float v3z = vertices[tri.v3].z * scale + tri.centerZ * expand * 0.4f;

        float ax = v2x - v1x, ay = v2y - v1y, az = v2z - v1z;
        float bx = v3x - v1x, by = v3y - v1y, bz = v3z - v1z;
        float nx = ay * bz - az * by;
        float ny = az * bx - ax * bz;
        float nz = ax * by - ay * bx;
        normalize(nx, ny, nz);

        // Цвет грани
        float r = 0.4f + 0.6f * fabs(nx);
        float g = 0.4f + 0.6f * fabs(ny);
        float b = 0.4f + 0.6f * fabs(nz);
        
        // Если прозрачность включена - добавляем альфа-канал
        if (isTransparent) {
            glColor4f(r, g, b, 0.6f); // 60% прозрачности
        } else {
            glColor3f(r, g, b);
        }

        glBegin(GL_TRIANGLES);
            glNormal3f(nx, ny, nz);
            glVertex3f(v1x, v1y, v1z);
            glVertex3f(v2x, v2y, v2z);
            glVertex3f(v3x, v3y, v3z);
        glEnd();
    }

    if (isTransparent) {
        glDepthMask(GL_TRUE); // Восстанавливаем запись в z-буфер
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

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    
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

    glEnable(GL_DEPTH_TEST);
    drawIcosahedron();

    // Рисуем источник света
    glPushMatrix();
    glTranslatef(lx, 3.0f, lz);
    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 1.0f, 0.0f);
    glutSolidSphere(0.3f, 8, 8);
    glEnable(GL_LIGHTING);
    glPopMatrix();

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
        case 'p':
        case 'P':
            isTransparent = !isTransparent;
            printf("Прозрачность: %s\n", isTransparent ? "ВКЛ" : "ВЫКЛ");
            break;
        case 27:
            exit(0);
            break;
    }
}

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

void timer(int value) {
    rotationAngle += 0.5f;
    lightAngle += 0.8f;
    
    if (rotationAngle >= 360.0f) rotationAngle -= 360.0f;
    if (lightAngle >= 360.0f) lightAngle -= 360.0f;
    
    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void init() {
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_NORMALIZE);
    
    initIcosahedron();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Лабораторная №4: 3D фигура с прозрачностью");

    init();
    
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(0, timer, 0);

    printf("\n========== УПРАВЛЕНИЕ ==========\n");
    printf("E       - Раздвигание граней (вкл/выкл)\n");
    printf("P       - Прозрачность (вкл/выкл)\n");
    printf("↑/↓     - Вращение фигуры\n");
    printf("←/→     - Вращение источника света\n");
    printf("ESC     - Выход\n");
    printf("================================\n\n");

    glutMainLoop();
    return 0;
}