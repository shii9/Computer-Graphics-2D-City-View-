#include <GL/glut.h>
#include <math.h>

int WIDTH = 1536;
int HEIGHT = 1022;

void init() {
    glClearColor(0.9f, 0.95f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIDTH, 0, HEIGHT);
}

// ================= BASE =================
void drawBase() {
    glColor3f(0.55f, 0.35f, 0.25f);
    glBegin(GL_POLYGON);
        glVertex2i(199, 472);
        glVertex2i(388, 524);
        glVertex2i(388, 477);
        glVertex2i(199, 472);
    glEnd();

    glColor3f(0.45f, 0.28f, 0.20f);
    glBegin(GL_POLYGON);
        glVertex2i(199, 472);
        glVertex2i(199, 524);
        glVertex2i(388, 524);
        glVertex2i(388, 477);
    glEnd();
}

// ================= LEFT WALL =================
void drawLeftWall() {
    glColor3f(0.6f, 0.6f, 0.65f);
    glBegin(GL_POLYGON);
        glVertex2i(199, 472);
        glVertex2i(192, 474);
        glVertex2i(192, 524);
        glVertex2i(199, 524);
    glEnd();
}

// ================= ROOF =================
void drawRoof() {
    glColor3f(0.3f, 0.2f, 0.15f);
    glBegin(GL_POLYGON);
        glVertex2i(239, 438);
        glVertex2i(421, 448);
        glVertex2i(389, 477);
        glVertex2i(199, 472);
    glEnd();
}

// ================= FRONT EXTENSION =================
void drawFront() {
    glColor3f(0.4f, 0.25f, 0.18f);
    glBegin(GL_POLYGON);
        glVertex2i(239, 438);
        glVertex2i(238, 426);
        glVertex2i(199, 462);
        glVertex2i(199, 472);
    glEnd();
}

// ================= BOARD =================
void drawBoard() {
    glColor3f(0.2f, 0.2f, 0.25f);
    glBegin(GL_POLYGON);
        glVertex2i(192, 461);
        glVertex2i(154, 433);
        glVertex2i(154, 443);
        glVertex2i(192, 471);
    glEnd();
}

// ================= DOOR =================
void drawDoor() {
    glColor3f(0.35f, 0.22f, 0.15f);
    glBegin(GL_POLYGON);
        glVertex2i(182, 443);
        glVertex2i(182, 339);
        glVertex2i(173, 342);
        glVertex2i(173, 444);
    glEnd();
}

// ================= WINDOWS =================
void drawWindows() {
    glColor3f(0.7f, 0.85f, 0.9f);
    glBegin(GL_POLYGON);
        glVertex2i(220, 329);
        glVertex2i(224, 328);
        glVertex2i(224, 440);
        glVertex2i(219, 444);
    glEnd();

    glColor3f(0.6f, 0.8f, 0.85f);
    glBegin(GL_POLYGON);
        glVertex2i(224, 328);
        glVertex2i(229, 329);
        glVertex2i(230, 435);
        glVertex2i(224, 440);
    glEnd();
}

// ================= SIDE STRUCTURE =================
void drawSide() {
    glColor3f(0.5f, 0.3f, 0.2f);
    glBegin(GL_POLYGON);
        glVertex2i(401, 434);
        glVertex2i(401, 349);
        glVertex2i(395, 349);
        glVertex2i(395, 433);
    glEnd();

    glColor3f(0.45f, 0.28f, 0.18f);
    glBegin(GL_POLYGON);
        glVertex2i(355, 358);
        glVertex2i(355, 430);
        glVertex2i(347, 431);
        glVertex2i(347, 359);
    glEnd();
}

// ================= EXTRA BASE ROOF STRUCTURE (YOUR NEW DATA) =================
void drawExtraStructure() {

    glColor3f(0.6f, 0.45f, 0.3f);
    glBegin(GL_POLYGON);
        glVertex2i(174, 337);
        glVertex2i(173, 260);
        glVertex2i(226, 243);
        glVertex2i(227, 326);
    glEnd();

    glColor3f(0.55f, 0.4f, 0.28f);
    glBegin(GL_POLYGON);
        glVertex2i(401, 348);
        glVertex2i(399, 275);
        glVertex2i(226, 243);
        glVertex2i(227, 326);
    glEnd();

    glColor3f(0.5f, 0.35f, 0.25f);
    glBegin(GL_POLYGON);
        glVertex2i(401, 348);
        glVertex2i(227, 326);
        glVertex2i(174, 337);
        glVertex2i(351, 357);
    glEnd();
}

// ================= DISPLAY =================
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawBase();
    drawLeftWall();
    drawRoof();
    drawFront();
    drawBoard();
    drawDoor();
    drawWindows();
    drawSide();
    drawExtraStructure();

    glutSwapBuffers();
}

// ================= MAIN =================
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Coffee Shop Full Scene");

    init();
    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}