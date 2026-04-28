#include <windows.h>
#include <GL/glut.h>
#include <math.h>

// mode: 0 = DAY, 1 = EVENING, 2 = NIGHT
int mode = 0;

static const float SCREEN_W = 1536.0f;
static const float SCREEN_H = 1024.0f;
static const float HORIZON_Y = 520.0f;

// Gradient structure
struct Gradient {
    float top[3];
    float bottom[3];
};

static Gradient skyGradients[3] = {
    // DAY
    {{0.2f, 0.65f, 1.0f}, {0.85f, 0.95f, 1.0f}},
    // EVENING (warm horizon)
    {{0.6f, 0.8f, 1.0f}, {1.0f, 0.85f, 0.65f}},
    // NIGHT
    {{0.05f, 0.07f, 0.2f}, {0.15f, 0.18f, 0.35f}}
};

static Gradient groundGradients[3] = {
    // DAY
    {{0.50f, 0.90f, 0.55f}, {0.35f, 0.80f, 0.40f}},
    // EVENING
    {{0.55f, 0.85f, 0.55f}, {0.35f, 0.70f, 0.35f}},
    // NIGHT
    {{0.12f, 0.13f, 0.13f}, {0.06f, 0.07f, 0.07f}}
};

static float clampf(float v, float lo, float hi)
{
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static void drawGradientBand(const Gradient& grad, float x0, float x1, float y0, float y1, int steps, float gamma)
{
    if (steps < 2) steps = 2;
    if (gamma <= 0.01f) gamma = 0.01f;

    glBegin(GL_QUAD_STRIP);
        for (int i = 0; i <= steps; i++) {
            float t = (float)i / (float)steps;
            float s = powf(t, gamma);

            float r = grad.bottom[0] + (grad.top[0] - grad.bottom[0]) * s;
            float g = grad.bottom[1] + (grad.top[1] - grad.bottom[1]) * s;
            float b = grad.bottom[2] + (grad.top[2] - grad.bottom[2]) * s;

            float y = y0 + (y1 - y0) * t;
            glColor3f(r, g, b);
            glVertex2f(x0, y);
            glVertex2f(x1, y);
        }
    glEnd();
}

static void drawSoftGlowFan(float cx, float cy, float rx, float ry, float r, float g, float b, float aCenter, int segments)
{
    if (aCenter <= 0.0f || rx <= 0.0f || ry <= 0.0f) return;
    if (segments < 24) segments = 24;

    glBegin(GL_TRIANGLE_FAN);
        glColor4f(r, g, b, aCenter);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segments; i++) {
            float ang = 2.0f * 3.1415926f * (float)i / (float)segments;
            float x = cx + (float)cos(ang) * rx;
            float y = cy + (float)sin(ang) * ry;
            glColor4f(r, g, b, 0.0f);
            glVertex2f(x, y);
        }
    glEnd();
}

static void drawGlowStack(float cx, float cy,
                          float outerRx, float outerRy,
                          float innerRx, float innerRy,
                          float outerR, float outerG, float outerB,
                          float innerR, float innerG, float innerB,
                          float alphaOuter, float alphaInner,
                          float intensity,
                          int layers, int segments,
                          float curve)
{
    if (intensity <= 0.0f) return;
    if (layers < 2) layers = 2;
    if (segments < 24) segments = 24;
    if (curve < 0.1f) curve = 0.1f;

    for (int i = 0; i < layers; i++) {
        float t = (layers == 1) ? 1.0f : (float)i / (float)(layers - 1);
        float u = powf(t, curve);

        float rx = outerRx + (innerRx - outerRx) * u;
        float ry = outerRy + (innerRy - outerRy) * u;

        float r = outerR + (innerR - outerR) * u;
        float g = outerG + (innerG - outerG) * u;
        float b = outerB + (innerB - outerB) * u;

        float a = (alphaOuter + (alphaInner - alphaOuter) * u) * intensity;

        drawSoftGlowFan(cx, cy, rx, ry, r, g, b, a, segments);
    }
}

