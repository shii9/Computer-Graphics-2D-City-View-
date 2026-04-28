#include <windows.h>
#include <GL/glut.h>

const float MIDDLE_LEFT_SHIFT_X = -120.0f;

void init(void)
{
    glClearColor(0.94f, 0.94f, 0.94f, 0.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1536.0, 0.0, 1024.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void drawBlock(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
    glColor3f(0.80f, 0.60f, 0.40f);
    glBegin(GL_POLYGON);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
        glVertex2i(x3, y3);
        glVertex2i(x4, y4);
    glEnd();
}

void drawOutline(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2i(x1 + 2, y1 + 2);
        glVertex2i(x2 + 2, y2 + 2);
        glVertex2i(x3 + 2, y3 + 2);
        glVertex2i(x4 + 2, y4 + 2);
    glEnd();
}

void drawRightBuildingWindow(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
    glColor3f(0.945f, 0.816f, 0.608f);
    glBegin(GL_POLYGON);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
        glVertex2i(x3, y3);
        glVertex2i(x4, y4);
    glEnd();

    // Same inner styling as the first provided window.
    int ix1 = x1 - 4;
    int iy1 = y1 - 9;
    int ix2 = x2 - 6;
    int iy2 = y2 + 7;
    int ix3 = x3 + 6;
    int iy3 = y3 + 8;
    int ix4 = x4 + 5;
    int iy4 = y4 - 5;

    glColor3f(0.322f, 0.553f, 0.725f);
    glBegin(GL_POLYGON);
        glVertex2i(ix1, iy1);
        glVertex2i(ix2, iy2);
        glVertex2i(ix3, iy3);
        glVertex2i(ix4, iy4);
    glEnd();

    glColor3f(0.525f, 0.588f, 0.588f);
    glBegin(GL_POLYGON);
        glVertex2i(ix4 - 1, iy4 - 31);
        glVertex2i(ix4, iy4 - 34);
        glVertex2i(ix1, iy1 - 36);
        glVertex2i(ix1, iy1 - 31);
    glEnd();
}

void drawRequestedWindow(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
    glColor3f(0.145f, 0.196f, 0.267f);
    glBegin(GL_POLYGON);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
        glVertex2i(x3, y3);
        glVertex2i(x4, y4);
    glEnd();

    int ix1 = x1 + 1;
    int iy1 = y1 - 5;
    int ix2 = x2 + 1;
    int iy2 = y2 + 5;
    int ix3 = x3 + 4;
    int iy3 = y3 + 4;
    int ix4 = x4 + 4;
    int iy4 = y4 - 3;

    glColor3f(0.518f, 0.671f, 0.761f);
    glBegin(GL_POLYGON);
        glVertex2i(ix1, iy1);
        glVertex2i(ix2, iy2);
        glVertex2i(ix3, iy3);
        glVertex2i(ix4, iy4);
    glEnd();

    glColor3f(0.243f, 0.325f, 0.369f);
    glBegin(GL_POLYGON);
        glVertex2i(ix1 + 1, iy1 - 1);
        glVertex2i(ix2 - 1, iy2 - 1);
        glVertex2i(ix2 - 1, iy2 + 3);
        glVertex2i(ix1 + 1, iy1 + 3);
    glEnd();
}

void drawSmallWindowSet(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
    glColor3f(0.235f, 0.314f, 0.333f);
    glBegin(GL_POLYGON);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
        glVertex2i(x3, y3);
        glVertex2i(x4, y4);
    glEnd();

    int ix1 = x1 - 1;
    int iy1 = y1 - 5;
    int ix2 = x2 - 1;
    int iy2 = y2 + 1;
    int ix3 = x3 + 3;
    int iy3 = y3 + 2;
    int ix4 = x4 + 3;
    int iy4 = y4 - 3;

    glColor3f(0.459f, 0.600f, 0.678f);
    glBegin(GL_POLYGON);
        glVertex2i(ix1, iy1);
        glVertex2i(ix2, iy2);
        glVertex2i(ix3, iy3);
        glVertex2i(ix4, iy4);
    glEnd();

    int barTop = (iy1 + iy2 + iy3 + iy4) / 4 + 1;
    int barBottom = barTop - 2;
    glColor3f(0.404f, 0.424f, 0.400f);
    glBegin(GL_POLYGON);
        glVertex2i(ix1, barTop);
        glVertex2i(ix2, barBottom);
        glVertex2i(ix3, barBottom);
        glVertex2i(ix4, barTop);
    glEnd();
}

void drawRightSideBuilding4Window(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
    glColor3f(0.910f, 0.835f, 0.682f);
    glBegin(GL_POLYGON);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
        glVertex2i(x3, y3);
        glVertex2i(x4, y4);
    glEnd();

    glColor3f(0.373f, 0.592f, 0.651f);
    glBegin(GL_POLYGON);
        glVertex2i(x1 - 2, y1 - 5);
        glVertex2i(x2 - 2, y2 + 4);
        glVertex2i(x3 + 2, y3 + 5);
        glVertex2i(x4 + 2, y4 - 3);
    glEnd();

    glColor3f(0.608f, 0.749f, 0.765f);
    glBegin(GL_POLYGON);
        glVertex2i(x1 - 2, y1 - 18);
        glVertex2i(x2 - 2, y2 + 14);
        glVertex2i(x3 + 2, y3 + 14);
        glVertex2i(x4 + 2, y4 - 14);
    glEnd();
}

void drawRearBuildingWindow(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
    glColor3f(0.443f, 0.600f, 0.635f);
    glBegin(GL_POLYGON);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
        glVertex2i(x3, y3);
        glVertex2i(x4, y4);
    glEnd();

    int ix1 = x1 - 2;
    int iy1 = y1 - 1;
    int ix2 = x2 - 2;
    int iy2 = y2 + 2;
    int ix3 = x3 + 2;
    int iy3 = y3 + 2;
    int ix4 = x4 + 2;
    int iy4 = y4 - 2;

    glColor3f(0.290f, 0.478f, 0.576f);
    glBegin(GL_POLYGON);
        glVertex2i(ix1, iy1);
        glVertex2i(ix2, iy2);
        glVertex2i(ix3, iy3);
        glVertex2i(ix4, iy4);
    glEnd();

    glColor3f(0.337f, 0.522f, 0.557f);
    glBegin(GL_POLYGON);
        glVertex2i(ix1, iy1 - 11);
        glVertex2i(ix2, iy2 + 10);
        glVertex2i(ix3, iy3 + 10);
        glVertex2i(ix4, iy4 - 10);
    glEnd();
}

void drawRearBuildingLeftWindow(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
    glColor3f(0.333f, 0.486f, 0.541f);
    glBegin(GL_POLYGON);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
        glVertex2i(x3, y3);
        glVertex2i(x4, y4);
    glEnd();

    glColor3f(0.447f, 0.639f, 0.655f);
    glBegin(GL_POLYGON);
        glVertex2i(x1 - 2, y1 - 4);
        glVertex2i(x2 - 2, y2 + 2);
        glVertex2i(x3 + 2, y3 + 2);
        glVertex2i(x4 + 2, y4 - 2);
    glEnd();
}

void drawRearMostMiddleWindow(int x1, int y1, int x2, int y2, int x3, int y3, int x4, int y4)
{
    glColor3f(0.478f, 0.576f, 0.624f);
    glBegin(GL_POLYGON);
        glVertex2i(x1, y1);
        glVertex2i(x2, y2);
        glVertex2i(x3, y3);
        glVertex2i(x4, y4);
    glEnd();

    glColor3f(0.443f, 0.624f, 0.722f);
    glBegin(GL_POLYGON);
        glVertex2i(x1 - 1, y1 - 2);
        glVertex2i(x2 - 1, y2 + 2);
        glVertex2i(x3 + 2, y3 + 1);
        glVertex2i(x4 + 2, y4 - 2);
    glEnd();
}

void drawRearMostMiddleBuilding()
{
    glPushMatrix();
    glTranslatef(MIDDLE_LEFT_SHIFT_X, 0.0f, 0.0f);

    // Rear-most middle building start
    glColor3f(0.537f, 0.604f, 0.643f);
    glBegin(GL_POLYGON);
        glVertex2i(949, 496);
        glVertex2i(904, 494);
        glVertex2i(904, 561);
        glVertex2i(949, 561);
    glEnd();

    glColor3f(0.604f, 0.667f, 0.663f);
    glBegin(GL_POLYGON);
        glVertex2i(946, 561);
        glVertex2i(946, 564);
        glVertex2i(904, 564);
        glVertex2i(904, 561);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(946, 540);
        glVertex2i(946, 536);
        glVertex2i(904, 536);
        glVertex2i(904, 540);
    glEnd();

    drawRearMostMiddleWindow(922, 555, 922, 542, 911, 543, 911, 555);
    drawRearMostMiddleWindow(941, 555, 941, 543, 931, 543, 931, 556);
    drawRearMostMiddleWindow(923, 533, 923, 516, 912, 516, 912, 533);

    glPopMatrix();
}

void drawRightSideBuildingTopStrip()
{
    glColor3f(0.518f, 0.525f, 0.431f);
    glBegin(GL_POLYGON);
        glVertex2i(1158, 710);
        glVertex2i(1158, 701);
        glVertex2i(1101, 700);
        glVertex2i(1101, 711);
    glEnd();
}

void drawRightSideBuildingTopmostShape()
{
    glColor3f(0.361f, 0.392f, 0.365f);
    glBegin(GL_POLYGON);
        glVertex2i(1157, 722);
        glVertex2i(1156, 710);
        glVertex2i(1101, 711);
        glVertex2i(1101, 722);
    glEnd();
}

void drawRightSideBuildingTopLayerShape()
{
    glColor3f(0.569f, 0.553f, 0.431f);
    glBegin(GL_POLYGON);
        glVertex2i(1157, 700);
        glVertex2i(1157, 670);
        glVertex2i(1101, 662);
        glVertex2i(1101, 699);
    glEnd();
}

void drawRearBackgroundBuildingWithWindows()
{
    glColor3f(0.439f, 0.596f, 0.631f);
    glBegin(GL_POLYGON);
        glVertex2i(1039, 511);
        glVertex2i(978, 510);
        glVertex2i(978, 613);
        glVertex2i(1039, 613);
    glEnd();

    glColor3f(0.361f, 0.522f, 0.565f);
    glBegin(GL_POLYGON);
        glVertex2i(1039, 625);
        glVertex2i(1039, 613);
        glVertex2i(978, 613);
        glVertex2i(975, 625);
    glEnd();

    glColor3f(0.882f, 0.847f, 0.565f);
    glBegin(GL_POLYGON);
        glVertex2i(975, 625);
        glVertex2i(978, 613);
        glVertex2i(946, 601);
        glVertex2i(943, 610);
    glEnd();

    glColor3f(0.886f, 0.827f, 0.471f);
    glBegin(GL_POLYGON);
        glVertex2i(978, 614);
        glVertex2i(978, 511);
        glVertex2i(946, 506);
        glVertex2i(946, 601);
    glEnd();

    glColor3f(0.494f, 0.612f, 0.608f);
    glBegin(GL_POLYGON);
        glVertex2i(978, 576);
        glVertex2i(978, 569);
        glVertex2i(1038, 570);
        glVertex2i(1038, 576);
    glEnd();

    glColor3f(0.941f, 0.875f, 0.631f);
    glBegin(GL_POLYGON);
        glVertex2i(978, 569);
        glVertex2i(946, 562);
        glVertex2i(946, 568);
        glVertex2i(978, 577);
    glEnd();

    drawRearBuildingWindow(1011, 607, 1011, 581, 990, 581, 990, 607);
    drawRearBuildingWindow(1044, 607, 1044, 581, 1024, 581, 1024, 607);
    drawRearBuildingWindow(1011, 562, 1011, 536, 990, 536, 990, 562);
    drawRearBuildingWindow(1044, 562, 1044, 537, 1024, 538, 1024, 562);

    drawRearBuildingLeftWindow(958, 598, 958, 576, 950, 574, 950, 596);
    drawRearBuildingLeftWindow(972, 603, 972, 580, 963, 578, 963, 602);
    drawRearBuildingLeftWindow(957, 555, 957, 536, 950, 535, 950, 554);
    drawRearBuildingLeftWindow(971, 558, 971, 537, 964, 536, 964, 557);
}

void drawMiddleBuildingBehind()
{
    glPushMatrix();
    glTranslatef(MIDDLE_LEFT_SHIFT_X, 0.0f, 0.0f);

    // Middle building start (building 2)
    glColor3f(0.827f, 0.612f, 0.400f);
    glBegin(GL_POLYGON);
        glVertex2i(1157, 773);
        glVertex2i(1157, 388);
        glVertex2i(1271, 351);
        glVertex2i(1271, 816);
    glEnd();

    glColor3f(0.459f, 0.337f, 0.263f);
    glBegin(GL_POLYGON);
        glVertex2i(1157, 774);
        glVertex2i(1271, 817);
        glVertex2i(1271, 801);
        glVertex2i(1157, 758);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1148, 769);
        glVertex2i(1270, 817);
        glVertex2i(1269, 797);
        glVertex2i(1158, 754);
    glEnd();

    glColor3f(0.282f, 0.278f, 0.341f);
    glBegin(GL_POLYGON);
        glVertex2i(1270, 354);
        glVertex2i(1288, 347);
        glVertex2i(1288, 817);
        glVertex2i(1270, 817);
    glEnd();

    glColor3f(0.914f, 0.749f, 0.518f);
    glBegin(GL_POLYGON);
        glVertex2i(1270, 679);
        glVertex2i(1158, 654);
        glVertex2i(1158, 663);
        glVertex2i(1270, 690);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1158, 575);
        glVertex2i(1158, 564);
        glVertex2i(1270, 572);
        glVertex2i(1270, 583);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1158, 480);
        glVertex2i(1158, 470);
        glVertex2i(1270, 460);
        glVertex2i(1270, 470);
    glEnd();

    glColor3f(0.596f, 0.459f, 0.361f);
    glBegin(GL_POLYGON);
        glVertex2i(1101, 673);
        glVertex2i(1101, 496);
        glVertex2i(1158, 496);
        glVertex2i(1158, 690);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1157, 664);
        glVertex2i(1101, 648);
        glVertex2i(1101, 661);
        glVertex2i(1157, 679);
    glEnd();

    glColor3f(0.957f, 0.757f, 0.565f);
    glBegin(GL_POLYGON);
        glVertex2i(1157, 664);
        glVertex2i(1157, 657);
        glVertex2i(1101, 641);
        glVertex2i(1101, 648);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2i(1101, 649);
        glVertex2i(1101, 647);
        glVertex2i(1157, 664);
        glVertex2i(1157, 666);
    glEnd();

    drawSmallWindowSet(1123, 633, 1123, 591, 1109, 589, 1109, 630);
    drawSmallWindowSet(1147, 640, 1147, 594, 1132, 592, 1132, 636);
    drawSmallWindowSet(1148, 551, 1148, 505, 1132, 505, 1132, 551);
    drawSmallWindowSet(1123, 549, 1123, 506, 1108, 506, 1108, 549);

    glColor3f(0.824f, 0.631f, 0.439f);
    glBegin(GL_POLYGON);
        glVertex2i(1258, 449);
        glVertex2i(1258, 355);
        glVertex2i(1159, 388);
        glVertex2i(1159, 459);
    glEnd();

    glColor3f(0.298f, 0.502f, 0.675f);
    glBegin(GL_POLYGON);
        glVertex2i(1199, 375);
        glVertex2i(1224, 366);
        glVertex2i(1224, 447);
        glVertex2i(1199, 452);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2i(1199 + 2, 375 + 2);
        glVertex2i(1224 + 2, 366 + 2);
        glVertex2i(1224 + 2, 447 + 2);
        glVertex2i(1199 + 2, 452 + 2);
    glEnd();
    glLineWidth(1.0f);

    glColor3f(0.298f, 0.502f, 0.675f);
    glBegin(GL_POLYGON);
        glVertex2i(1255, 444);
        glVertex2i(1255, 358);
        glVertex2i(1234, 365);
        glVertex2i(1234, 446);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2i(1255 + 2, 444 + 2);
        glVertex2i(1255 + 2, 358 + 2);
        glVertex2i(1234 + 2, 365 + 2);
        glVertex2i(1234 + 2, 446 + 2);
    glEnd();
    glLineWidth(1.0f);

    drawRequestedWindow(1187, 740, 1187, 691, 1168, 687, 1168, 734);
    drawRequestedWindow(1220, 751, 1220, 702, 1199, 697, 1199, 744);
    drawRequestedWindow(1256, 762, 1256, 711, 1233, 706, 1233, 755);
    drawRequestedWindow(1186, 646, 1186, 598, 1167, 596, 1168, 643);
    drawRequestedWindow(1220, 652, 1220, 603, 1199, 600, 1199, 649);
    drawRequestedWindow(1257, 659, 1257, 608, 1233, 604, 1233, 655);
    drawRequestedWindow(1187, 552, 1187, 496, 1169, 497, 1169, 551);
    drawRequestedWindow(1220, 552, 1220, 495, 1199, 496, 1199, 552);
    drawRequestedWindow(1257, 555, 1257, 495, 1234, 494, 1234, 555);

    glPopMatrix();
}

