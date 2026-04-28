#include <windows.h>
#include <GL/glut.h>

void init(void)
{
    glClearColor(0.94f, 0.94f, 0.94f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1536.0, 0.0, 1024.0);
}

void drawQuad(float r, float g, float b,
              int x1, int y1, int x2, int y2,
              int x3, int y3, int x4, int y4)
{
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
        glVertex2i(x3, y3);
        glVertex2i(x4, y4);
    glEnd();
}

// small window
void drawWindow(int left, int top)
{
    int right = left + 25;
    int bottom = top - 32;

    // outer
    drawQuad(0.608f, 0.710f, 0.682f,
             right, top,
             right, bottom,
             left, bottom,
             left, top);

    // inner
    drawQuad(0.396f, 0.600f, 0.710f,
             right - 3, top - 4,
             right - 3, bottom + 2,
             left + 3, bottom + 2,
             left + 3, top - 4);

    // middle bar
    drawQuad(0.624f, 0.792f, 0.859f,
             left + 3, top - 16,
             left + 3, top - 18,
             right - 2, top - 18,
             right - 2, top - 16);
}

void drawBuilding_Left_1(void)
{
    // Main body
    drawQuad(0.584f, 0.686f, 0.663f,
             736, 622,
             736, 445,
             638, 445,
             638, 622);

    // Top
    drawQuad(0.682f, 0.682f, 0.576f,
             638, 622,
             736, 622,
             738, 636,
             638, 636);

    // strips
    drawQuad(0.592f, 0.620f, 0.557f,
             736, 569,
             638, 569,
             638, 575,
             736, 575);

    drawQuad(0.592f, 0.620f, 0.557f,
             736, 516,
             736, 508,
             638, 508,
             638, 516);

    // vertical parts
    drawQuad(0.690f, 0.702f, 0.580f,
             728, 445,
             728, 508,
             736, 508,
             736, 445);

    drawQuad(0.729f, 0.729f, 0.616f,
             694, 445,
             685, 445,
             685, 508,
             694, 508);

    drawQuad(0.620f, 0.678f, 0.643f,
             638, 508,
             651, 508,
             651, 445,
             638, 445);

    // ===== 4 WINDOWS (2x2 GRID) =====
    drawWindow(655, 610);  // top-left
    drawWindow(695, 610);  // top-right
    drawWindow(655, 555);  // bottom-left
    drawWindow(695, 555);  // bottom-right

    // Extra custom detail shapes
    drawQuad(0.310f, 0.486f, 0.569f,
             701, 458,
             725, 458,
             725, 495,
             701, 495);

    drawQuad(0.388f, 0.663f, 0.784f,
             701, 461,
             720, 461,
             720, 490,
             701, 490);

    drawQuad(0.290f, 0.482f, 0.569f,
             678, 445,
             646, 445,
             646, 494,
             678, 494);

    drawQuad(0.404f, 0.710f, 0.820f,
             678, 491,
             678, 447,
             649, 447,
             649, 491);

    drawQuad(0.427f, 0.541f, 0.612f,
             666, 491,
             666, 446,
             662, 446,
             662, 491);

    drawQuad(0.427f, 0.576f, 0.643f,
             763, 621,
             761, 608,
             736, 622,
             738, 637);

    drawQuad(0.427f, 0.576f, 0.651f,
             761, 608,
             761, 459,
             736, 445,
             736, 622);

    // grass details
    glColor3f(0.353f, 0.569f, 0.514f);
    glBegin(GL_POLYGON);
        glVertex2i(761, 459);
        glVertex2i(780, 472);
        glVertex2i(763, 474);
        glVertex2i(744, 468);
        glVertex2i(740, 460);
    glEnd();

    glColor3f(0.353f, 0.569f, 0.514f);
    glBegin(GL_POLYGON);
        glVertex2i(761, 459);
        glVertex2i(761, 445);
        glVertex2i(742, 446);
        glVertex2i(740, 460);
    glEnd();

    glColor3f(0.353f, 0.569f, 0.514f);
    glBegin(GL_POLYGON);
        glVertex2i(761, 445);
        glVertex2i(781, 457);
        glVertex2i(780, 472);
        glVertex2i(761, 459);
    glEnd();

    drawQuad(0.353f, 0.522f, 0.627f,
             747, 607,
             747, 580,
             743, 581,
             743, 608);

    drawQuad(0.353f, 0.522f, 0.627f,
             756, 602,
             756, 577,
             752, 579,
             752, 603);

    drawQuad(0.278f, 0.459f, 0.549f,
             747, 553,
             747, 526,
             743, 526,
             743, 555);

    drawQuad(0.380f, 0.553f, 0.639f,
             756, 552,
             756, 526,
             753, 526,
             753, 553);
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    drawBuilding_Left_1();
    glFlush();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1536, 1024);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Building with 4 Windows");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