// ================= LAMPPOST =================
static void drawLampPostTemplate(int mode, float instanceScale)
{

    const float cx = 400.0f;

    // Light intensity by time of day
    // Day: off, Evening: little on, Night: full on
    const float intensity = (mode == 0) ? 0.0f : ((mode == 1) ? 0.35f : 1.0f);

    // Small/far lamps can look "unnatural" because their bloom becomes too tight.
    // Boost bloom size a bit for smaller scales, and reduce alpha a bit to avoid saturation.
    const float scaleRef = 0.55f;
    float glowSizeBoost = 1.0f;
    float glowAlphaBoost = 1.0f;
    if (instanceScale > 0.0001f) {
        // Stronger size boost so far/smaller lamps still have a smooth bloom like the first one.
        // Never shrink bigger/near lamps.
        float ratio = scaleRef / instanceScale;
        if (ratio < 1.0f) ratio = 1.0f;

        glowSizeBoost = powf(ratio, 0.70f);
        glowSizeBoost = clampf(glowSizeBoost, 1.0f, 2.10f);

        // Slight alpha boost for smaller lamps so the outer gradient doesn't disappear.
        glowAlphaBoost = powf(ratio, 0.12f);
        glowAlphaBoost = clampf(glowAlphaBoost, 1.0f, 1.25f);
    }
    const float bloomIntensity = intensity * glowAlphaBoost;

    // --------- GLOW (drawn behind the lamp) ---------
    if (bloomIntensity > 0.001f) {

        const float gx = cx;
        const float gy = 675.0f;

        const float haloScale = (0.75f + 0.45f * intensity) * glowSizeBoost;

        glEnable(GL_BLEND);
        // Additive blending gives a more natural lamp bloom
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);

        // Many layered circles for a smoother, more natural gradient
        drawGlowStack(gx, gy,
                      520.0f * haloScale, 520.0f * haloScale,
                      80.0f * haloScale,  80.0f * haloScale,
                      1.00f, 0.95f, 0.35f,
                      1.00f, 0.99f, 0.78f,
                      0.0032f, 0.10f,
                      bloomIntensity,
                      18, 260, 2.4f);

        glDisable(GL_BLEND);
    }

    // Metal colors (teal/blue like reference lamp post)
    const float mR = 0.024f, mG = 0.184f, mB = 0.227f;   // main
    const float hR = 0.060f, hG = 0.245f, hB = 0.290f;   // highlight
    const float sR = 0.012f, sG = 0.120f, sB = 0.155f;   // shadow

    // --------- STREET REFLECTION (Evening + Night) ---------
    if (bloomIntensity > 0.001f) {

        glEnable(GL_BLEND);
        // Additive looks more like light on street
        glBlendFunc(GL_SRC_ALPHA, GL_ONE);

        const float px = cx;
        const float py = 208.0f;

        const float poolScale = (0.70f + 0.55f * intensity) * glowSizeBoost;

        // More layers = softer and more realistic street glow
        drawGlowStack(px, py,
                  420.0f * poolScale, 150.0f * poolScale,
                  140.0f * poolScale,  50.0f * poolScale,
                  1.00f, 0.95f, 0.35f,
                  1.00f, 0.98f, 0.60f,
                  0.0018f, 0.060f,
                  bloomIntensity,
                  14, 220, 2.2f);

        glDisable(GL_BLEND);
    }

    // --------- BASE (tapered classic style) ---------
    glColor3f(mR, mG, mB);
    // foot
    glBegin(GL_POLYGON);
        glVertex2f(cx - 38, 200);
        glVertex2f(cx + 38, 200);
        glVertex2f(cx + 34, 210);
        glVertex2f(cx - 34, 210);
    glEnd();

    // lower step
    glBegin(GL_POLYGON);
        glVertex2f(cx - 34, 210);
        glVertex2f(cx + 34, 210);
        glVertex2f(cx + 28, 228);
        glVertex2f(cx - 28, 228);
    glEnd();

    // pedestal
    glBegin(GL_POLYGON);
        glVertex2f(cx - 28, 228);
        glVertex2f(cx + 28, 228);
        glVertex2f(cx + 16, 278);
        glVertex2f(cx - 16, 278);
    glEnd();

    // collar to pole
    glBegin(GL_POLYGON);
        glVertex2f(cx - 16, 278);
        glVertex2f(cx + 16, 278);
        glVertex2f(cx + 11, 292);
        glVertex2f(cx - 11, 292);
    glEnd();

    // --------- POLE (slim long pole) ---------
    glColor3f(mR, mG, mB);
    glBegin(GL_POLYGON);
        glVertex2f(cx - 9, 292);
        glVertex2f(cx + 9, 292);
        glVertex2f(cx + 7, 626);
        glVertex2f(cx - 7, 626);
    glEnd();

    // pole highlight (right side)
    glColor3f(hR, hG, hB);
    glBegin(GL_POLYGON);
        glVertex2f(cx + 2, 296);
        glVertex2f(cx + 8, 296);
        glVertex2f(cx + 6, 624);
        glVertex2f(cx + 2, 624);
    glEnd();

    // mid ring
    glColor3f(sR, sG, sB);
    glBegin(GL_POLYGON);
        glVertex2f(cx - 11, 322);
        glVertex2f(cx + 11, 322);
        glVertex2f(cx + 10, 330);
        glVertex2f(cx - 10, 330);
    glEnd();

    // --------- NECK / CONNECTOR ---------
    glColor3f(mR, mG, mB);
    glBegin(GL_POLYGON);
        glVertex2f(cx - 12, 626);
        glVertex2f(cx + 12, 626);
        glVertex2f(cx + 20, 642);
        glVertex2f(cx - 20, 642);
    glEnd();

    // --------- LANTERN (frame + glass) ---------
    // Frame outer
    glColor3f(mR, mG, mB);
    glBegin(GL_POLYGON);
        glVertex2f(cx - 18, 642);
        glVertex2f(cx + 18, 642);
        glVertex2f(cx + 33, 712);
        glVertex2f(cx - 33, 712);
    glEnd();

    // Glass color by mode (Day = off, Evening = little light, Night = full light)
    float gr, gg, gb;
    if (mode == 0) {          // DAY (warm glass still visible)
        gr = 0.98f; gg = 0.92f; gb = 0.60f;
    } else {
        const float warmScale = 0.70f + 0.30f * intensity;
        gr = 1.00f * warmScale;
        gg = 0.95f * warmScale;
        gb = 0.40f * warmScale;
    }

    // Glass inner (vertical gradient for a more natural look)
    const float bottomScale = 0.75f + 0.10f * intensity;
    glBegin(GL_POLYGON);
        glColor3f(gr * bottomScale, gg * bottomScale, gb * bottomScale);
        glVertex2f(cx - 14, 644);
        glColor3f(gr * bottomScale, gg * bottomScale, gb * bottomScale);
        glVertex2f(cx + 14, 644);
        glColor3f(gr, gg, gb);
        glVertex2f(cx + 23, 706);
        glColor3f(gr, gg, gb);
        glVertex2f(cx - 23, 706);
    glEnd();

    // Frame strips (dark)
    glColor3f(sR, sG, sB);
    glBegin(GL_QUADS);
        // left vertical
        glVertex2f(cx - 18, 644);
        glVertex2f(cx - 15, 644);
        glVertex2f(cx - 22, 708);
        glVertex2f(cx - 26, 708);

        // right vertical
        glVertex2f(cx + 15, 644);
        glVertex2f(cx + 18, 644);
        glVertex2f(cx + 26, 708);
        glVertex2f(cx + 22, 708);
    glEnd();

    glBegin(GL_QUADS);
        // top bar (wider)
        glVertex2f(cx - 30, 698);
        glVertex2f(cx + 30, 698);
        glVertex2f(cx + 28, 706);
        glVertex2f(cx - 28, 706);
    glEnd();

    // --------- ROOF ---------
    // lower rim (dark)
    glColor3f(sR, sG, sB);
    glBegin(GL_POLYGON);
        glVertex2f(cx - 44, 712);
        glVertex2f(cx + 44, 712);
        glVertex2f(cx + 42, 720);
        glVertex2f(cx - 42, 720);
    glEnd();

    // main roof (trapezoid)
    glColor3f(mR, mG, mB);
    glBegin(GL_POLYGON);
        glVertex2f(cx - 42, 720);
        glVertex2f(cx + 42, 720);
        glVertex2f(cx + 24, 748);
        glVertex2f(cx - 24, 748);
    glEnd();

    // upper cap
    glColor3f(mR, mG, mB);
    glBegin(GL_POLYGON);
        glVertex2f(cx - 22, 748);
        glVertex2f(cx + 22, 748);
        glVertex2f(cx + 13, 765);
        glVertex2f(cx - 13, 765);
    glEnd();

    // cap edge (dark)
    glColor3f(sR, sG, sB);
    glBegin(GL_QUADS);
        glVertex2f(cx - 15, 765);
        glVertex2f(cx + 15, 765);
        glVertex2f(cx + 13, 770);
        glVertex2f(cx - 13, 770);
    glEnd();

    // finial tip
    glColor3f(mR, mG, mB);
    glBegin(GL_TRIANGLES);
        glVertex2f(cx, 779);
        glVertex2f(cx - 5, 770);
        glVertex2f(cx + 5, 770);
    glEnd();

}

