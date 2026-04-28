#include <GL/glut.h>
#include <math.h>

// ===================== MOON GLOW =====================
void moonGlow(float cx, float cy, float radius) {

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBegin(GL_TRIANGLE_FAN);
        glColor4f(1.0f, 1.0f, 1.0f, 0.12f);
        glVertex2f(cx, cy);

        for (int i = 0; i <= 100; i++) {
            float a = 2.0f * 3.1415926f * i / 100.0f;
            glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
            glVertex2f(cx + cos(a) * radius,
                       cy + sin(a) * radius);
        }
    glEnd();

    glDisable(GL_BLEND);
}

// ===================== CORNER GLOW =====================
void cornerGlow(float x, float y, float size) {

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float glowSize = size * 1.1f;

    float p[4][2] = {
        {x, y + size},
        {x + size, y},
        {x, y - size},
        {x - size, y}
    };

    for (int i = 0; i < 4; i++) {

        glBegin(GL_TRIANGLE_FAN);
            glColor4f(1.0f, 1.0f, 1.0f, 0.18f);
            glVertex2f(p[i][0], p[i][1]);

            for (int j = 0; j <= 50; j++) {
                float a = 2.0f * 3.1415926f * j / 50.0f;
                glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
                glVertex2f(p[i][0] + cos(a) * glowSize,
                           p[i][1] + sin(a) * glowSize);
            }
        glEnd();
    }

    glDisable(GL_BLEND);
}

// ===================== SMALL QUAD STAR =====================
void drawQuadStar(float x, float y, float size) {

    // soft moon-style glow
    moonGlow(x, y, size * 2.2f);

    // corner glow
    cornerGlow(x, y, size);

    // tiny star body
    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_POLYGON);
        glVertex2f(x, y + size);
        glVertex2f(x + size, y);
        glVertex2f(x, y - size);
        glVertex2f(x - size, y);
    glEnd();
}

// ===================== SCENE =====================
void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    // night sky
    glBegin(GL_QUADS);
        glColor3f(0.03f, 0.05f, 0.18f);
        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glVertex2f(800, 600);
        glVertex2f(0, 600);
    glEnd();

    // MANY SMALL STARS
    drawQuadStar(120, 520, 2.5f);
    drawQuadStar(200, 450, 2.2f);
    drawQuadStar(300, 520, 2.5f);
    drawQuadStar(380, 400, 2.0f);
    drawQuadStar(450, 500, 2.3f);
    drawQuadStar(520, 430, 2.2f);
    drawQuadStar(600, 520, 2.5f);
    drawQuadStar(700, 460, 2.2f);
    drawQuadStar(750, 520, 2.3f);

    glFlush();
}

// ===================== INIT =====================
void init() {
    glClearColor(0, 0, 0, 1);
    glShadeModel(GL_SMOOTH);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);
}

// ===================== MAIN =====================
int main(int argc, char** argv) {

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Small Glowing Quad Stars");

    init();

    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}
