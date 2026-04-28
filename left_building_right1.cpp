#include <windows.h>
#include <GL/glut.h>

void init(void)
{
    glClearColor(0.94f, 0.94f, 0.94f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1536.0, 0.0, 1024.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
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

void drawWindow(int left, int top)
{
    int right = left + 25;
    int bottom = top - 32;

    drawQuad(0.608f, 0.710f, 0.682f,
             right, top,
             right, bottom,
             left, bottom,
             left, top);

    drawQuad(0.396f, 0.600f, 0.710f,
             right - 3, top - 4,
             right - 3, bottom + 2,
             left + 3, bottom + 2,
             left + 3, top - 4);

    drawQuad(0.624f, 0.792f, 0.859f,
             left + 3, top - 16,
             left + 3, top - 18,
             right - 2, top - 18,
             right - 2, top - 16);
}

void drawBuildingLeftDetails(void)
{
    drawQuad(0.682f, 0.682f, 0.576f,
             638, 622,
             736, 622,
             738, 636,
             638, 636);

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

    drawWindow(655, 610);
    drawWindow(695, 610);
    drawWindow(655, 555);
    drawWindow(695, 555);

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

int mapLeft2X(int x)
{
    float scaleX = 64.0f / 98.0f;
    return (int)(759.0f + (x - 638) * scaleX + 0.5f);
}

int mapLeft2Y(int y)
{
    float scaleY = 122.0f / 177.0f;
    return (int)(472.0f + (y - 445) * scaleY + 0.5f);
}

void drawQuadLeft2(float r, float g, float b,
                   int x1, int y1, int x2, int y2,
                   int x3, int y3, int x4, int y4)
{
    drawQuad(r, g, b,
             mapLeft2X(x1), mapLeft2Y(y1),
             mapLeft2X(x2), mapLeft2Y(y2),
             mapLeft2X(x3), mapLeft2Y(y3),
             mapLeft2X(x4), mapLeft2Y(y4));
}

void drawWindowLeft2(int left, int top)
{
    int right = left + 25;
    int bottom = top - 32;

    drawQuadLeft2(0.608f, 0.710f, 0.682f,
                  right, top,
                  right, bottom,
                  left, bottom,
                  left, top);

    drawQuadLeft2(0.396f, 0.600f, 0.710f,
                  right - 3, top - 4,
                  right - 3, bottom + 2,
                  left + 3, bottom + 2,
                  left + 3, top - 4);

    drawQuadLeft2(0.624f, 0.792f, 0.859f,
                  left + 3, top - 16,
                  left + 3, top - 18,
                  right - 2, top - 18,
                  right - 2, top - 16);
}

void drawBuildingLeft2Details(void)
{
    drawQuadLeft2(0.682f, 0.682f, 0.576f,
                  638, 622,
                  736, 622,
                  738, 636,
                  638, 636);

    drawQuadLeft2(0.592f, 0.620f, 0.557f,
                  736, 569,
                  638, 569,
                  638, 575,
                  736, 575);

    drawQuadLeft2(0.592f, 0.620f, 0.557f,
                  736, 516,
                  736, 508,
                  638, 508,
                  638, 516);

    drawQuadLeft2(0.690f, 0.702f, 0.580f,
                  728, 445,
                  728, 508,
                  736, 508,
                  736, 445);

    drawQuadLeft2(0.729f, 0.729f, 0.616f,
                  694, 445,
                  685, 445,
                  685, 508,
                  694, 508);

    drawQuadLeft2(0.620f, 0.678f, 0.643f,
                  638, 508,
                  651, 508,
                  651, 445,
                  638, 445);

    drawWindowLeft2(655, 610);
    drawWindowLeft2(695, 610);
    drawWindowLeft2(655, 555);
    drawWindowLeft2(695, 555);

    drawQuadLeft2(0.310f, 0.486f, 0.569f,
                  701, 458,
                  725, 458,
                  725, 495,
                  701, 495);

    drawQuadLeft2(0.388f, 0.663f, 0.784f,
                  701, 461,
                  720, 461,
                  720, 490,
                  701, 490);

    drawQuadLeft2(0.290f, 0.482f, 0.569f,
                  678, 445,
                  646, 445,
                  646, 494,
                  678, 494);

    drawQuadLeft2(0.404f, 0.710f, 0.820f,
                  678, 491,
                  678, 447,
                  649, 447,
                  649, 491);

    drawQuadLeft2(0.427f, 0.541f, 0.612f,
                  666, 491,
                  666, 446,
                  662, 446,
                  662, 491);

    drawQuadLeft2(0.427f, 0.576f, 0.643f,
                  763, 621,
                  761, 608,
                  736, 622,
                  738, 637);

    drawQuadLeft2(0.427f, 0.576f, 0.651f,
                  761, 608,
                  761, 459,
                  736, 445,
                  736, 622);

    glColor3f(0.353f, 0.569f, 0.514f);
    glBegin(GL_POLYGON);
        glVertex2i(mapLeft2X(761), mapLeft2Y(459));
        glVertex2i(mapLeft2X(780), mapLeft2Y(472));
        glVertex2i(mapLeft2X(763), mapLeft2Y(474));
        glVertex2i(mapLeft2X(744), mapLeft2Y(468));
        glVertex2i(mapLeft2X(740), mapLeft2Y(460));
    glEnd();

    glColor3f(0.353f, 0.569f, 0.514f);
    glBegin(GL_POLYGON);
        glVertex2i(mapLeft2X(761), mapLeft2Y(459));
        glVertex2i(mapLeft2X(761), mapLeft2Y(445));
        glVertex2i(mapLeft2X(742), mapLeft2Y(446));
        glVertex2i(mapLeft2X(740), mapLeft2Y(460));
    glEnd();

    glColor3f(0.353f, 0.569f, 0.514f);
    glBegin(GL_POLYGON);
        glVertex2i(mapLeft2X(761), mapLeft2Y(445));
        glVertex2i(mapLeft2X(781), mapLeft2Y(457));
        glVertex2i(mapLeft2X(780), mapLeft2Y(472));
        glVertex2i(mapLeft2X(761), mapLeft2Y(459));
    glEnd();

    drawQuadLeft2(0.353f, 0.522f, 0.627f,
                  747, 607,
                  747, 580,
                  743, 581,
                  743, 608);

    drawQuadLeft2(0.353f, 0.522f, 0.627f,
                  756, 602,
                  756, 577,
                  752, 579,
                  752, 603);

    drawQuadLeft2(0.278f, 0.459f, 0.549f,
                  747, 553,
                  747, 526,
                  743, 526,
                  743, 555);

    drawQuadLeft2(0.380f, 0.553f, 0.639f,
                  756, 552,
                  756, 526,
                  753, 526,
                  753, 553);
}

int mapLeft3X(int x)
{
    float scaleX = 61.0f / 98.0f;
    return (int)(834.0f + (x - 638) * scaleX + 0.5f);
}

int mapLeft3Y(int y)
{
    float scaleY = 93.0f / 177.0f;
    return (int)(486.0f + (y - 445) * scaleY + 0.5f);
}

void drawQuadLeft3(float r, float g, float b,
                   int x1, int y1, int x2, int y2,
                   int x3, int y3, int x4, int y4)
{
    drawQuad(r, g, b,
             mapLeft3X(x1), mapLeft3Y(y1),
             mapLeft3X(x2), mapLeft3Y(y2),
             mapLeft3X(x3), mapLeft3Y(y3),
             mapLeft3X(x4), mapLeft3Y(y4));
}

void drawWindowLeft3(int left, int top)
{
    int right = left + 25;
    int bottom = top - 32;

    drawQuadLeft3(0.608f, 0.710f, 0.682f,
                  right, top,
                  right, bottom,
                  left, bottom,
                  left, top);

    drawQuadLeft3(0.396f, 0.600f, 0.710f,
                  right - 3, top - 4,
                  right - 3, bottom + 2,
                  left + 3, bottom + 2,
                  left + 3, top - 4);

    drawQuadLeft3(0.624f, 0.792f, 0.859f,
                  left + 3, top - 16,
                  left + 3, top - 18,
                  right - 2, top - 18,
                  right - 2, top - 16);
}

void drawBuildingLeft3Details(void)
{
    drawQuadLeft3(0.682f, 0.682f, 0.576f,
                  638, 622,
                  736, 622,
                  738, 636,
                  638, 636);

    drawQuadLeft3(0.592f, 0.620f, 0.557f,
                  736, 569,
                  638, 569,
                  638, 575,
                  736, 575);

    drawQuadLeft3(0.592f, 0.620f, 0.557f,
                  736, 516,
                  736, 508,
                  638, 508,
                  638, 516);

    drawQuadLeft3(0.690f, 0.702f, 0.580f,
                  728, 445,
                  728, 508,
                  736, 508,
                  736, 445);

    drawQuadLeft3(0.729f, 0.729f, 0.616f,
                  694, 445,
                  685, 445,
                  685, 508,
                  694, 508);

    drawQuadLeft3(0.620f, 0.678f, 0.643f,
                  638, 508,
                  651, 508,
                  651, 445,
                  638, 445);

    drawWindowLeft3(655, 610);
    drawWindowLeft3(695, 610);
    drawWindowLeft3(655, 555);
    drawWindowLeft3(695, 555);

    drawQuadLeft3(0.310f, 0.486f, 0.569f,
                  701, 458,
                  725, 458,
                  725, 495,
                  701, 495);

    drawQuadLeft3(0.388f, 0.663f, 0.784f,
                  701, 461,
                  720, 461,
                  720, 490,
                  701, 490);

    drawQuadLeft3(0.290f, 0.482f, 0.569f,
                  678, 445,
                  646, 445,
                  646, 494,
                  678, 494);

    drawQuadLeft3(0.404f, 0.710f, 0.820f,
                  678, 491,
                  678, 447,
                  649, 447,
                  649, 491);

    drawQuadLeft3(0.427f, 0.541f, 0.612f,
                  666, 491,
                  666, 446,
                  662, 446,
                  662, 491);

    drawQuadLeft3(0.427f, 0.576f, 0.643f,
                  763, 621,
                  761, 608,
                  736, 622,
                  738, 637);

    drawQuadLeft3(0.427f, 0.576f, 0.651f,
                  761, 608,
                  761, 459,
                  736, 445,
                  736, 622);

    glColor3f(0.353f, 0.569f, 0.514f);
    glBegin(GL_POLYGON);
        glVertex2i(mapLeft3X(761), mapLeft3Y(459));
        glVertex2i(mapLeft3X(780), mapLeft3Y(472));
        glVertex2i(mapLeft3X(763), mapLeft3Y(474));
        glVertex2i(mapLeft3X(744), mapLeft3Y(468));
        glVertex2i(mapLeft3X(740), mapLeft3Y(460));
    glEnd();

    glColor3f(0.353f, 0.569f, 0.514f);
    glBegin(GL_POLYGON);
        glVertex2i(mapLeft3X(761), mapLeft3Y(459));
        glVertex2i(mapLeft3X(761), mapLeft3Y(445));
        glVertex2i(mapLeft3X(742), mapLeft3Y(446));
        glVertex2i(mapLeft3X(740), mapLeft3Y(460));
    glEnd();

    glColor3f(0.353f, 0.569f, 0.514f);
    glBegin(GL_POLYGON);
        glVertex2i(mapLeft3X(761), mapLeft3Y(445));
        glVertex2i(mapLeft3X(781), mapLeft3Y(457));
        glVertex2i(mapLeft3X(780), mapLeft3Y(472));
        glVertex2i(mapLeft3X(761), mapLeft3Y(459));
    glEnd();

    drawQuadLeft3(0.353f, 0.522f, 0.627f,
                  747, 607,
                  747, 580,
                  743, 581,
                  743, 608);

    drawQuadLeft3(0.353f, 0.522f, 0.627f,
                  756, 602,
                  756, 577,
                  752, 579,
                  752, 603);

    drawQuadLeft3(0.278f, 0.459f, 0.549f,
                  747, 553,
                  747, 526,
                  743, 526,
                  743, 555);

    drawQuadLeft3(0.380f, 0.553f, 0.639f,
                  756, 552,
                  756, 526,
                  753, 526,
                  753, 553);
}

int mapRight1X(int x)
{
    // Map full detail x-range [638..781] to rotated building x-range [946..1050].
    float scaleX = 104.0f / 143.0f;
    return (int)(946.0f + (x - 638) * scaleX + 0.5f);
}

int mapRight1Y(int y)
{
    // Map detail y-range [445..636] to rotated building y-range [480..625].
    float scaleY = 145.0f / 191.0f;
    return (int)(480.0f + (y - 445) * scaleY + 0.5f);
}

void drawQuadRight1(float r, float g, float b,
                    int x1, int y1, int x2, int y2,
                    int x3, int y3, int x4, int y4)
{
    drawQuad(r, g, b,
             mapRight1X(x1), mapRight1Y(y1),
             mapRight1X(x2), mapRight1Y(y2),
             mapRight1X(x3), mapRight1Y(y3),
             mapRight1X(x4), mapRight1Y(y4));
}

void drawWindowRight1(int left, int top)
{
    int right = left + 25;
    int bottom = top - 32;

    drawQuadRight1(0.447f, 0.592f, 0.624f,
                   right, top,
                   right, bottom,
                   left, bottom,
                   left, top);

    drawQuadRight1(0.447f, 0.592f, 0.624f,
                   right - 3, top - 4,
                   right - 3, bottom + 2,
                   left + 3, bottom + 2,
                   left + 3, top - 4);

    drawQuadRight1(0.447f, 0.592f, 0.624f,
                   left + 3, top - 16,
                   left + 3, top - 18,
                   right - 2, top - 18,
                   right - 2, top - 16);
}

void drawBuildingRight1Details(void)
{
    const float frontR = 0.447f, frontG = 0.592f, frontB = 0.624f;
    const float sideR = 0.424f, sideG = 0.596f, sideB = 0.620f;

    drawQuadRight1(frontR, frontG, frontB,
                   638, 622,
                   736, 622,
                   738, 636,
                   638, 636);

    drawQuadRight1(frontR, frontG, frontB,
                   736, 569,
                   638, 569,
                   638, 575,
                   736, 575);

    drawQuadRight1(frontR, frontG, frontB,
                   736, 516,
                   736, 508,
                   638, 508,
                   638, 516);

    drawQuadRight1(frontR, frontG, frontB,
                   728, 445,
                   728, 508,
                   736, 508,
                   736, 445);

    drawQuadRight1(frontR, frontG, frontB,
                   694, 445,
                   685, 445,
                   685, 508,
                   694, 508);

    drawQuadRight1(frontR, frontG, frontB,
                   638, 508,
                   651, 508,
                   651, 445,
                   638, 445);

    drawWindowRight1(655, 610);
    drawWindowRight1(695, 610);
    drawWindowRight1(655, 555);
    drawWindowRight1(695, 555);

    drawQuadRight1(frontR, frontG, frontB,
                   701, 458,
                   725, 458,
                   725, 495,
                   701, 495);

    drawQuadRight1(frontR, frontG, frontB,
                   701, 461,
                   720, 461,
                   720, 490,
                   701, 490);

    drawQuadRight1(frontR, frontG, frontB,
                   678, 445,
                   646, 445,
                   646, 494,
                   678, 494);

    drawQuadRight1(frontR, frontG, frontB,
                   678, 491,
                   678, 447,
                   649, 447,
                   649, 491);

    drawQuadRight1(frontR, frontG, frontB,
                   666, 491,
                   666, 446,
                   662, 446,
                   662, 491);

    drawQuadRight1(sideR, sideG, sideB,
                   763, 621,
                   761, 608,
                   736, 622,
                   738, 637);

    drawQuadRight1(sideR, sideG, sideB,
                   761, 608,
                   761, 459,
                   736, 445,
                   736, 622);

    glColor3f(sideR, sideG, sideB);
    glBegin(GL_POLYGON);
        glVertex2i(mapRight1X(761), mapRight1Y(459));
        glVertex2i(mapRight1X(780), mapRight1Y(472));
        glVertex2i(mapRight1X(763), mapRight1Y(474));
        glVertex2i(mapRight1X(744), mapRight1Y(468));
        glVertex2i(mapRight1X(740), mapRight1Y(460));
    glEnd();

    glColor3f(sideR, sideG, sideB);
    glBegin(GL_POLYGON);
        glVertex2i(mapRight1X(761), mapRight1Y(459));
        glVertex2i(mapRight1X(761), mapRight1Y(445));
        glVertex2i(mapRight1X(742), mapRight1Y(446));
        glVertex2i(mapRight1X(740), mapRight1Y(460));
    glEnd();

    glColor3f(sideR, sideG, sideB);
    glBegin(GL_POLYGON);
        glVertex2i(mapRight1X(761), mapRight1Y(445));
        glVertex2i(mapRight1X(781), mapRight1Y(457));
        glVertex2i(mapRight1X(780), mapRight1Y(472));
        glVertex2i(mapRight1X(761), mapRight1Y(459));
    glEnd();

    drawQuadRight1(frontR, frontG, frontB,
                   747, 607,
                   747, 580,
                   743, 581,
                   743, 608);

    drawQuadRight1(frontR, frontG, frontB,
                   756, 602,
                   756, 577,
                   752, 579,
                   752, 603);

    drawQuadRight1(frontR, frontG, frontB,
                   747, 553,
                   747, 526,
                   743, 526,
                   743, 555);

    drawQuadRight1(frontR, frontG, frontB,
                   756, 552,
                   756, 526,
                   753, 526,
                   753, 553);
}

void drawBuilding_Left_1(void)
{
    drawQuad(0.584f, 0.686f, 0.663f,
             736, 622,
             736, 445,
             638, 445,
             638, 622);

    drawBuildingLeftDetails();
}

void drawBuilding_Left_2(void)
{
    drawQuad(0.584f, 0.686f, 0.663f,
             823, 594,
             824, 472,
             759, 472,
             759, 594);

    drawQuad(0.682f, 0.682f, 0.576f,
             836, 583,
             836, 481,
             824, 472,
             823, 594);

    drawBuildingLeft2Details();
}

void drawBuilding_Left_3(void)
{
    drawQuad(0.584f, 0.686f, 0.663f,
             895, 579,
             895, 486,
             836, 485,
             834, 579);

    drawQuad(0.682f, 0.682f, 0.576f,
             906, 486,
             906, 560,
             895, 579,
             895, 486);

    drawBuildingLeft3Details();
}

void drawBuilding_Right_1(void)
{
    drawQuad(0.447f, 0.592f, 0.624f,
             976, 480,
             1050, 476,
             1048, 624,
             975, 625);

    drawQuad(0.424f, 0.596f, 0.620f,
             975, 478,
             946, 486,
             946, 612,
             976, 625);

    drawBuildingRight1Details();
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawBuilding_Left_3();
    drawBuilding_Left_2();
    drawBuilding_Right_1();
    drawBuilding_Left_1();

    glFlush();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1536, 1024);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Building Left 1, 2, 3 and Right 1");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