void drawLampPost(int mode, float bottomX, float bottomY, float topX, float topY)
{

    // Source lamp bounds in the template coordinates
    const float srcX       = 400.0f;
    const float srcBottomY = 200.0f;
    const float srcTopY    = 768.0f;

    const float dx = topX - bottomX;
    const float dy = topY - bottomY;

    const float dstLen = (float)sqrt(dx * dx + dy * dy);
    const float srcLen = (srcTopY - srcBottomY);
    if (dstLen <= 0.0001f || srcLen <= 0.0001f) return;

    const float scale = dstLen / srcLen;
    const float angleDeg = -(float)(atan2(dx, dy) * (180.0 / 3.1415926));

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
        glTranslatef(bottomX, bottomY, 0.0f);
        glRotatef(angleDeg, 0.0f, 0.0f, 1.0f);
        glScalef(scale, scale, 1.0f);
        glTranslatef(-srcX, -srcBottomY, 0.0f);

        drawLampPostTemplate(mode, scale);
    glPopMatrix();
}

// ================= BACKGROUND =================
void drawBackground()
{
    // Sky (top -> horizon) and ground (horizon -> bottom)
    drawGradientBand(skyGradients[mode], 0.0f, SCREEN_W, HORIZON_Y, SCREEN_H, 140, 0.82f);
    drawGradientBand(groundGradients[mode], 0.0f, SCREEN_W, 0.0f, HORIZON_Y, 110, 0.92f);
}

