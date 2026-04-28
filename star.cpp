#include <GL/glut.h>
#include <math.h>

// ---------------- NIGHT MODE ----------------
int mode = 3;

// ---------------- SOFT GLOW ----------------
void glow(float cx, float cy, float radius) {

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // very soft outer glow (natural fade)
    glBegin(GL_TRIANGLE_FAN);
        glColor4f(1.0f, 1.0f, 1.0f, 0.08f);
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

// ---------------- SMALL STAR (POLYGON) ----------------
void drawStar(float cx, float cy, float outerR, float innerR) {

    // soft glow first
    glow(cx, cy, outerR * 4.5f);

    glColor3f(1.0f, 1.0f, 1.0f);

    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);

        for (int i = 0; i <= 10; i++) {
            float angle = 3.1415926f / 5.0f * i - 3.1415926f / 2.0f;

            float r = (i % 2 == 0) ? outerR : innerR;

            glVertex2f(cx + cos(angle) * r,
                       cy + sin(angle) * r);
        }
    glEnd();
}

// ---------------- SKY ----------------
void drawSky() {
    glBegin(GL_QUADS);
        glColor3f(0.04f, 0.06f, 0.18f);
        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glVertex2f(800, 600);
        glVertex2f(0, 600);
    glEnd();
}

// ---------------- MANY NATURAL SMALL STARS ----------------
void drawStars() {

    if (mode != 3) return;

    drawStar(60, 520, 4, 2);
    drawStar(110, 430, 3.5, 1.8);
    drawStar(160, 300, 4, 2);
    drawStar(210, 480, 3.2, 1.6);
    drawStar(260, 360, 4, 2);
    drawStar(310, 520, 3.5, 1.8);
    drawStar(360, 410, 4, 2);
    drawStar(410, 300, 3.2, 1.6);
    drawStar(460, 500, 4, 2);
    drawStar(510, 420, 3.5, 1.8);
    drawStar(560, 340, 4, 2);
    drawStar(610, 520, 3.2, 1.6);
    drawStar(660, 460, 4, 2);
    drawStar(710, 380, 3.5, 1.8);
    drawStar(760, 520, 4, 2);
}

// ---------------- DISPLAY ----------------
void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    if (mode == 3) {
        drawSky();
        drawStars();
    }

    glFlush();
}

// ---------------- INIT ----------------
void init() {

    glClearColor(0, 0, 0, 1);
    glShadeModel(GL_SMOOTH);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 800, 0, 600);
}

// ---------------- MAIN ----------------
int main(int argc, char** argv) {

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Natural Glowing Star Sky");

    init();

    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}