void drawRightSideBackgroundLayers()
{
    // Keep all background layers behind left and right foreground buildings.
    drawRearMostMiddleBuilding();
    drawMiddleBuildingBehind();
    drawRearBackgroundBuildingWithWindows();
}

// Right-side foreground buildings only
void drawRightSideForegroundBuildings()
{
    glColor3f(0.769f, 0.498f, 0.239f);
    glBegin(GL_POLYGON);
        glVertex2i(1427, 461);
        glVertex2i(1427, 252);
        glVertex2i(1317, 289);
        glVertex2i(1317, 461);
    glEnd();

    glColor3f(0.631f, 0.412f, 0.227f);
    glBegin(GL_POLYGON);
        glVertex2i(1536, 461);
        glVertex2i(1536, 213);
        glVertex2i(1457, 242);
        glVertex2i(1457, 461);
    glEnd();

    glColor3f(0.769f, 0.490f, 0.235f);
    glBegin(GL_POLYGON);
        glVertex2i(1427, 461);
        glVertex2i(1427, 252);
        glVertex2i(1317, 289);
        glVertex2i(1317, 461);
    glEnd();

    glColor3f(0.259f, 0.455f, 0.627f);
    glBegin(GL_POLYGON);
        glVertex2i(1364, 448);
        glVertex2i(1364, 276);
        glVertex2i(1332, 288);
        glVertex2i(1332, 448);
    glEnd();

    glColor3f(0.886f, 0.596f, 0.247f);
    glBegin(GL_POLYGON);
        glVertex2i(1286, 541);
        glVertex2i(1536, 554);
        glVertex2i(1536, 717);
        glVertex2i(1286, 664);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2i(1288, 542);
        glVertex2i(1288, 539);
        glVertex2i(1535, 556);
        glVertex2i(1535, 559);
    glEnd();

    glColor3f(0.957f, 0.792f, 0.580f);
    glBegin(GL_POLYGON);
        glVertex2i(1535, 554);
        glVertex2i(1536, 536);
        glVertex2i(1286, 525);
        glVertex2i(1286, 539);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2i(1286, 525);
        glVertex2i(1286, 522);
        glVertex2i(1536, 534);
        glVertex2i(1536, 536);
    glEnd();

    glColor3f(0.957f, 0.792f, 0.580f);
    glBegin(GL_POLYGON);
        glVertex2i(1536, 534);
        glVertex2i(1536, 466);
        glVertex2i(1286, 463);
        glVertex2i(1286, 522);
    glEnd();

    glColor3f(0.929f, 0.753f, 0.537f);
    glBegin(GL_POLYGON);
        glVertex2i(1286, 463);
        glVertex2i(1303, 463);
        glVertex2i(1303, 285);
        glVertex2i(1286, 294);
    glEnd();

    glColor3f(0.467f, 0.408f, 0.392f);
    glBegin(GL_POLYGON);
        glVertex2i(1303, 285);
        glVertex2i(1318, 287);
        glVertex2i(1318, 463);
        glVertex2i(1303, 463);
    glEnd();

    glColor3f(0.824f, 0.690f, 0.522f);
    glBegin(GL_POLYGON);
        glVertex2i(1451, 237);
        glVertex2i(1452, 463);
        glVertex2i(1426, 463);
        glVertex2i(1426, 245);
    glEnd();

    glColor3f(0.384f, 0.341f, 0.329f);
    glBegin(GL_POLYGON);
        glVertex2i(1458, 463);
        glVertex2i(1458, 238);
        glVertex2i(1452, 237);
        glVertex2i(1452, 463);
    glEnd();

    glColor3f(0.894f, 0.722f, 0.510f);
    glBegin(GL_POLYGON);
        glVertex2i(1536, 734);
        glVertex2i(1536, 717);
        glVertex2i(1285, 666);
        glVertex2i(1285, 679);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2i(1287, 666);
        glVertex2i(1287, 664);
        glVertex2i(1536, 714);
        glVertex2i(1536, 717);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1287, 681);
        glVertex2i(1284, 678);
        glVertex2i(1536, 733);
        glVertex2i(1536, 735);
    glEnd();

    glColor3f(0.933f, 0.624f, 0.263f);
    glBegin(GL_POLYGON);
        glVertex2i(1536, 894);
        glVertex2i(1536, 880);
        glVertex2i(1286, 795);
        glVertex2i(1286, 808);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1286, 795);
        glVertex2i(1536, 880);
        glVertex2i(1536, 735);
        glVertex2i(1286, 681);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2i(1287, 795);
        glVertex2i(1287, 793);
        glVertex2i(1536, 879);
        glVertex2i(1536, 881);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1285, 806);
        glVertex2i(1286, 808);
        glVertex2i(1535, 896);
        glVertex2i(1535, 893);
    glEnd();

    glColor3f(0.867f, 0.710f, 0.486f);
    glBegin(GL_POLYGON);
        glVertex2i(1286, 808);
        glVertex2i(1535, 896);
        glVertex2i(1536, 952);
        glVertex2i(1276, 846);
    glEnd();

    glColor3f(0.247f, 0.435f, 0.604f);
    glBegin(GL_POLYGON);
        glVertex2i(1425, 447);
        glVertex2i(1425, 301);
        glVertex2i(1382, 313);
        glVertex2i(1382, 447);
    glEnd();
    drawOutline(1425, 447, 1425, 301, 1382, 313, 1382, 447);

    glColor3f(0.220f, 0.400f, 0.565f);
    glBegin(GL_POLYGON);
        glVertex2i(1536, 443);
        glVertex2i(1536, 290);
        glVertex2i(1476, 305);
        glVertex2i(1476, 443);
    glEnd();
    drawOutline(1536, 443, 1536, 290, 1476, 305, 1476, 443);

    // Window set (top row)
    drawRightBuildingWindow(1354, 797, 1356, 712, 1312, 704, 1313, 783);
    drawRightBuildingWindow(1428, 817, 1428, 729, 1378, 719, 1378, 804);
    drawRightBuildingWindow(1517, 847, 1517, 749, 1457, 736, 1457, 830);

    glColor3f(0.875f, 0.722f, 0.522f);
    glBegin(GL_POLYGON);
        glVertex2i(1269, 843);
        glVertex2i(1268, 851);
        glVertex2i(1536, 964);
        glVertex2i(1536, 952);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1536, 952);
        glVertex2i(1535, 938);
        glVertex2i(1278, 835);
        glVertex2i(1276, 846);
    glEnd();

    glColor3f(0.455f, 0.337f, 0.235f);
    glBegin(GL_POLYGON);
        glVertex2i(1274, 842);
        glVertex2i(1536, 950);
        glVertex2i(1536, 952);
        glVertex2i(1269, 843);
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_POLYGON);
        glVertex2i(1278, 836);
        glVertex2i(1278, 834);
        glVertex2i(1535, 936);
        glVertex2i(1536, 938);
    glEnd();

    glColor3f(0.80f, 0.60f, 0.40f);
    drawBlock(1290, 839, 1297, 811, 1286, 808, 1278, 834);
    drawBlock(1335, 858, 1342, 828, 1327, 822, 1319, 851);
    drawBlock(1383, 876, 1390, 845, 1374, 839, 1366, 869);
    drawBlock(1438, 898, 1445, 865, 1427, 858, 1418, 889);
    drawBlock(1497, 922, 1507, 886, 1485, 878, 1475, 912);

    // Window set (bottom row)
    drawRightBuildingWindow(1353, 656, 1353, 559, 1313, 559, 1313, 652);
    drawRightBuildingWindow(1429, 673, 1429, 566, 1378, 563, 1378, 664);
    drawRightBuildingWindow(1517, 691, 1517, 573, 1457, 570, 1457, 679);
    // right side building 4
    glColor3f(0.945f, 0.741f, 0.408f);
    glBegin(GL_POLYGON);
        glVertex2i(1101, 415);
        glVertex2i(1037, 434);
        glVertex2i(1037, 691);
        glVertex2i(1101, 721);
    glEnd();

    glColor3f(0.573f, 0.537f, 0.424f);
    glBegin(GL_POLYGON);
        glVertex2i(1101, 664);
        glVertex2i(1157, 671);
        glVertex2i(1157, 721);
        glVertex2i(1101, 721);
    glEnd();

    glColor3f(0.514f, 0.518f, 0.427f);
    glBegin(GL_POLYGON);
        glVertex2i(1037, 615);
        glVertex2i(1037, 607);
        glVertex2i(1101, 624);
        glVertex2i(1101, 632);
    glEnd();

    glColor3f(0.502f, 0.400f, 0.184f);
    glBegin(GL_POLYGON);
        glVertex2i(1101, 711);
        glVertex2i(1101, 701);
        glVertex2i(1037, 674);
        glVertex2i(1037, 682);
    glEnd();

    glColor3f(0.514f, 0.518f, 0.427f);
    glBegin(GL_POLYGON);
        glVertex2i(1101, 700);
        glVertex2i(1157, 700);
        glVertex2i(1157, 710);
        glVertex2i(1101, 711);
    glEnd();

    drawRightSideBuilding4Window(1057, 668, 1057, 627, 1046, 624, 1046, 664);
    drawRightSideBuilding4Window(1074, 673, 1074, 633, 1062, 630, 1062, 670);
    drawRightSideBuilding4Window(1092, 682, 1092, 640, 1080, 636, 1080, 677);
    drawRightSideBuilding4Window(1056, 599, 1056, 559, 1046, 558, 1046, 596);
    drawRightSideBuilding4Window(1074, 602, 1074, 561, 1062, 559, 1062, 600);
    drawRightSideBuilding4Window(1093, 608, 1093, 565, 1080, 562, 1080, 605);

    glColor3f(0.933f, 0.741f, 0.502f);
    glBegin(GL_POLYGON);
        glVertex2i(1287, 483);
        glVertex2i(1253, 439);
        glVertex2i(1536, 421);
        glVertex2i(1536, 483);
    glEnd();

    glColor3f(0.831f, 0.416f, 0.286f);
    glBegin(GL_POLYGON);
        glVertex2i(1314, 483);
        glVertex2i(1284, 436);
        glVertex2i(1262, 436);
        glVertex2i(1295, 483);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1351, 483);
        glVertex2i(1321, 436);
        glVertex2i(1299, 436);
        glVertex2i(1332, 483);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1388, 483);
        glVertex2i(1358, 436);
        glVertex2i(1336, 436);
        glVertex2i(1369, 483);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1425, 483);
        glVertex2i(1395, 436);
        glVertex2i(1373, 436);
        glVertex2i(1406, 483);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1462, 483);
        glVertex2i(1432, 436);
        glVertex2i(1410, 436);
        glVertex2i(1443, 483);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2i(1499, 483);
        glVertex2i(1469, 436);
        glVertex2i(1447, 436);
        glVertex2i(1480, 483);
    glEnd();

}

// Most right-side building only
void drawRightSideBuilding()
{
    drawRightSideBackgroundLayers();
    drawRightSideForegroundBuildings();
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    drawRightSideBuilding();
    drawRightSideBuildingTopStrip();
    drawRightSideBuildingTopmostShape();
    drawRightSideBuildingTopLayerShape();
    glFlush();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1536, 1024);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Right Side Building Only");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