// ================= DISPLAY =================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    drawBackground();

    // 1st copy
    drawLampPost(mode, 402, 276, 402, 630);
    // 2nd copy
    drawLampPost(mode, 699, 407, 699, 538);
    // 3rd copy
    drawLampPost(mode, 787, 449, 787, 527);
    // 4th copy
    drawLampPost(mode, 860, 475, 860, 525);
    // 5th copy
    drawLampPost(mode, 1278, 275, 1278, 584);

    glFlush();
}

// ================= KEY CONTROL =================
void keyboard(unsigned char key, int x, int y)
{
    if (key == '1') mode = 0; // Day
    if (key == '2') mode = 1; // Evening
    if (key == '3') mode = 2; // Night

    glutPostRedisplay();
}

void specialKeyboard(int key, int x, int y)
{
    if (key == GLUT_KEY_RIGHT) {
        mode = (mode + 1) % 3;
    } else if (key == GLUT_KEY_LEFT) {
        mode = (mode + 2) % 3;
    }

    glutPostRedisplay();
}

// ================= INIT =================
void init()
{
    glClearColor(0,0,0,1);
    glShadeModel(GL_SMOOTH);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,SCREEN_W,0,SCREEN_H);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ================= MAIN =================
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1536,1024);
    glutCreateWindow("Lamp Scene");

    init();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeyboard);

    glutMainLoop();
    return 0;
}
