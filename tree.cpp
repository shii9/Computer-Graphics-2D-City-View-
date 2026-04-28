#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <vector>

struct Point2i
{
    int x;
    int y;
};

struct Point2f { float x; float y; };

static void drawFilledCircle(float cx, float cy, float r, int segments = 24)
{
    if (segments < 12) segments = 12;
    glBegin(GL_POLYGON);
    for (int i = 0; i < segments; ++i)
    {
        float a = (2.0f * 3.1415926f * i) / (float)segments;
        glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r);
    }
    glEnd();
}

void init(void)
{
    glClearColor(0.94f, 0.94f, 0.94f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1536.0, 0.0, 1024.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glShadeModel(GL_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void setTreeGradientColor(int y, int minY, int maxY)
{
    float topR = 0.659f, topG = 0.745f, topB = 0.447f;
    float bottomR = 0.180f, bottomG = 0.420f, bottomB = 0.160f;

    float t = 0.0f;
    if (maxY != minY)
        t = (float)(y - minY) / (float)(maxY - minY);

    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;

    float r = bottomR + (topR - bottomR) * t;
    float g = bottomG + (topG - bottomG) * t;
    float b = bottomB + (topB - bottomB) * t;

    glColor3f(r, g, b);
}

void drawTreeFromPoints(int offsetX, bool mirrorX, int mirrorAxisX)
{
    static const Point2i treeShape[] = {
        {558, 456}, {561, 457}, {564, 457}, {567, 457}, {570, 456},
        {543, 459}, {546, 459}, {549, 458}, {552, 457}, {555, 457},
        {531, 466}, {533, 464}, {536, 463}, {528, 467},
        {538, 462}, {541, 461}, {528, 467}, {515, 476}, {518, 475},
        {520, 473}, {522, 470}, {525, 468}, {512, 488}, {511, 485},
        {510, 482}, {511, 479}, {513, 477}, {500, 498}, {502, 496},
        {505, 494}, {507, 492}, {510, 490}, {499, 512}, {500, 510},
        {501, 507}, {500, 504}, {500, 500}, {490, 523}, {492, 520},
        {493, 518}, {493, 515}, {496, 514}, {486, 534}, {488, 533},
        {490, 531}, {491, 529}, {490, 526}, {484, 548}, {485, 545},
        {485, 543}, {484, 540}, {484, 537}, {491, 559}, {488, 558},
        {487, 555}, {486, 552}, {485, 550}, {493, 571}, {496, 570},
        {496, 566}, {496, 563}, {494, 561}, {488, 586}, {487, 582},
        {487, 578}, {489, 575}, {491, 573}, {495, 599}, {492, 597},
        {490, 594}, {489, 592}, {488, 590}, {497, 611}, {499, 609},
        {499, 606}, {500, 604}, {498, 601}, {497, 625}, {495, 622},
        {496, 619}, {495, 617}, {495, 614}, {498, 638}, {499, 635},
        {497, 633}, {496, 630}, {497, 627}, {506, 652}, {506, 649},
        {503, 647}, {501, 644}, {499, 642}, {518, 659}, {515, 658},
        {512, 657}, {510, 655}, {508, 654}, {519, 672}, {522, 670},
        {520, 667}, {517, 665}, {518, 662}, {521, 682}, {523, 680},
        {522, 677}, {520, 676}, {518, 675}, {528, 690}, {525, 690},
        {521, 690}, {520, 688}, {520, 685}, {527, 702}, {525, 700},
        {525, 697}, {527, 695}, {528, 693}, {528, 713}, {527, 710},
        {527, 707}, {529, 705}, {530, 703}, {529, 728}, {528, 723},
        {528, 720}, {530, 717}, {530, 715}, {533, 741}, {533, 738},
        {535, 735}, {533, 733}, {531, 730}, {540, 752}, {538, 751},
        {538, 748}, {537, 746}, {535, 744}, {551, 760}, {548, 759},
        {546, 757}, {544, 755}, {542, 754}, {564, 764}, {562, 764},
        {559, 763}, {556, 763}, {554, 761}, {567, 763}
    };

    int minY = 456;
    int maxY = 764;

    glBegin(GL_POLYGON);
    for (int i = 0; i < (int)(sizeof(treeShape) / sizeof(treeShape[0])); ++i)
    {
        int x = treeShape[i].x + offsetX;

        if (mirrorX)
        {
            int topInwardPull = (treeShape[i].y - 456) / 75;
            x += topInwardPull;
            x = 2 * mirrorAxisX - x;
        }

        setTreeGradientColor(treeShape[i].y, minY, maxY);
        glVertex2i(x, treeShape[i].y);
    }
    glEnd();
}

static void drawTapered(float length, float baseW, float tipW)
{
    float hb = baseW * 0.5f;
    float ht = tipW * 0.5f;

    glBegin(GL_POLYGON);
        glVertex2f(-hb, 0.0f);
        glVertex2f(hb, 0.0f);
        glVertex2f(ht, length);
        glVertex2f(-ht, length);
    glEnd();
}

void drawBranchShape(void)
{
    glColor3f(0.345f, 0.235f, 0.110f);

    glPushMatrix();
    glTranslatef(580.0f, 384.0f, 0.0f);
    glScalef(0.60f, 0.60f, 1.0f);

    drawTapered(340.0f, 48.0f, 12.0f);

    glPushMatrix();
        glTranslatef(-6.0f, 120.0f, 0.0f);
        glRotatef(-28.0f, 0.0f, 0.0f, 1.0f);
        drawTapered(120.0f, 20.0f, 4.0f);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(6.0f, 150.0f, 0.0f);
        glRotatef(22.0f, 0.0f, 0.0f, 1.0f);
        drawTapered(140.0f, 22.0f, 4.0f);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(-8.0f, 220.0f, 0.0f);
        glRotatef(-36.0f, 0.0f, 0.0f, 1.0f);
        drawTapered(110.0f, 18.0f, 3.0f);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(8.0f, 260.0f, 0.0f);
        glRotatef(34.0f, 0.0f, 0.0f, 1.0f);
        drawTapered(120.0f, 18.0f, 3.0f);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(-4.0f, 320.0f, 0.0f);
        glRotatef(-20.0f, 0.0f, 0.0f, 1.0f);
        drawTapered(70.0f, 10.0f, 2.0f);
    glPopMatrix();

    glPushMatrix();
        glTranslatef(4.0f, 340.0f, 0.0f);
        glRotatef(18.0f, 0.0f, 0.0f, 1.0f);
        drawTapered(90.0f, 10.0f, 2.0f);
    glPopMatrix();

    glPopMatrix();
}

static void drawCanopyDetails()
{
    // Structured foliage patches to make the crown look organized and natural.
    static const Point2f shadowPatches[] = {
        {555, 520}, {540, 556}, {568, 558}, {545, 602}, {566, 620},
        {552, 662}, {573, 680}, {546, 710}, {561, 736}
    };
    static const Point2f lightPatches[] = {
        {550, 530}, {565, 540}, {545, 580}, {563, 596}, {541, 636},
        {559, 654}, {548, 692}, {566, 710}, {555, 744}
    };

    glColor4f(0.258f, 0.494f, 0.220f, 0.26f);
    for (int i = 0; i < (int)(sizeof(shadowPatches) / sizeof(shadowPatches[0])); ++i)
        drawFilledCircle(shadowPatches[i].x, shadowPatches[i].y, 20.0f, 22);

    glColor4f(0.792f, 0.820f, 0.467f, 0.22f);
    for (int i = 0; i < (int)(sizeof(lightPatches) / sizeof(lightPatches[0])); ++i)
        drawFilledCircle(lightPatches[i].x, lightPatches[i].y, 16.0f, 20);
}

static void drawCanopyFineDetails()
{
    // Dense micro-foliage layer fully inside the canopy silhouette.
    static const float rowY[] = {498, 526, 554, 582, 610, 638, 666, 694, 722, 748};
    static const float rowHalfW[] = {34, 40, 44, 48, 52, 46, 40, 34, 28, 18};
    const int rowCount = (int)(sizeof(rowY) / sizeof(rowY[0]));

    // Mid-tone spots
    glColor4f(0.348f, 0.588f, 0.286f, 0.18f);
    for (int r = 0; r < rowCount; ++r)
    {
        float y = rowY[r];
        float x0 = 556.0f - rowHalfW[r];
        float x1 = 556.0f + rowHalfW[r];
        for (int i = 0; i < 7; ++i)
        {
            float t = (float)i / 6.0f;
            float x = x0 + (x1 - x0) * t;
            float yy = y + ((i % 2 == 0) ? -3.0f : 3.0f);
            drawFilledCircle(x, yy, 7.0f, 14);
        }
    }

    // Warm highlights
    glColor4f(0.780f, 0.840f, 0.502f, 0.14f);
    for (int r = 0; r < rowCount; ++r)
    {
        float y = rowY[r] + 9.0f;
        float x0 = 556.0f - rowHalfW[r] * 0.76f;
        float x1 = 556.0f + rowHalfW[r] * 0.76f;
        for (int i = 0; i < 5; ++i)
        {
            float t = (float)i / 4.0f;
            float x = x0 + (x1 - x0) * t;
            float yy = y + ((i % 2 == 0) ? 2.0f : -2.0f);
            drawFilledCircle(x, yy, 5.0f, 12);
        }
    }
}

static float canopyHalfWidthAtY(float y)
{
    // Inner-safe profile (narrower than canopy outline) to keep circles fully inside.
    if (y < 492.0f || y > 752.0f) return 0.0f;

    if (y <= 620.0f)
    {
        float t = (y - 492.0f) / (620.0f - 492.0f);
        return 26.0f + (54.0f - 26.0f) * t;
    }
    else
    {
        float t = (y - 620.0f) / (752.0f - 620.0f);
        return 54.0f + (16.0f - 54.0f) * t;
    }
}

static void drawCanopyExtra100()
{
    // 100 extra circles per tree, deterministic and strictly inside canopy.
    unsigned int state = 2463534242u;
    auto rnd01 = [&state]() -> float {
        state = 1664525u * state + 1013904223u;
        return ((state >> 8) & 0x00FFFFFF) / 16777215.0f;
    };

    for (int i = 0; i < 100; ++i)
    {
        float y = 496.0f + rnd01() * (748.0f - 496.0f);
        float hw = canopyHalfWidthAtY(y);
        if (hw <= 1.0f) continue;

        float r = 2.4f + rnd01() * 2.4f;
        float x = 556.0f + (rnd01() * 2.0f - 1.0f) * (hw - r - 1.0f);

        if (i % 3 == 0)
            glColor4f(0.765f, 0.830f, 0.490f, 0.15f);
        else
            glColor4f(0.305f, 0.565f, 0.255f, 0.16f);

        drawFilledCircle(x, y, r, 10);
    }
}

// Catmull-Rom interpolation for an open curve
static std::vector<Point2f> catmullRom(const std::vector<Point2f>& pts, int samplesPerSeg)
{
    std::vector<Point2f> out;
    int n = (int)pts.size();
    if (n < 4) return out;

    for (int i = 0; i <= n - 4; ++i)
    {
        const Point2f &p0 = pts[i];
        const Point2f &p1 = pts[i+1];
        const Point2f &p2 = pts[i+2];
        const Point2f &p3 = pts[i+3];

        for (int s = 0; s < samplesPerSeg; ++s)
        {
            float t = (float)s / (float)samplesPerSeg;
            float t2 = t * t;
            float t3 = t2 * t;

            float x = 0.5f * ((2.0f * p1.x) + (-p0.x + p2.x) * t + (2.0f * p0.x - 5.0f * p1.x + 4.0f * p2.x - p3.x) * t2 + (-p0.x + 3.0f * p1.x - 3.0f * p2.x + p3.x) * t3);
            float y = 0.5f * ((2.0f * p1.y) + (-p0.y + p2.y) * t + (2.0f * p0.y - 5.0f * p1.y + 4.0f * p2.y - p3.y) * t2 + (-p0.y + 3.0f * p1.y - 3.0f * p2.y + p3.y) * t3);

            out.push_back({x, y});
        }
    }
    // Append last control points for smoothness
    out.push_back(pts[n-2]);
    out.push_back(pts[n-1]);
    return out;
}

static void drawGrassBorder();
static void drawFence();
static void drawPottedBushCluster();

void drawGrassShape(void)
{
    static const Point2i grassPts[] = {
        {0, 460}, {13, 460}, {22, 460}, {34, 460}, {46, 460}, {57, 460},
        {69, 461}, {80, 461}, {93, 461}, {108, 461}, {121, 461}, {136, 461},
        {150, 461}, {163, 461}, {173, 461}, {185, 460}, {195, 460}, {205, 460},
        {217, 459}, {228, 459}, {241, 459}, {254, 458}, {267, 458}, {276, 458},
        {285, 458}, {296, 457}, {305, 457}, {316, 456}, {327, 455}, {339, 454},
        {352, 454}, {364, 454}, {375, 454}, {385, 454}, {393, 454}, {402, 454},
        {412, 453}, {423, 453}, {430, 452}, {439, 452}, {448, 452}, {460, 452},
        {470, 452}, {479, 451}, {479, 450}, {488, 451}, {496, 451}, {503, 451},
        {511, 451}, {519, 451}, {527, 451}, {535, 450}, {542, 449}, {549, 448},
        {554, 447}, {559, 446}, {565, 445}, {572, 444}, {580, 443}, {588, 441},
        {596, 440}, {603, 439}, {611, 437}, {619, 435}, {627, 433}, {634, 431},
        {639, 429}, {646, 428}, {652, 427}, {659, 424}, {664, 423}, {669, 421},
        {675, 418}, {679, 416}, {684, 413}, {688, 410}, {691, 407}, {693, 404},
        {695, 401}, {696, 397}, {693, 388}, {690, 385}, {686, 382}, {681, 379},
        {674, 376}, {668, 373}, {660, 370}, {652, 368}, {645, 366}, {637, 365},
        {630, 363}, {620, 361}, {609, 358}, {599, 356}, {588, 353}, {577, 352},
        {564, 350}, {555, 347}, {544, 346}, {532, 345}, {523, 342}, {511, 340},
        {497, 337}, {480, 334}, {469, 333}, {457, 331}, {442, 328}, {427, 325},
        {412, 322}, {394, 320}, {377, 318}, {360, 315}, {344, 313}, {326, 311},
        {308, 307}, {275, 299}, {257, 297}, {239, 294}, {221, 290}, {200, 287},
        {178, 285}, {161, 281}, {146, 278}, {127, 275}, {107, 272}, {86, 269},
        {64, 266}, {44, 264}, {20, 260}, {0, 258}
    };

    const int n = (int)(sizeof(grassPts) / sizeof(grassPts[0]));
    const int subdivisions = 4;

    glColor3f(0.290f, 0.553f, 0.357f);

    glBegin(GL_POLYGON);
    for (int i = 0; i < n; ++i)
    {
        int j = (i + 1) % n;

        glVertex2i(grassPts[i].x, grassPts[i].y);

        for (int s = 1; s < subdivisions; ++s)
        {
            float t = (float)s / (float)subdivisions;
            int x = (int)(grassPts[i].x + (grassPts[j].x - grassPts[i].x) * t + 0.5f);
            int y = (int)(grassPts[i].y + (grassPts[j].y - grassPts[i].y) * t + 0.5f);

            glVertex2i(x, y);
        }
    }
    glEnd();

    drawGrassBorder(); // Call the new function to draw the border
}

static void drawFence()
{
    const float postR = 0.063f, postG = 0.255f, postB = 0.353f;
    const float railR = 0.071f, railG = 0.286f, railB = 0.388f;
    const float yOffset = 53.0f; // move fence up/down on Y axis
    const float startX = 0.0f, startY = 409.0f;
    const float endX = 645.0f, endY = 450.0f;

    glPushMatrix();
    glTranslatef(0.0f, yOffset, 0.0f);

    // Slanted top rail from (0,362) to (645,424)
    glColor3f(railR, railG, railB);
    glBegin(GL_POLYGON);
        glVertex2f(startX, startY);
        glVertex2f(endX, endY);
        glVertex2f(endX, endY + 8.0f);
        glVertex2f(startX, startY + 8.0f);
    glEnd();

    // Vertical bars and spear tops
    for (int x = 8; x <= 640; x += 24)
    {
        float t = ((float)x - startX) / (endX - startX);
        float topY = startY + (endY - startY) * t;
        float bottomY = topY - 82.0f;

        glColor3f(postR, postG, postB);
        glBegin(GL_POLYGON);
            glVertex2f((float)x - 2.2f, bottomY);
            glVertex2f((float)x + 2.2f, bottomY);
            glVertex2f((float)x + 2.2f, topY);
            glVertex2f((float)x - 2.2f, topY);
        glEnd();

        glBegin(GL_TRIANGLES);
            glVertex2f((float)x, topY + 12.0f);
            glVertex2f((float)x - 4.4f, topY);
            glVertex2f((float)x + 4.4f, topY);
        glEnd();
    }

    // Main decorative posts
    static const float mainPostX[] = {0.0f, 205.0f, 420.0f, 640.0f};
    for (int i = 0; i < (int)(sizeof(mainPostX) / sizeof(mainPostX[0])); ++i)
    {
        float x = mainPostX[i];
        float t = (x - startX) / (endX - startX);
        float topY = startY + (endY - startY) * t + 22.0f;
        float baseY = topY - 120.0f;

        glColor3f(postR, postG, postB);
        glBegin(GL_POLYGON);
            glVertex2f(x - 7.0f, baseY);
            glVertex2f(x + 7.0f, baseY);
            glVertex2f(x + 7.0f, topY);
            glVertex2f(x - 7.0f, topY);
        glEnd();

        glBegin(GL_POLYGON);
            glVertex2f(x - 12.0f, baseY - 4.0f);
            glVertex2f(x + 12.0f, baseY - 4.0f);
            glVertex2f(x + 10.0f, baseY + 4.0f);
            glVertex2f(x - 10.0f, baseY + 4.0f);
        glEnd();

        glBegin(GL_POLYGON);
            glVertex2f(x - 11.0f, topY);
            glVertex2f(x + 11.0f, topY);
            glVertex2f(x + 6.0f, topY + 14.0f);
            glVertex2f(x - 6.0f, topY + 14.0f);
        glEnd();

        glBegin(GL_POLYGON);
            glVertex2f(x - 5.0f, topY + 14.0f);
            glVertex2f(x + 5.0f, topY + 14.0f);
            glVertex2f(x + 2.0f, topY + 22.0f);
            glVertex2f(x - 2.0f, topY + 22.0f);
        glEnd();
    }

    glPopMatrix();
}

static void drawPottedBushCluster()
{
    // Place the planter cluster across requested span:
    // left ~ (668,99), right ~ (802,102)
    const float cx = (668.0f + 802.0f) * 0.5f;
    const float baseY = 100.0f;

    auto drawPot = [](float x, float y, float w, float h)
    {
        // Pot body
        glColor3f(0.694f, 0.439f, 0.204f);
        glBegin(GL_POLYGON);
            glVertex2f(x - w * 0.42f, y);
            glVertex2f(x + w * 0.42f, y);
            glVertex2f(x + w * 0.30f, y + h);
            glVertex2f(x - w * 0.30f, y + h);
        glEnd();

        // Pot side shadow
        glColor4f(0.420f, 0.243f, 0.106f, 0.36f);
        glBegin(GL_POLYGON);
            glVertex2f(x + w * 0.02f, y + 2.0f);
            glVertex2f(x + w * 0.38f, y + 2.0f);
            glVertex2f(x + w * 0.26f, y + h - 1.0f);
            glVertex2f(x + w * 0.06f, y + h - 1.0f);
        glEnd();

        // Pot highlight
        glColor4f(0.878f, 0.639f, 0.357f, 0.20f);
        glBegin(GL_POLYGON);
            glVertex2f(x - w * 0.30f, y + 3.0f);
            glVertex2f(x - w * 0.08f, y + 3.0f);
            glVertex2f(x - w * 0.04f, y + h - 2.0f);
            glVertex2f(x - w * 0.22f, y + h - 2.0f);
        glEnd();

        // Rim
        glColor3f(0.537f, 0.318f, 0.145f);
        glBegin(GL_POLYGON);
            glVertex2f(x - w * 0.48f, y + h);
            glVertex2f(x + w * 0.48f, y + h);
            glVertex2f(x + w * 0.40f, y + h + 6.0f);
            glVertex2f(x - w * 0.40f, y + h + 6.0f);
        glEnd();

        // Soil
        glColor3f(0.255f, 0.173f, 0.090f);
        glBegin(GL_POLYGON);
            glVertex2f(x - w * 0.34f, y + h + 1.5f);
            glVertex2f(x + w * 0.34f, y + h + 1.5f);
            glVertex2f(x + w * 0.28f, y + h + 4.3f);
            glVertex2f(x - w * 0.28f, y + h + 4.3f);
        glEnd();

        // Outline
        glColor4f(0.255f, 0.153f, 0.063f, 0.55f);
        glBegin(GL_LINE_LOOP);
            glVertex2f(x - w * 0.42f, y);
            glVertex2f(x + w * 0.42f, y);
            glVertex2f(x + w * 0.30f, y + h);
            glVertex2f(x - w * 0.30f, y + h);
        glEnd();
    };

    // Pots
    drawPot(cx - 40.0f, baseY, 48.0f, 34.0f);
    drawPot(cx + 2.0f, baseY - 2.0f, 52.0f, 36.0f);
    drawPot(cx + 42.0f, baseY + 1.0f, 46.0f, 32.0f);

    // Bush body (base clusters)
    glColor3f(0.180f, 0.565f, 0.180f);
    drawFilledCircle(cx - 30.0f, baseY + 62.0f, 26.0f, 20);
    drawFilledCircle(cx + 0.0f,  baseY + 66.0f, 31.0f, 22);
    drawFilledCircle(cx + 28.0f, baseY + 61.0f, 24.0f, 20);
    drawFilledCircle(cx - 8.0f,  baseY + 81.0f, 25.0f, 20);
    drawFilledCircle(cx + 20.0f, baseY + 82.0f, 22.0f, 18);

    // Dense leaf clumps for a natural look
    static const Point2f leafPts[] = {
        {-38,58},{-28,64},{-18,60},{-8,66},{2,62},{12,66},{24,62},{34,58},
        {-34,74},{-24,78},{-14,74},{-4,80},{6,76},{16,80},{28,75},
        {-26,88},{-16,92},{-6,88},{4,94},{14,90},{24,93},
        {-20,102},{-10,106},{0,103},{10,107},{20,103}
    };
    glColor4f(0.124f, 0.463f, 0.153f, 0.44f);
    for (int i = 0; i < (int)(sizeof(leafPts) / sizeof(leafPts[0])); ++i)
        drawFilledCircle(cx + leafPts[i].x, baseY + leafPts[i].y, 8.0f, 14);

    glColor4f(0.490f, 0.792f, 0.286f, 0.34f);
    for (int i = 0; i < (int)(sizeof(leafPts) / sizeof(leafPts[0])); i += 2)
        drawFilledCircle(cx + leafPts[i].x + 2.0f, baseY + leafPts[i].y + 4.0f, 5.4f, 12);

    // Leaf highlights
    glColor4f(0.506f, 0.765f, 0.263f, 0.40f);
    drawFilledCircle(cx - 22.0f, baseY + 72.0f, 10.0f, 16);
    drawFilledCircle(cx - 2.0f,  baseY + 74.0f, 11.0f, 16);
    drawFilledCircle(cx + 16.0f, baseY + 72.0f, 10.0f, 16);
    drawFilledCircle(cx + 2.0f,  baseY + 88.0f, 9.0f, 14);

    // Small yellow flowers
    glColor3f(0.976f, 0.816f, 0.231f);
    drawFilledCircle(cx - 10.0f, baseY + 84.0f, 3.0f, 10);
    drawFilledCircle(cx + 10.0f, baseY + 86.0f, 3.0f, 10);
    drawFilledCircle(cx + 22.0f, baseY + 76.0f, 3.0f, 10);
    drawFilledCircle(cx - 26.0f, baseY + 76.0f, 2.7f, 10);
    drawFilledCircle(cx + 0.0f,  baseY + 95.0f, 2.7f, 10);
    drawFilledCircle(cx + 28.0f, baseY + 88.0f, 2.4f, 10);

    // Flower centers
    glColor3f(0.780f, 0.498f, 0.102f);
    drawFilledCircle(cx - 10.0f, baseY + 84.0f, 1.1f, 8);
    drawFilledCircle(cx + 10.0f, baseY + 86.0f, 1.1f, 8);
    drawFilledCircle(cx + 22.0f, baseY + 76.0f, 1.1f, 8);
}

// Draw a thin gradient border along the full top of the grass.
static void drawGrassBorder()
{
    std::vector<Point2f> ctrl = {
        {0,460},{13,460},{22,460},{34,460},{46,460},{57,460},{69,461},{80,461},{93,461},{108,461},
        {121,461},{136,461},{150,461},{163,461},{173,461},{185,460},{195,460},{205,460},{217,459},{228,459},
        {241,459},{254,458},{267,458},{276,458},{285,458},{296,457},{305,457},{316,456},{327,455},{339,454},
        {352,454},{364,454},{375,454},{385,454},{393,454},{402,454},{412,453},{423,453},{430,452},{439,452},
        {448,452},{460,452},{470,452},{479,451},{479,450},{488,451},{496,451},{503,451},{511,451},{519,451},
        {527,451},{535,450},{542,449},{549,448},{554,447},{559,446},{559,446},{565,445},{572,444},{580,443},
        {588,441},{596,440},{603,439},{611,437},{619,435},{627,433},{634,431},{639,429},{646,428},{652,427},
        {659,424},{664,423},{669,421},{675,418},{679,416},{684,413},{688,410},{691,407},{693,404},{695,401},
        {696,397},{693,388},{690,385},{686,382},{681,379},{674,376},{668,373},{660,370},{652,368},{645,366},
        {637,365},{630,363},{620,361},{609,358},{599,356},{588,353},{577,352},{564,350},{555,347},{544,346},
        {532,345},{523,342},{511,340},{497,337},{480,334},{469,333},{457,331},{442,328},{427,325},{412,322},
        {394,320},{377,318},{360,315},{344,313},{326,311},{308,307},{275,299},{257,297},{239,294},{221,290},
        {200,287},{178,285},{161,281},{146,278},{127,275},{107,272},{86,269},{64,266},{44,264},{20,260},{0,258}
    };

    std::vector<Point2f> smooth = catmullRom(ctrl, 24);

    if (smooth.size() < 2) return;

    const float thickness = 5.0f;
    // Colors: upper and lower
    const float ur = 0.718f, ug = 0.722f, ub = 0.639f;
    const float lr = 0.365f, lg = 0.420f, lb = 0.518f;

    glBegin(GL_TRIANGLE_STRIP);
    for (size_t i = 0; i < smooth.size(); ++i)
    {
        Point2f p = smooth[i];

        // compute tangent
        Point2f next = (i + 1 < smooth.size()) ? smooth[i+1] : smooth[i];
        Point2f prev = (i > 0) ? smooth[i-1] : smooth[i];
        float tx = next.x - prev.x;
        float ty = next.y - prev.y;
        float len = sqrtf(tx*tx + ty*ty);
        if (len == 0.0f) { tx = 0; ty = 1; len = 1; }
        tx /= len; ty /= len;
        // normal
        float nx = -ty; float ny = tx;

        float ox = p.x + nx * thickness;
        float oy = p.y + ny * thickness;
        float ix = p.x - nx * thickness;
        float iy = p.y - ny * thickness;

        glColor3f(ur, ug, ub);
        glVertex2f(ox, oy);
        glColor3f(lr, lg, lb);
        glVertex2f(ix, iy);
    }
    glEnd();
}

static void drawTreeAtBase(int baseX, int baseY)
{
    const int refBaseX = 580;
    const int refBaseY = 384;
    int tx = baseX - refBaseX;
    int ty = baseY - refBaseY;

    const int joinAxisX = 566;
    const int mirrorInwardNudge = 8;
    const int branchShiftLeftX = -18;

    glPushMatrix();
    glTranslatef((float)tx, (float)ty, 0.0f);

    drawTreeFromPoints(0, false, joinAxisX);
    drawTreeFromPoints(mirrorInwardNudge, true, joinAxisX);
    drawCanopyDetails();
    drawCanopyFineDetails();
    drawCanopyExtra100();

    glPushMatrix();
    glTranslatef((float)branchShiftLeftX, 0.0f, 0.0f);
    drawBranchShape();
    glPopMatrix();

    glPopMatrix();
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawGrassShape();
    drawFence();
    drawPottedBushCluster();

    drawTreeAtBase(560, 380);
    drawTreeAtBase(330, 340);
    drawTreeAtBase(90, 320);

    glFlush();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1536, 1024);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Tree and Grass Shape");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
