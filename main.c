#include <glut.h>

// Posição da esfera
float x = 0.0f, y = 0.0f, z = 0.0f;

// Velocidade lenta da esfera
float dx = 0.002f;
float dy = 0.0015f;
float dz = 0.0017f;

// Raio da esfera
float radius = 0.20f;

// Metade do cubo
float halfCube = 0.75f;

// Ângulo do cubo
float angulo = 0.0f;

// ----------------------------------------------------------------
void atualizarMovimento() {
    x += dx;
    y += dy;
    z += dz;

    if (x + radius > halfCube) { x = halfCube - radius; dx = -dx; }
    if (x - radius < -halfCube){ x = -halfCube + radius; dx = -dx; }

    if (y + radius > halfCube) { y = halfCube - radius; dy = -dy; }
    if (y - radius < -halfCube){ y = -halfCube + radius; dy = -dy; }

    if (z + radius > halfCube) { z = halfCube - radius; dz = -dz; }
    if (z - radius < -halfCube){ z = -halfCube + radius; dz = -dz; }
}

// ----------------------------------------------------------------
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(
        3.0, 3.0, 3.0,
        0.0, 0.0, 0.0,
        0.0, 1.0, 0.0
    );

    // --- CUBO GIRANDO BEM DEVAGAR PARA A ESQUERDA ---
    glPushMatrix();
    glRotatef(angulo, 1.0, 1.0, 0.0);
    glColor3f(0.3, 0.3, 1.0);
    glutWireCube(1.5);
    glPopMatrix();

    // --- ESFERA ---
    glPushMatrix();
    glTranslatef(x, y, z);
    glColor3f(1.0, 0.2, 0.2);
    glutSolidSphere(radius, 30, 30);
    glPopMatrix();

    atualizarMovimento();

    // Rotação devagar e para a esquerda
    angulo -= 0.02f;
    if (angulo < -360) angulo = 0;

    glutSwapBuffers();
}

// ----------------------------------------------------------------
void initRendering() {
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1, 0.1, 0.1, 1.0);
}

void handleResize(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / (double)h, 1.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
}

// ----------------------------------------------------------------
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Cubo - Esfera");

    initRendering();

    glutDisplayFunc(display);
    glutIdleFunc(display);
    glutReshapeFunc(handleResize);

    glutMainLoop();
    return 0;
}

