#include <cmath>
#include <math.h>
#include <vector>
#include <windows.h>

int mode = 0; // 0: Day, 1: Evening, 2: Night
float cloudMove = 0.0f;

#if defined(__has_include)
#if __has_include(<GL/freeglut.h>)
#include <GL/freeglut.h>
#elif __has_include(<freeglut.h>)
#include <freeglut.h>
#elif __has_include(<GL/glut.h>)
#include <GL/glut.h>
#elif __has_include(<glut.h>)
#include <glut.h>
#else
#include <GL/glut.h>
#endif
#else
#include <GL/glut.h>
#endif

// ============================================================
//  Plane State  (placed AFTER OpenGL includes so GL types are known)
// ============================================================
static float planeX = -250.0f;
static float planeY = 900.0f;
static bool planeFly = false;
static bool planeVisible = false;

static void drawPlaneShape() {
  /* ---- MAIN WING (Side View - Swept Back) ---- */
  glColor3f(0.85f, 0.12f, 0.12f);
  glBegin(GL_POLYGON);
  glVertex2f(40.0f, 2.0f);   // Wing root front
  glVertex2f(20.0f, 6.0f);   // Wing mid
  glVertex2f(-20.0f, 18.0f); // Wing tip front
  glVertex2f(-40.0f, 15.0f); // Wing tip rear
  glVertex2f(-10.0f, 2.0f);  // Wing root rear
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glLineWidth(2.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2f(40.0f, 2.0f);
  glVertex2f(20.0f, 6.0f);
  glVertex2f(-20.0f, 18.0f);
  glVertex2f(-40.0f, 15.0f);
  glVertex2f(-10.0f, 2.0f);
  glEnd();

  /* ---- FUSELAGE ---- */
  glColor3f(0.92f, 0.92f, 0.95f);
  glBegin(GL_POLYGON);
  glVertex2f(-120.0f, 2.0f);
  glVertex2f(-80.0f, 16.0f);
  glVertex2f(65.0f, 16.0f);
  glVertex2f(112.0f, 8.0f);
  glVertex2f(122.0f, 2.0f);
  glVertex2f(112.0f, -5.0f);
  glVertex2f(65.0f, -12.0f);
  glVertex2f(-80.0f, -12.0f);
  glVertex2f(-120.0f, 2.0f);
  glEnd();
  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2f(-120.0f, 2.0f);
  glVertex2f(-80.0f, 16.0f);
  glVertex2f(65.0f, 16.0f);
  glVertex2f(112.0f, 8.0f);
  glVertex2f(122.0f, 2.0f);
  glVertex2f(112.0f, -5.0f);
  glVertex2f(65.0f, -12.0f);
  glVertex2f(-80.0f, -12.0f);
  glEnd();

  /* ---- ENGINE (Underneath Fuselage) ---- */
  glColor3f(0.50f, 0.50f, 0.55f);
  glBegin(GL_POLYGON);
  glVertex2f(30.0f, -8.0f);
  glVertex2f(10.0f, -8.0f);
  glVertex2f(5.0f, -15.0f);
  glVertex2f(25.0f, -15.0f);
  glEnd();

  glColor3f(0.18f, 0.18f, 0.18f); // Engine Nozzle
  glBegin(GL_POLYGON);
  glVertex2f(5.0f, -10.0f);
  glVertex2f(0.0f, -11.5f);
  glVertex2f(5.0f, -13.0f);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2f(30.0f, -8.0f);
  glVertex2f(10.0f, -8.0f);
  glVertex2f(5.0f, -15.0f);
  glVertex2f(25.0f, -15.0f);
  glEnd();

  /* ---- VERTICAL TAIL FIN ---- */
  glColor3f(0.78f, 0.10f, 0.10f);
  glBegin(GL_POLYGON);
  glVertex2f(-120.0f, 16.0f);
  glVertex2f(-78.0f, 16.0f);
  glVertex2f(-95.0f, 62.0f);
  glVertex2f(-120.0f, 68.0f);
  glEnd();
  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2f(-120.0f, 16.0f);
  glVertex2f(-78.0f, 16.0f);
  glVertex2f(-95.0f, 62.0f);
  glVertex2f(-120.0f, 68.0f);
  glEnd();

  /* ---- HORIZONTAL TAIL FIN (Side View Swept Back) ---- */
  glColor3f(0.72f, 0.08f, 0.08f);
  glBegin(GL_POLYGON);
  glVertex2f(-85.0f, 8.0f);
  glVertex2f(-115.0f, 8.0f);
  glVertex2f(-125.0f, 15.0f);
  glVertex2f(-105.0f, 15.0f);
  glEnd();
  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2f(-85.0f, 8.0f);
  glVertex2f(-115.0f, 8.0f);
  glVertex2f(-125.0f, 15.0f);
  glVertex2f(-105.0f, 15.0f);
  glEnd();
  /* ---- COCKPIT WINDOW ---- */
  glColor3f(0.45f, 0.82f, 0.95f);
  glBegin(GL_POLYGON);
  glVertex2f(72.0f, 13.0f);
  glVertex2f(104.0f, 7.0f);
  glVertex2f(104.0f, 1.0f);
  glVertex2f(72.0f, 4.0f);
  glEnd();
  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2f(72.0f, 13.0f);
  glVertex2f(104.0f, 7.0f);
  glVertex2f(104.0f, 1.0f);
  glVertex2f(72.0f, 4.0f);
  glEnd();
  /* ---- PASSENGER WINDOWS ---- */
  {
    float winXs[] = {22.0f, -3.0f, -28.0f, -53.0f};
    for (int i = 0; i < 4; ++i) {
      float wx = winXs[i];
      glColor3f(0.6f, 0.88f, 1.0f);
      glBegin(GL_POLYGON);
      glVertex2f(wx - 7.0f, 11.0f);
      glVertex2f(wx + 7.0f, 11.0f);
      glVertex2f(wx + 7.0f, 3.0f);
      glVertex2f(wx - 7.0f, 3.0f);
      glEnd();
      glColor3f(0.0f, 0.0f, 0.0f);
      glBegin(GL_LINE_LOOP);
      glVertex2f(wx - 7.0f, 11.0f);
      glVertex2f(wx + 7.0f, 11.0f);
      glVertex2f(wx + 7.0f, 3.0f);
      glVertex2f(wx - 7.0f, 3.0f);
      glEnd();
    }
  }

  /* ---- AIRLINE STRIPE ---- */
  glColor3f(0.20f, 0.40f, 0.80f);
  glBegin(GL_POLYGON);
  glVertex2f(-78.0f, 0.0f);
  glVertex2f(62.0f, 0.0f);
  glVertex2f(62.0f, -5.0f);
  glVertex2f(-78.0f, -5.0f);
  glEnd();
}

static void cloudCircle(float r, float ry, float cx, float cy) {
  int segments = 24;
  glBegin(GL_POLYGON);
  for (int i = 0; i < segments; i++) {
    float theta = 2.0f * 3.1415926f * float(i) / float(segments);
    glVertex2f(r * cosf(theta) + cx, ry * sinf(theta) + cy);
  }
  glEnd();
}

static void setCloudColor() { glColor3f(0.98f, 0.98f, 1.0f); }

static void drawCloudInstance(float x, float y, float s) {
  setCloudColor();
  cloudCircle(70 * s, 45 * s, x, y);
  cloudCircle(95 * s, 55 * s, x + 70 * s, y + 5 * s);
  cloudCircle(70 * s, 45 * s, x + 145 * s, y);
  cloudCircle(55 * s, 40 * s, x + 20 * s, y + 35 * s);
  cloudCircle(70 * s, 50 * s, x + 80 * s, y + 45 * s);
  cloudCircle(55 * s, 40 * s, x + 140 * s, y + 35 * s);
  cloudCircle(80 * s, 30 * s, x + 40 * s, y - 5 * s);
  cloudCircle(80 * s, 30 * s, x + 110 * s, y - 5 * s);
}

void drawClouds() {
  if (mode != 0)
    return;
  glPushMatrix();
  glTranslatef(cloudMove, 0, 0);
  drawCloudInstance(100, 850, 0.30f);
  drawCloudInstance(350, 780, 0.45f);
  drawCloudInstance(850, 820, 0.48f);
  drawCloudInstance(1240, 750, 0.20f);
  drawCloudInstance(1550, 880, 0.55f);
  glPopMatrix();
  cloudMove += 0.15f;
  if (cloudMove > 1650)
    cloudMove = -1700;
}

// ================= MODES & GRADIENTS =================
// mode: 0 = DAY, 1 = EVENING, 2 = NIGHT

static const float SCREEN_W = 1536.0f;
static const float SCREEN_H = 1024.0f;
static const float HORIZON_Y = 520.0f;

struct Gradient {
  float top[3];
  float bottom[3];
};

static Gradient skyGradients[3] = {
    {{0.2f, 0.65f, 1.0f}, {0.85f, 0.95f, 1.0f}},
    {{0.6f, 0.8f, 1.0f}, {1.0f, 0.85f, 0.65f}},
    {{0.05f, 0.07f, 0.2f}, {0.15f, 0.18f, 0.35f}}};

static Gradient groundGradients[3] = {
    {{0.843f, 0.718f, 0.608f},
     {0.843f, 0.718f, 0.608f}}, // Sandy Beige (Day) - Uniform
    {{0.850f, 0.730f, 0.600f},
     {0.680f, 0.520f, 0.400f}}, // Warm Sandy (Evening)
    {{0.180f, 0.160f, 0.140f}, {0.100f, 0.080f, 0.070f}}}; // Dark Earth (Night)

static float clampf(float v, float lo, float hi) {
  return (v < lo) ? lo : (v > hi ? hi : v);
}

// ================= DRAWING HELPERS =================
static void drawGradientBand(const Gradient &grad, float x0, float x1, float y0,
                             float y1, int steps, float gamma) {
  if (steps < 2)
    steps = 2;
  if (gamma <= 0.01f)
    gamma = 0.01f;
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

static void drawSky() {
  drawGradientBand(skyGradients[mode], 0.0f, SCREEN_W, HORIZON_Y, SCREEN_H, 140,
                   0.82f);
}

static void drawGrassPatch() {
  if (mode == 0)
    glColor3f(0.38f, 0.68f, 0.38f); // Bright day green
  else if (mode == 1)
    glColor3f(0.28f, 0.55f, 0.28f); // Evening green
  else
    glColor3f(0.12f, 0.18f, 0.12f); // Night dark green

  glBegin(GL_QUAD_STRIP);
  glVertex2f(0.0f, 550.0f);
  glVertex2f(719.0f, 550.0f);
  glVertex2f(0.0f, 500.0f);
  glVertex2f(671.0f, 500.0f);
  glVertex2f(0.0f, 429.0f);
  glVertex2f(603.0f, 429.0f);
  glVertex2f(0.0f, 416.0f);
  glVertex2f(619.0f, 416.0f);
  // Grass stops here, exposing the solid ground color directly underneath
  glEnd();
}

static void drawGround() {
  // Ground starts at horizon and goes down to 0.
  // We extend it slightly up to Y=550 to ensure it covers the mountain base at
  // Y=536.
  drawGradientBand(groundGradients[mode], 0.0f, SCREEN_W, 0.0f, 550.0f, 110,
                   0.92f);

  // Left grass zone
  drawGrassPatch();
}

static void drawSoftGlowFan(float cx, float cy, float rx, float ry, float r,
                            float g, float b, float aCenter, int segments) {
  if (aCenter <= 0.0f || rx <= 0.0f || ry <= 0.0f)
    return;
  if (segments < 24)
    segments = 24;
  glBegin(GL_TRIANGLE_FAN);
  glColor4f(r, g, b, aCenter);
  glVertex2f(cx, cy);
  for (int i = 0; i <= segments; i++) {
    float ang = 2.0f * 3.1415926f * (float)i / (float)segments;
    float x = cx + (float)cosf(ang) * rx;
    float y = cy + (float)sinf(ang) * ry;
    glColor4f(r, g, b, 0.0f);
    glVertex2f(x, y);
  }
  glEnd();
}

static void drawGlowStack(float cx, float cy, float outerRx, float outerRy,
                          float innerRx, float innerRy, float outerR,
                          float outerG, float outerB, float innerR,
                          float innerG, float innerB, float alphaOuter,
                          float alphaInner, float intensity, int layers,
                          int segments, float curve) {
  if (intensity <= 0.0f)
    return;
  if (layers < 2)
    layers = 2;
  if (segments < 24)
    segments = 24;
  for (int i = 0; i < layers; i++) {
    float t = (float)i / (float)(layers - 1);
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
static void drawLampPostTemplate(int mode, float instanceScale,
                                 float brightnessMult) {
  const float cx = 400.0f;
  const float baseIntensity =
      (mode == 0) ? 0.0f : 0.75f; // Same for Evening and Night
  const float intensity = baseIntensity * brightnessMult;
  const float scaleRef = 0.55f;
  float ratio = (instanceScale > 0.0001f) ? (scaleRef / instanceScale) : 1.0f;
  if (ratio < 1.0f)
    ratio = 1.0f;
  float glowSizeBoost = clampf(powf(ratio, 0.70f), 1.0f, 2.10f);
  float glowAlphaBoost = clampf(powf(ratio, 0.12f), 1.0f, 1.25f);
  const float bloomIntensity = intensity * glowAlphaBoost;

  if (bloomIntensity > 0.001f) {
    const float gx = cx, gy = 675.0f;
    const float haloScale = (0.75f + 0.45f * intensity) * glowSizeBoost;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    drawGlowStack(gx, gy, 520.0f * haloScale, 520.0f * haloScale,
                  80.0f * haloScale, 80.0f * haloScale, 0.95f, 0.92f,
                  0.65f, // Softer outer
                  0.98f, 0.96f, 0.85f, 0.0032f, 0.10f, bloomIntensity, 18,
                  260, // Softer inner
                  2.4f);
    glDisable(GL_BLEND);
  }

  const float mR = 0.024f, mG = 0.184f, mB = 0.227f;
  const float hR = 0.060f, hG = 0.245f, hB = 0.290f;
  const float sR = 0.012f, sG = 0.120f, sB = 0.155f;

  if (bloomIntensity > 0.001f) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    const float px = cx, py = 208.0f;
    const float poolScale = (0.70f + 0.55f * intensity) * glowSizeBoost;
    drawGlowStack(px, py, 420.0f * poolScale, 150.0f * poolScale,
                  140.0f * poolScale, 50.0f * poolScale, 0.95f, 0.92f,
                  0.65f, // Softer outer
                  0.98f, 0.96f, 0.85f, 0.0018f, 0.060f, bloomIntensity, 14,
                  220, // Softer inner
                  2.2f);
    glDisable(GL_BLEND);
  }

  glColor3f(mR, mG, mB);
  glBegin(GL_POLYGON);
  glVertex2f(cx - 38, 200);
  glVertex2f(cx + 38, 200);
  glVertex2f(cx + 34, 210);
  glVertex2f(cx - 34, 210);
  glEnd();
  glBegin(GL_POLYGON);
  glVertex2f(cx - 34, 210);
  glVertex2f(cx + 34, 210);
  glVertex2f(cx + 28, 228);
  glVertex2f(cx - 28, 228);
  glEnd();
  glBegin(GL_POLYGON);
  glVertex2f(cx - 28, 228);
  glVertex2f(cx + 28, 228);
  glVertex2f(cx + 16, 278);
  glVertex2f(cx - 16, 278);
  glEnd();
  glBegin(GL_POLYGON);
  glVertex2f(cx - 16, 278);
  glVertex2f(cx + 16, 278);
  glVertex2f(cx + 11, 292);
  glVertex2f(cx - 11, 292);
  glEnd();
  glBegin(GL_POLYGON);
  glVertex2f(cx - 9, 292);
  glVertex2f(cx + 9, 292);
  glVertex2f(cx + 7, 626);
  glVertex2f(cx - 7, 626);
  glEnd();
  glColor3f(hR, hG, hB);
  glBegin(GL_POLYGON);
  glVertex2f(cx + 2, 296);
  glVertex2f(cx + 8, 296);
  glVertex2f(cx + 6, 624);
  glVertex2f(cx + 2, 624);
  glEnd();
  glColor3f(sR, sG, sB);
  glBegin(GL_POLYGON);
  glVertex2f(cx - 11, 322);
  glVertex2f(cx + 11, 322);
  glVertex2f(cx + 10, 330);
  glVertex2f(cx - 10, 330);
  glEnd();

  glColor3f(mR, mG, mB);
  glBegin(GL_POLYGON);
  glVertex2f(cx - 12, 626);
  glVertex2f(cx + 12, 626);
  glVertex2f(cx + 20, 642);
  glVertex2f(cx - 20, 642);
  glEnd();
  glBegin(GL_POLYGON);
  glVertex2f(cx - 18, 642);
  glVertex2f(cx + 18, 642);
  glVertex2f(cx + 33, 712);
  glVertex2f(cx - 33, 712);
  glEnd();

  float gr, gg, gb;
  if (mode == 0) {
    gr = 0.98f;
    gg = 0.92f;
    gb = 0.60f;
  } else {
    float w = 0.70f + 0.30f * intensity;
    gr = 1.0f * w;
    gg = 0.95f * w;
    gb = 0.40f * w;
  }

  float bs = 0.75f + 0.10f * intensity;
  glBegin(GL_POLYGON);
  glColor3f(gr * bs, gg * bs, gb * bs);
  glVertex2f(cx - 14, 644);
  glVertex2f(cx + 14, 644);
  glColor3f(gr, gg, gb);
  glVertex2f(cx + 23, 706);
  glVertex2f(cx - 23, 706);
  glEnd();

  glColor3f(sR, sG, sB);
  glBegin(GL_QUADS);
  glVertex2f(cx - 18, 644);
  glVertex2f(cx - 15, 644);
  glVertex2i(cx - 22, 708);
  glVertex2i(cx - 26, 708);
  glVertex2f(cx + 15, 644);
  glVertex2f(cx + 18, 644);
  glVertex2i(cx + 26, 708);
  glVertex2i(cx + 22, 708);
  glVertex2f(cx - 30, 698);
  glVertex2f(cx + 30, 698);
  glVertex2i(cx + 28, 706);
  glVertex2i(cx - 28, 706);
  glEnd();

  glColor3f(sR, sG, sB);
  glBegin(GL_POLYGON);
  glVertex2f(cx - 44, 712);
  glVertex2f(cx + 44, 712);
  glVertex2f(cx + 42, 720);
  glVertex2f(cx - 42, 720);
  glEnd();
  glColor3f(mR, mG, mB);
  glBegin(GL_POLYGON);
  glVertex2f(cx - 42, 720);
  glVertex2f(cx + 42, 720);
  glVertex2f(cx + 24, 748);
  glVertex2f(cx - 24, 748);
  glEnd();
  glBegin(GL_POLYGON);
  glVertex2f(cx - 22, 748);
  glVertex2f(cx + 22, 748);
  glVertex2f(cx + 13, 765);
  glVertex2f(cx - 13, 765);
  glEnd();
  glColor3f(sR, sG, sB);
  glBegin(GL_QUADS);
  glVertex2f(cx - 15, 765);
  glVertex2f(cx + 15, 765);
  glVertex2f(cx + 13, 770);
  glVertex2f(cx - 13, 770);
  glEnd();
  glColor3f(mR, mG, mB);
  glBegin(GL_TRIANGLES);
  glVertex2f(cx, 779);
  glVertex2f(cx - 5, 770);
  glVertex2f(cx + 5, 770);
  glEnd();
}

static void drawLampPost(int mode, float bottomX, float bottomY, float topX,
                         float topTopY, float brightnessMult = 1.0f) {
  const float srcX = 400.0f, srcBottomY = 200.0f, srcTopY = 768.0f;
  float dx = topX - bottomX, dy = topTopY - bottomY;
  float dstLen = sqrtf(dx * dx + dy * dy), srcLen = srcTopY - srcBottomY;
  if (dstLen <= 0.0001f || srcLen <= 0.0001f)
    return;
  float scale = dstLen / srcLen;
  float angleDeg = -(float)(atan2f(dx, dy) * (180.0 / 3.1415926));
  glPushMatrix();
  glTranslatef(bottomX, bottomY, 0.0f);
  glRotatef(angleDeg, 0.0f, 0.0f, 1.0f);
  glScalef(scale, scale, 1.0f);
  glTranslatef(-srcX, -srcBottomY, 0.0f);
  drawLampPostTemplate(mode, scale, brightnessMult);
  glPopMatrix();
}

// ================= KEY CONTROL =================
void keyboard(unsigned char key, int x, int y) {
  if (key == '1')
    mode = 0; // Day
  if (key == '2')
    mode = 1; // Evening
  if (key == '3')
    mode = 2; // Night

  if (key == 's' || key == 'S') {
    planeFly = true;
    if (!planeVisible)
      planeX = -250.0f; // first launch from left edge
    planeVisible = true;
  } else if (key == 'e' || key == 'E') {
    planeFly = false; // pause in place, stays visible
  }
  glutPostRedisplay();
}

void specialKeyboard(int key, int x, int y) {
  if (key == GLUT_KEY_RIGHT) {
    mode = (mode + 1) % 3;
  } else if (key == GLUT_KEY_LEFT) {
    mode = (mode + 2) % 3;
  }
  glutPostRedisplay();
}

void timer(int val) {
  glutPostRedisplay();
  glutTimerFunc(16, timer, 0);
}

#if defined(__has_include)
#if __has_include(<GL/freeglut.h>)
#include <GL/freeglut.h>
#elif __has_include(<freeglut.h>)
#include <freeglut.h>
#elif __has_include(<GL/glut.h>)
#include <GL/glut.h>
#elif __has_include(<glut.h>)
#include <glut.h>
#else
#include <GL/glut.h>
#endif
#else
#include <GL/glut.h>
#endif

#include <cmath>

const float MIDDLE_LEFT_SHIFT_X = -120.0f;

void init(void) {
  glClearColor(0.94f, 0.94f, 0.94f, 1.0f);

  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluOrtho2D(0.0, 1536.0, 0.0, 1024.0);

  glMatrixMode(GL_MODELVIEW);
  glLoadIdentity();

  glShadeModel(GL_SMOOTH);
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  glEnable(GL_LINE_SMOOTH);
  glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
}

void drawQuad(float r, float g, float b, int x1, int y1, int x2, int y2, int x3,
              int y3, int x4, int y4) {
  glColor3f(r, g, b);
  glBegin(GL_POLYGON);
  glVertex2i(x1, y1);
  glVertex2i(x2, y2);
  glVertex2i(x3, y3);
  glVertex2i(x4, y4);
  glEnd();
}

void drawWindow(int left, int top) {
  int right = left + 25;
  int bottom = top - 32;

  drawQuad(0.608f, 0.710f, 0.682f, right, top, right, bottom, left, bottom,
           left, top);

  drawQuad(0.396f, 0.600f, 0.710f, right - 3, top - 4, right - 3, bottom + 2,
           left + 3, bottom + 2, left + 3, top - 4);

  drawQuad(0.624f, 0.792f, 0.859f, left + 3, top - 16, left + 3, top - 18,
           right - 2, top - 18, right - 2, top - 16);
}

void drawBuildingLeftDetails(void) {
  drawQuad(0.682f, 0.682f, 0.576f, 638, 622, 736, 622, 738, 636, 638, 636);

  drawQuad(0.592f, 0.620f, 0.557f, 736, 569, 638, 569, 638, 575, 736, 575);

  drawQuad(0.592f, 0.620f, 0.557f, 736, 516, 736, 508, 638, 508, 638, 516);

  drawQuad(0.690f, 0.702f, 0.580f, 728, 445, 728, 508, 736, 508, 736, 445);

  drawQuad(0.729f, 0.729f, 0.616f, 694, 445, 685, 445, 685, 508, 694, 508);

  drawQuad(0.620f, 0.678f, 0.643f, 638, 508, 651, 508, 651, 445, 638, 445);

  drawWindow(655, 610);
  drawWindow(695, 610);
  drawWindow(655, 555);
  drawWindow(695, 555);

  drawQuad(0.310f, 0.486f, 0.569f, 701, 458, 725, 458, 725, 495, 701, 495);

  drawQuad(0.388f, 0.663f, 0.784f, 701, 461, 720, 461, 720, 490, 701, 490);

  drawQuad(0.290f, 0.482f, 0.569f, 678, 445, 646, 445, 646, 494, 678, 494);

  drawQuad(0.404f, 0.710f, 0.820f, 678, 491, 678, 447, 649, 447, 649, 491);

  drawQuad(0.427f, 0.541f, 0.612f, 666, 491, 666, 446, 662, 446, 662, 491);

  drawQuad(0.427f, 0.576f, 0.643f, 763, 621, 761, 608, 736, 622, 738, 637);

  drawQuad(0.427f, 0.576f, 0.651f, 761, 608, 761, 459, 736, 445, 736, 622);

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

  drawQuad(0.353f, 0.522f, 0.627f, 747, 607, 747, 580, 743, 581, 743, 608);

  drawQuad(0.353f, 0.522f, 0.627f, 756, 602, 756, 577, 752, 579, 752, 603);

  drawQuad(0.278f, 0.459f, 0.549f, 747, 553, 747, 526, 743, 526, 743, 555);

  drawQuad(0.380f, 0.553f, 0.639f, 756, 552, 756, 526, 753, 526, 753, 553);
}

int mapLeft2X(int x) {
  float scaleX = 64.0f / 98.0f;
  return (int)(759.0f + (x - 638) * scaleX + 0.5f);
}

int mapLeft2Y(int y) {
  float scaleY = 122.0f / 177.0f;
  return (int)(472.0f + (y - 445) * scaleY + 0.5f);
}

void drawQuadLeft2(float r, float g, float b, int x1, int y1, int x2, int y2,
                   int x3, int y3, int x4, int y4) {
  drawQuad(r, g, b, mapLeft2X(x1), mapLeft2Y(y1), mapLeft2X(x2), mapLeft2Y(y2),
           mapLeft2X(x3), mapLeft2Y(y3), mapLeft2X(x4), mapLeft2Y(y4));
}

void drawWindowLeft2(int left, int top) {
  int right = left + 25;
  int bottom = top - 32;

  drawQuadLeft2(0.608f, 0.710f, 0.682f, right, top, right, bottom, left, bottom,
                left, top);

  drawQuadLeft2(0.396f, 0.600f, 0.710f, right - 3, top - 4, right - 3,
                bottom + 2, left + 3, bottom + 2, left + 3, top - 4);

  drawQuadLeft2(0.624f, 0.792f, 0.859f, left + 3, top - 16, left + 3, top - 18,
                right - 2, top - 18, right - 2, top - 16);
}

void drawBuildingLeft2Details(void) {
  drawQuadLeft2(0.682f, 0.682f, 0.576f, 638, 622, 736, 622, 738, 636, 638, 636);

  drawQuadLeft2(0.592f, 0.620f, 0.557f, 736, 569, 638, 569, 638, 575, 736, 575);

  drawQuadLeft2(0.592f, 0.620f, 0.557f, 736, 516, 736, 508, 638, 508, 638, 516);

  drawQuadLeft2(0.690f, 0.702f, 0.580f, 728, 445, 728, 508, 736, 508, 736, 445);

  drawQuadLeft2(0.729f, 0.729f, 0.616f, 694, 445, 685, 445, 685, 508, 694, 508);

  drawQuadLeft2(0.620f, 0.678f, 0.643f, 638, 508, 651, 508, 651, 445, 638, 445);

  drawWindowLeft2(655, 610);
  drawWindowLeft2(695, 610);
  drawWindowLeft2(655, 555);
  drawWindowLeft2(695, 555);

  drawQuadLeft2(0.310f, 0.486f, 0.569f, 701, 458, 725, 458, 725, 495, 701, 495);

  drawQuadLeft2(0.388f, 0.663f, 0.784f, 701, 461, 720, 461, 720, 490, 701, 490);

  drawQuadLeft2(0.290f, 0.482f, 0.569f, 678, 445, 646, 445, 646, 494, 678, 494);

  drawQuadLeft2(0.404f, 0.710f, 0.820f, 678, 491, 678, 447, 649, 447, 649, 491);

  drawQuadLeft2(0.427f, 0.541f, 0.612f, 666, 491, 666, 446, 662, 446, 662, 491);

  drawQuadLeft2(0.427f, 0.576f, 0.643f, 763, 621, 761, 608, 736, 622, 738, 637);

  drawQuadLeft2(0.427f, 0.576f, 0.651f, 761, 608, 761, 459, 736, 445, 736, 622);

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

  drawQuadLeft2(0.353f, 0.522f, 0.627f, 747, 607, 747, 580, 743, 581, 743, 608);

  drawQuadLeft2(0.353f, 0.522f, 0.627f, 756, 602, 756, 577, 752, 579, 752, 603);

  drawQuadLeft2(0.278f, 0.459f, 0.549f, 747, 553, 747, 526, 743, 526, 743, 555);

  drawQuadLeft2(0.380f, 0.553f, 0.639f, 756, 552, 756, 526, 753, 526, 753, 553);
}

int mapLeft3X(int x) {
  float scaleX = 61.0f / 98.0f;
  return (int)(834.0f + (x - 638) * scaleX + 0.5f);
}

int mapLeft3Y(int y) {
  float scaleY = 93.0f / 177.0f;
  return (int)(486.0f + (y - 445) * scaleY + 0.5f);
}

void drawQuadLeft3(float r, float g, float b, int x1, int y1, int x2, int y2,
                   int x3, int y3, int x4, int y4) {
  drawQuad(r, g, b, mapLeft3X(x1), mapLeft3Y(y1), mapLeft3X(x2), mapLeft3Y(y2),
           mapLeft3X(x3), mapLeft3Y(y3), mapLeft3X(x4), mapLeft3Y(y4));
}

void drawWindowLeft3(int left, int top) {
  int right = left + 25;
  int bottom = top - 32;

  drawQuadLeft3(0.608f, 0.710f, 0.682f, right, top, right, bottom, left, bottom,
                left, top);

  drawQuadLeft3(0.396f, 0.600f, 0.710f, right - 3, top - 4, right - 3,
                bottom + 2, left + 3, bottom + 2, left + 3, top - 4);

  drawQuadLeft3(0.624f, 0.792f, 0.859f, left + 3, top - 16, left + 3, top - 18,
                right - 2, top - 18, right - 2, top - 16);
}

void drawBuildingLeft3Details(void) {
  drawQuadLeft3(0.682f, 0.682f, 0.576f, 638, 622, 736, 622, 738, 636, 638, 636);

  drawQuadLeft3(0.592f, 0.620f, 0.557f, 736, 569, 638, 569, 638, 575, 736, 575);

  drawQuadLeft3(0.592f, 0.620f, 0.557f, 736, 516, 736, 508, 638, 508, 638, 516);

  drawQuadLeft3(0.690f, 0.702f, 0.580f, 728, 445, 728, 508, 736, 508, 736, 445);

  drawQuadLeft3(0.729f, 0.729f, 0.616f, 694, 445, 685, 445, 685, 508, 694, 508);

  drawQuadLeft3(0.620f, 0.678f, 0.643f, 638, 508, 651, 508, 651, 445, 638, 445);

  drawWindowLeft3(655, 610);
  drawWindowLeft3(695, 610);
  drawWindowLeft3(655, 555);
  drawWindowLeft3(695, 555);

  drawQuadLeft3(0.310f, 0.486f, 0.569f, 701, 458, 725, 458, 725, 495, 701, 495);

  drawQuadLeft3(0.388f, 0.663f, 0.784f, 701, 461, 720, 461, 720, 490, 701, 490);

  drawQuadLeft3(0.290f, 0.482f, 0.569f, 678, 445, 646, 445, 646, 494, 678, 494);

  drawQuadLeft3(0.404f, 0.710f, 0.820f, 678, 491, 678, 447, 649, 447, 649, 491);

  drawQuadLeft3(0.427f, 0.541f, 0.612f, 666, 491, 666, 446, 662, 446, 662, 491);

  drawQuadLeft3(0.427f, 0.576f, 0.643f, 763, 621, 761, 608, 736, 622, 738, 637);

  drawQuadLeft3(0.427f, 0.576f, 0.651f, 761, 608, 761, 459, 736, 445, 736, 622);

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

  drawQuadLeft3(0.353f, 0.522f, 0.627f, 747, 607, 747, 580, 743, 581, 743, 608);

  drawQuadLeft3(0.353f, 0.522f, 0.627f, 756, 602, 756, 577, 752, 579, 752, 603);

  drawQuadLeft3(0.278f, 0.459f, 0.549f, 747, 553, 747, 526, 743, 526, 743, 555);

  drawQuadLeft3(0.380f, 0.553f, 0.639f, 756, 552, 756, 526, 753, 526, 753, 553);
}

void drawBuilding_Left_1(void) {
  glPushMatrix();
  glTranslatef(-3.0f, 0.0f, 0.0f);

  drawQuad(0.584f, 0.686f, 0.663f, 736, 622, 736, 445, 638, 445, 638, 622);

  drawBuildingLeftDetails();

  glPopMatrix();
}

void drawBuilding_Left_2(void) {
  glPushMatrix();
  glTranslatef(-3.0f, 0.0f, 0.0f);

  drawQuad(0.584f, 0.686f, 0.663f, 823, 594, 824, 472, 759, 472, 759, 594);

  drawQuad(0.682f, 0.682f, 0.576f, 836, 583, 836, 481, 824, 472, 823, 594);

  drawBuildingLeft2Details();

  glPopMatrix();
}

void drawBuilding_Left_3(void) {
  glPushMatrix();
  glTranslatef(-3.0f, 0.0f, 0.0f);

  drawQuad(0.584f, 0.686f, 0.663f, 895, 579, 895, 486, 836, 485, 834, 579);

  drawQuad(0.682f, 0.682f, 0.576f, 906, 486, 906, 560, 895, 579, 895, 486);

  drawBuildingLeft3Details();

  glPopMatrix();
}

int mapRightShiftX(int x) { return x - 3; }

void drawOutline(int x1, int y1, int x2, int y2, int x3, int y3, int x4,
                 int y4) {
  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2i(mapRightShiftX(x1), y1);
  glVertex2i(mapRightShiftX(x2), y2);
  glVertex2i(mapRightShiftX(x3), y3);
  glVertex2i(mapRightShiftX(x4), y4);
  glEnd();
}

void drawRightBuildingWindow(int x1, int y1, int x2, int y2, int x3, int y3,
                             int x4, int y4) {
  glColor3f(0.945f, 0.816f, 0.608f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(x1), y1);
  glVertex2i(mapRightShiftX(x2), y2);
  glVertex2i(mapRightShiftX(x3), y3);
  glVertex2i(mapRightShiftX(x4), y4);
  glEnd();

  int ix1 = mapRightShiftX(x1 - 4);
  int iy1 = y1 - 9;
  int ix2 = mapRightShiftX(x2 - 6);
  int iy2 = y2 + 7;
  int ix3 = mapRightShiftX(x3 + 6);
  int iy3 = y3 + 8;
  int ix4 = mapRightShiftX(x4 + 5);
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

void drawRequestedWindow(int x1, int y1, int x2, int y2, int x3, int y3, int x4,
                         int y4) {
  glColor3f(0.145f, 0.196f, 0.267f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(x1), y1);
  glVertex2i(mapRightShiftX(x2), y2);
  glVertex2i(mapRightShiftX(x3), y3);
  glVertex2i(mapRightShiftX(x4), y4);
  glEnd();

  int ix1 = mapRightShiftX(x1 + 1);
  int iy1 = y1 - 5;
  int ix2 = mapRightShiftX(x2 + 1);
  int iy2 = y2 + 5;
  int ix3 = mapRightShiftX(x3 + 4);
  int iy3 = y3 + 4;
  int ix4 = mapRightShiftX(x4 + 4);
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

void drawSmallWindowSet(int x1, int y1, int x2, int y2, int x3, int y3, int x4,
                        int y4) {
  glColor3f(0.235f, 0.314f, 0.333f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(x1), y1);
  glVertex2i(mapRightShiftX(x2), y2);
  glVertex2i(mapRightShiftX(x3), y3);
  glVertex2i(mapRightShiftX(x4), y4);
  glEnd();

  int ix1 = mapRightShiftX(x1 - 1);
  int iy1 = y1 - 5;
  int ix2 = mapRightShiftX(x2 - 1);
  int iy2 = y2 + 1;
  int ix3 = mapRightShiftX(x3 + 3);
  int iy3 = y3 + 2;
  int ix4 = mapRightShiftX(x4 + 3);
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

void drawRightSideBuilding4Window(int x1, int y1, int x2, int y2, int x3,
                                  int y3, int x4, int y4) {
  glColor3f(0.910f, 0.835f, 0.682f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(x1), y1);
  glVertex2i(mapRightShiftX(x2), y2);
  glVertex2i(mapRightShiftX(x3), y3);
  glVertex2i(mapRightShiftX(x4), y4);
  glEnd();

  glColor3f(0.373f, 0.592f, 0.651f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(x1 - 2), y1 - 5);
  glVertex2i(mapRightShiftX(x2 - 2), y2 + 4);
  glVertex2i(mapRightShiftX(x3 + 2), y3 + 5);
  glVertex2i(mapRightShiftX(x4 + 2), y4 - 3);
  glEnd();

  glColor3f(0.608f, 0.749f, 0.765f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(x1 - 2), y1 - 18);
  glVertex2i(mapRightShiftX(x2 - 2), y2 + 14);
  glVertex2i(mapRightShiftX(x3 + 2), y3 + 14);
  glVertex2i(mapRightShiftX(x4 + 2), y4 - 14);
  glEnd();
}

void drawRearBuildingWindow(int x1, int y1, int x2, int y2, int x3, int y3,
                            int x4, int y4) {
  glColor3f(0.443f, 0.600f, 0.635f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(x1), y1);
  glVertex2i(mapRightShiftX(x2), y2);
  glVertex2i(mapRightShiftX(x3), y3);
  glVertex2i(mapRightShiftX(x4), y4);
  glEnd();

  int ix1 = mapRightShiftX(x1 - 2);
  int iy1 = y1 - 1;
  int ix2 = mapRightShiftX(x2 - 2);
  int iy2 = y2 + 2;
  int ix3 = mapRightShiftX(x3 + 2);
  int iy3 = y3 + 2;
  int ix4 = mapRightShiftX(x4 + 2);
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

void drawRearBuildingLeftWindow(int x1, int y1, int x2, int y2, int x3, int y3,
                                int x4, int y4) {
  glColor3f(0.333f, 0.486f, 0.541f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(x1), y1);
  glVertex2i(mapRightShiftX(x2), y2);
  glVertex2i(mapRightShiftX(x3), y3);
  glVertex2i(mapRightShiftX(x4), y4);
  glEnd();

  glColor3f(0.447f, 0.639f, 0.655f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(x1 - 2), y1 - 4);
  glVertex2i(mapRightShiftX(x2 - 2), y2 + 2);
  glVertex2i(mapRightShiftX(x3 + 2), y3 + 2);
  glVertex2i(mapRightShiftX(x4 + 2), y4 - 2);
  glEnd();
}

void drawRearMostMiddleWindow(int x1, int y1, int x2, int y2, int x3, int y3,
                              int x4, int y4) {
  glColor3f(0.478f, 0.576f, 0.624f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(x1), y1);
  glVertex2i(mapRightShiftX(x2), y2);
  glVertex2i(mapRightShiftX(x3), y3);
  glVertex2i(mapRightShiftX(x4), y4);
  glEnd();

  glColor3f(0.443f, 0.624f, 0.722f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(x1 - 1), y1 - 2);
  glVertex2i(mapRightShiftX(x2 - 1), y2 + 2);
  glVertex2i(mapRightShiftX(x3 + 2), y3 + 1);
  glVertex2i(mapRightShiftX(x4 + 2), y4 - 2);
  glEnd();
}

void drawRearMostMiddleBuilding() {
  glPushMatrix();

  glColor3f(0.537f, 0.604f, 0.643f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(949), 496);
  glVertex2i(mapRightShiftX(904), 494);
  glVertex2i(mapRightShiftX(904), 561);
  glVertex2i(mapRightShiftX(949), 561);
  glEnd();

  glColor3f(0.604f, 0.667f, 0.663f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(946), 561);
  glVertex2i(mapRightShiftX(946), 564);
  glVertex2i(mapRightShiftX(904), 564);
  glVertex2i(mapRightShiftX(904), 561);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(946), 540);
  glVertex2i(mapRightShiftX(946), 536);
  glVertex2i(mapRightShiftX(904), 536);
  glVertex2i(mapRightShiftX(904), 540);
  glEnd();

  drawRearMostMiddleWindow(922, 555, 922, 542, 911, 543, 911, 555);
  drawRearMostMiddleWindow(941, 555, 941, 543, 931, 543, 931, 556);
  drawRearMostMiddleWindow(923, 533, 923, 516, 912, 516, 912, 533);

  glPopMatrix();
}

void drawRightSideBuildingTopStrip() {
  glColor3f(0.518f, 0.525f, 0.431f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1158), 710);
  glVertex2i(mapRightShiftX(1158), 701);
  glVertex2i(mapRightShiftX(1101), 700);
  glVertex2i(mapRightShiftX(1101), 711);
  glEnd();
}

void drawRightSideBuildingTopmostShape() {
  glColor3f(0.361f, 0.392f, 0.365f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1157), 722);
  glVertex2i(mapRightShiftX(1156), 710);
  glVertex2i(mapRightShiftX(1101), 711);
  glVertex2i(mapRightShiftX(1101), 722);
  glEnd();
}

void drawRightSideBuildingTopLayerShape() {
  glColor3f(0.569f, 0.553f, 0.431f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1157), 700);
  glVertex2i(mapRightShiftX(1157), 670);
  glVertex2i(mapRightShiftX(1101), 662);
  glVertex2i(mapRightShiftX(1101), 699);
  glEnd();
}

void drawRearBackgroundBuildingWithWindows() {
  glColor3f(0.439f, 0.596f, 0.631f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1039), 511);
  glVertex2i(mapRightShiftX(978), 510);
  glVertex2i(mapRightShiftX(978), 613);
  glVertex2i(mapRightShiftX(1039), 613);
  glEnd();

  glColor3f(0.361f, 0.522f, 0.565f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1039), 625);
  glVertex2i(mapRightShiftX(1039), 613);
  glVertex2i(mapRightShiftX(978), 613);
  glVertex2i(mapRightShiftX(975), 625);
  glEnd();

  glColor3f(0.882f, 0.847f, 0.565f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(975), 625);
  glVertex2i(mapRightShiftX(978), 613);
  glVertex2i(mapRightShiftX(946), 601);
  glVertex2i(mapRightShiftX(943), 610);
  glEnd();

  glColor3f(0.886f, 0.827f, 0.471f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(978), 614);
  glVertex2i(mapRightShiftX(978), 511);
  glVertex2i(mapRightShiftX(946), 506);
  glVertex2i(mapRightShiftX(946), 601);
  glEnd();

  glColor3f(0.494f, 0.612f, 0.608f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(978), 576);
  glVertex2i(mapRightShiftX(978), 569);
  glVertex2i(mapRightShiftX(1038), 570);
  glVertex2i(mapRightShiftX(1038), 576);
  glEnd();

  glColor3f(0.941f, 0.875f, 0.631f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(978), 569);
  glVertex2i(mapRightShiftX(946), 562);
  glVertex2i(mapRightShiftX(946), 568);
  glVertex2i(mapRightShiftX(978), 577);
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

void drawMiddleBuildingBehind() {
  glPushMatrix();

  glColor3f(0.827f, 0.612f, 0.400f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1157), 773);
  glVertex2i(mapRightShiftX(1157), 388);
  glVertex2i(mapRightShiftX(1271), 351);
  glVertex2i(mapRightShiftX(1271), 816);
  glEnd();

  glColor3f(0.459f, 0.337f, 0.263f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1157), 774);
  glVertex2i(mapRightShiftX(1271), 817);
  glVertex2i(mapRightShiftX(1271), 801);
  glVertex2i(mapRightShiftX(1157), 758);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1148), 769);
  glVertex2i(mapRightShiftX(1270), 817);
  glVertex2i(mapRightShiftX(1269), 797);
  glVertex2i(mapRightShiftX(1158), 754);
  glEnd();

  glColor3f(0.282f, 0.278f, 0.341f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1270), 354);
  glVertex2i(mapRightShiftX(1288), 347);
  glVertex2i(mapRightShiftX(1288), 817);
  glVertex2i(mapRightShiftX(1270), 817);
  glEnd();

  glColor3f(0.914f, 0.749f, 0.518f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1270), 679);
  glVertex2i(mapRightShiftX(1158), 654);
  glVertex2i(mapRightShiftX(1158), 663);
  glVertex2i(mapRightShiftX(1270), 690);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1158), 575);
  glVertex2i(mapRightShiftX(1158), 564);
  glVertex2i(mapRightShiftX(1270), 572);
  glVertex2i(mapRightShiftX(1270), 583);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1158), 480);
  glVertex2i(mapRightShiftX(1158), 470);
  glVertex2i(mapRightShiftX(1270), 460);
  glVertex2i(mapRightShiftX(1270), 470);
  glEnd();

  glColor3f(0.596f, 0.459f, 0.361f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1101), 673);
  glVertex2i(mapRightShiftX(1101), 496);
  glVertex2i(mapRightShiftX(1158), 496);
  glVertex2i(mapRightShiftX(1158), 690);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1157), 664);
  glVertex2i(mapRightShiftX(1101), 648);
  glVertex2i(mapRightShiftX(1101), 661);
  glVertex2i(mapRightShiftX(1157), 679);
  glEnd();

  glColor3f(0.957f, 0.757f, 0.565f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1157), 664);
  glVertex2i(mapRightShiftX(1157), 657);
  glVertex2i(mapRightShiftX(1101), 641);
  glVertex2i(mapRightShiftX(1101), 648);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1101), 649);
  glVertex2i(mapRightShiftX(1101), 647);
  glVertex2i(mapRightShiftX(1157), 664);
  glVertex2i(mapRightShiftX(1157), 666);
  glEnd();

  drawSmallWindowSet(1123, 633, 1123, 591, 1109, 589, 1109, 630);
  drawSmallWindowSet(1147, 640, 1147, 594, 1132, 592, 1132, 636);
  drawSmallWindowSet(1148, 551, 1148, 505, 1132, 505, 1132, 551);
  drawSmallWindowSet(1123, 549, 1123, 506, 1108, 506, 1108, 549);

  glColor3f(0.824f, 0.631f, 0.439f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1258), 449);
  glVertex2i(mapRightShiftX(1258), 355);
  glVertex2i(mapRightShiftX(1159), 388);
  glVertex2i(mapRightShiftX(1159), 459);
  glEnd();

  glColor3f(0.298f, 0.502f, 0.675f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1199), 375);
  glVertex2i(mapRightShiftX(1224), 366);
  glVertex2i(mapRightShiftX(1224), 447);
  glVertex2i(mapRightShiftX(1199), 452);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glLineWidth(2.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2i(mapRightShiftX(1199 + 2), 375 + 2);
  glVertex2i(mapRightShiftX(1224 + 2), 366 + 2);
  glVertex2i(mapRightShiftX(1224 + 2), 447 + 2);
  glVertex2i(mapRightShiftX(1199 + 2), 452 + 2);
  glEnd();
  glLineWidth(1.0f);

  glColor3f(0.298f, 0.502f, 0.675f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1255), 444);
  glVertex2i(mapRightShiftX(1255), 358);
  glVertex2i(mapRightShiftX(1234), 365);
  glVertex2i(mapRightShiftX(1234), 446);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glLineWidth(2.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2i(mapRightShiftX(1255 + 2), 444 + 2);
  glVertex2i(mapRightShiftX(1255 + 2), 358 + 2);
  glVertex2i(mapRightShiftX(1234 + 2), 365 + 2);
  glVertex2i(mapRightShiftX(1234 + 2), 446 + 2);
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

void drawRightSideBackgroundLayers() {
  drawRearMostMiddleBuilding();
  drawMiddleBuildingBehind();
  drawRearBackgroundBuildingWithWindows();
}

void drawRightSideForegroundBuildings() {
  glColor3f(0.769f, 0.498f, 0.239f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1427), 461);
  glVertex2i(mapRightShiftX(1427), 252);
  glVertex2i(mapRightShiftX(1317), 289);
  glVertex2i(mapRightShiftX(1317), 461);
  glEnd();

  glColor3f(0.631f, 0.412f, 0.227f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1536), 461);
  glVertex2i(mapRightShiftX(1536), 213);
  glVertex2i(mapRightShiftX(1457), 242);
  glVertex2i(mapRightShiftX(1457), 461);
  glEnd();

  glColor3f(0.769f, 0.490f, 0.235f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1427), 461);
  glVertex2i(mapRightShiftX(1427), 252);
  glVertex2i(mapRightShiftX(1317), 289);
  glVertex2i(mapRightShiftX(1317), 461);
  glEnd();

  glColor3f(0.259f, 0.455f, 0.627f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1364), 448);
  glVertex2i(mapRightShiftX(1364), 276);
  glVertex2i(mapRightShiftX(1332), 288);
  glVertex2i(mapRightShiftX(1332), 448);
  glEnd();

  glColor3f(0.886f, 0.596f, 0.247f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1286), 541);
  glVertex2i(mapRightShiftX(1536), 554);
  glVertex2i(mapRightShiftX(1536), 717);
  glVertex2i(mapRightShiftX(1286), 664);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1288), 542);
  glVertex2i(mapRightShiftX(1288), 539);
  glVertex2i(mapRightShiftX(1535), 556);
  glVertex2i(mapRightShiftX(1535), 559);
  glEnd();

  glColor3f(0.957f, 0.792f, 0.580f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1535), 554);
  glVertex2i(mapRightShiftX(1536), 536);
  glVertex2i(mapRightShiftX(1286), 525);
  glVertex2i(mapRightShiftX(1286), 539);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1286), 525);
  glVertex2i(mapRightShiftX(1286), 522);
  glVertex2i(mapRightShiftX(1536), 534);
  glVertex2i(mapRightShiftX(1536), 536);
  glEnd();

  glColor3f(0.957f, 0.792f, 0.580f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1536), 534);
  glVertex2i(mapRightShiftX(1536), 466);
  glVertex2i(mapRightShiftX(1286), 463);
  glVertex2i(mapRightShiftX(1286), 522);
  glEnd();

  glColor3f(0.929f, 0.753f, 0.537f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1286), 463);
  glVertex2i(mapRightShiftX(1303), 463);
  glVertex2i(mapRightShiftX(1303), 285);
  glVertex2i(mapRightShiftX(1286), 294);
  glEnd();

  glColor3f(0.467f, 0.408f, 0.392f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1303), 285);
  glVertex2i(mapRightShiftX(1318), 287);
  glVertex2i(mapRightShiftX(1318), 463);
  glVertex2i(mapRightShiftX(1303), 463);
  glEnd();

  glColor3f(0.824f, 0.690f, 0.522f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1451), 237);
  glVertex2i(mapRightShiftX(1452), 463);
  glVertex2i(mapRightShiftX(1426), 463);
  glVertex2i(mapRightShiftX(1426), 245);
  glEnd();

  glColor3f(0.384f, 0.341f, 0.329f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1458), 463);
  glVertex2i(mapRightShiftX(1458), 238);
  glVertex2i(mapRightShiftX(1452), 237);
  glVertex2i(mapRightShiftX(1452), 463);
  glEnd();

  glColor3f(0.894f, 0.722f, 0.510f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1536), 734);
  glVertex2i(mapRightShiftX(1536), 717);
  glVertex2i(mapRightShiftX(1285), 666);
  glVertex2i(mapRightShiftX(1285), 679);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1287), 666);
  glVertex2i(mapRightShiftX(1287), 664);
  glVertex2i(mapRightShiftX(1536), 714);
  glVertex2i(mapRightShiftX(1536), 717);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1287), 681);
  glVertex2i(mapRightShiftX(1284), 678);
  glVertex2i(mapRightShiftX(1536), 733);
  glVertex2i(mapRightShiftX(1536), 735);
  glEnd();

  glColor3f(0.933f, 0.624f, 0.263f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1536), 894);
  glVertex2i(mapRightShiftX(1536), 880);
  glVertex2i(mapRightShiftX(1286), 795);
  glVertex2i(mapRightShiftX(1286), 808);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1286), 795);
  glVertex2i(mapRightShiftX(1536), 880);
  glVertex2i(mapRightShiftX(1536), 735);
  glVertex2i(mapRightShiftX(1286), 681);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1287), 795);
  glVertex2i(mapRightShiftX(1287), 793);
  glVertex2i(mapRightShiftX(1535), 879);
  glVertex2i(mapRightShiftX(1535), 881);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1285), 806);
  glVertex2i(mapRightShiftX(1286), 808);
  glVertex2i(mapRightShiftX(1535), 896);
  glVertex2i(mapRightShiftX(1535), 893);
  glEnd();

  glColor3f(0.867f, 0.710f, 0.486f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1286), 808);
  glVertex2i(mapRightShiftX(1535), 896);
  glVertex2i(mapRightShiftX(1536), 952);
  glVertex2i(mapRightShiftX(1276), 846);
  glEnd();

  glColor3f(0.247f, 0.435f, 0.604f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1425), 447);
  glVertex2i(mapRightShiftX(1425), 301);
  glVertex2i(mapRightShiftX(1382), 313);
  glVertex2i(mapRightShiftX(1382), 447);
  glEnd();
  drawOutline(1425, 447, 1425, 301, 1382, 313, 1382, 447);

  glColor3f(0.220f, 0.400f, 0.565f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1536), 443);
  glVertex2i(mapRightShiftX(1536), 290);
  glVertex2i(mapRightShiftX(1476), 305);
  glVertex2i(mapRightShiftX(1476), 443);
  glEnd();
  drawOutline(1536, 443, 1536, 290, 1476, 305, 1476, 443);

  drawRightBuildingWindow(1354, 797, 1356, 712, 1312, 704, 1313, 783);
  drawRightBuildingWindow(1428, 817, 1428, 729, 1378, 719, 1378, 804);
  drawRightBuildingWindow(1517, 847, 1517, 749, 1457, 736, 1457, 830);

  glColor3f(0.875f, 0.722f, 0.522f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1269), 843);
  glVertex2i(mapRightShiftX(1268), 851);
  glVertex2i(mapRightShiftX(1536), 964);
  glVertex2i(mapRightShiftX(1536), 952);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1536), 952);
  glVertex2i(mapRightShiftX(1535), 938);
  glVertex2i(mapRightShiftX(1278), 835);
  glVertex2i(mapRightShiftX(1276), 846);
  glEnd();

  glColor3f(0.455f, 0.337f, 0.235f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1274), 842);
  glVertex2i(mapRightShiftX(1536), 950);
  glVertex2i(mapRightShiftX(1536), 952);
  glVertex2i(mapRightShiftX(1269), 843);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1278), 836);
  glVertex2i(mapRightShiftX(1278), 834);
  glVertex2i(mapRightShiftX(1535), 936);
  glVertex2i(mapRightShiftX(1536), 938);
  glEnd();

  glColor3f(0.80f, 0.60f, 0.40f);
  drawQuad(0.80f, 0.60f, 0.40f, 1290, 839, 1297, 811, 1286, 808, 1278, 834);
  drawQuad(0.80f, 0.60f, 0.40f, 1335, 858, 1342, 828, 1327, 822, 1319, 851);
  drawQuad(0.80f, 0.60f, 0.40f, 1383, 876, 1390, 845, 1374, 839, 1366, 869);
  drawQuad(0.80f, 0.60f, 0.40f, 1438, 898, 1445, 865, 1427, 858, 1418, 889);
  drawQuad(0.80f, 0.60f, 0.40f, 1497, 922, 1507, 886, 1485, 878, 1475, 912);

  drawRightBuildingWindow(1353, 656, 1353, 559, 1313, 559, 1313, 652);
  drawRightBuildingWindow(1429, 673, 1429, 566, 1378, 563, 1378, 664);
  drawRightBuildingWindow(1517, 691, 1517, 573, 1457, 570, 1457, 679);

  glColor3f(0.945f, 0.741f, 0.408f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1101), 415);
  glVertex2i(mapRightShiftX(1037), 434);
  glVertex2i(mapRightShiftX(1037), 691);
  glVertex2i(mapRightShiftX(1101), 721);
  glEnd();

  glColor3f(0.573f, 0.537f, 0.424f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1101), 664);
  glVertex2i(mapRightShiftX(1157), 671);
  glVertex2i(mapRightShiftX(1157), 721);
  glVertex2i(mapRightShiftX(1101), 721);
  glEnd();

  glColor3f(0.514f, 0.518f, 0.427f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1037), 615);
  glVertex2i(mapRightShiftX(1037), 607);
  glVertex2i(mapRightShiftX(1101), 624);
  glVertex2i(mapRightShiftX(1101), 632);
  glEnd();

  glColor3f(0.502f, 0.400f, 0.184f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1101), 711);
  glVertex2i(mapRightShiftX(1101), 701);
  glVertex2i(mapRightShiftX(1037), 674);
  glVertex2i(mapRightShiftX(1037), 682);
  glEnd();

  glColor3f(0.514f, 0.518f, 0.427f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1101), 700);
  glVertex2i(mapRightShiftX(1157), 700);
  glVertex2i(mapRightShiftX(1157), 710);
  glVertex2i(mapRightShiftX(1101), 711);
  glEnd();

  drawRightSideBuilding4Window(1057, 668, 1057, 627, 1046, 624, 1046, 664);
  drawRightSideBuilding4Window(1074, 673, 1074, 633, 1062, 630, 1062, 670);
  drawRightSideBuilding4Window(1092, 682, 1092, 640, 1080, 636, 1080, 677);
  drawRightSideBuilding4Window(1056, 599, 1056, 559, 1046, 558, 1046, 596);
  drawRightSideBuilding4Window(1074, 602, 1074, 561, 1062, 559, 1062, 600);
  drawRightSideBuilding4Window(1093, 608, 1093, 565, 1080, 562, 1080, 605);

  glColor3f(0.933f, 0.741f, 0.502f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1287), 483);
  glVertex2i(mapRightShiftX(1253), 439);
  glVertex2i(mapRightShiftX(1536), 421);
  glVertex2i(mapRightShiftX(1536), 483);
  glEnd();

  glColor3f(0.831f, 0.416f, 0.286f);
  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1314), 483);
  glVertex2i(mapRightShiftX(1284), 436);
  glVertex2i(mapRightShiftX(1262), 436);
  glVertex2i(mapRightShiftX(1295), 483);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1351), 483);
  glVertex2i(mapRightShiftX(1321), 436);
  glVertex2i(mapRightShiftX(1299), 436);
  glVertex2i(mapRightShiftX(1332), 483);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1388), 483);
  glVertex2i(mapRightShiftX(1358), 436);
  glVertex2i(mapRightShiftX(1336), 436);
  glVertex2i(mapRightShiftX(1369), 483);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1425), 483);
  glVertex2i(mapRightShiftX(1395), 436);
  glVertex2i(mapRightShiftX(1373), 436);
  glVertex2i(mapRightShiftX(1406), 483);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1462), 483);
  glVertex2i(mapRightShiftX(1432), 436);
  glVertex2i(mapRightShiftX(1410), 436);
  glVertex2i(mapRightShiftX(1443), 483);
  glEnd();

  glBegin(GL_POLYGON);
  glVertex2i(mapRightShiftX(1499), 483);
  glVertex2i(mapRightShiftX(1469), 436);
  glVertex2i(mapRightShiftX(1447), 436);
  glVertex2i(mapRightShiftX(1480), 483);
  glEnd();
}

struct Point2f {
  float x;
  float y;
};

struct Point2i {
  int x;
  int y;
};

static void drawFilledCircleCurrentColor(float cx, float cy, float r,
                                         int segments = 24) {
  if (segments < 12)
    segments = 12;
  glBegin(GL_POLYGON);
  for (int i = 0; i < segments; ++i) {
    float a = (2.0f * 3.1415926f * i) / (float)segments;
    glVertex2f(cx + cosf(a) * r, cy + sinf(a) * r);
  }
  glEnd();
}

static void setTreeGradientColor(int y, int minY, int maxY) {
  float topR = 0.659f, topG = 0.745f, topB = 0.447f;
  float bottomR = 0.180f, bottomG = 0.420f, bottomB = 0.160f;

  float t = 0.0f;
  if (maxY != minY)
    t = (float)(y - minY) / (float)(maxY - minY);

  if (t < 0.0f)
    t = 0.0f;
  if (t > 1.0f)
    t = 1.0f;

  float r = bottomR + (topR - bottomR) * t;
  float g = bottomG + (topG - bottomG) * t;
  float b = bottomB + (topB - bottomB) * t;

  // Apply mode-based tinting
  if (mode == 1) { // Evening: warm tint
    r *= 1.1f;
    g *= 0.85f;
    b *= 0.75f;
  } else if (mode == 2) { // Night: dark blue tint
    r *= 0.4f;
    g *= 0.45f;
    b *= 0.65f;
  }

  glColor3f(r, g, b);
}

static std::vector<Point2f> catmullRomVector(const std::vector<Point2f> &pts,
                                             int samplesPerSeg) {
  std::vector<Point2f> out;
  int n = (int)pts.size();
  if (n < 4)
    return out;

  for (int i = 0; i <= n - 4; ++i) {
    const Point2f &p0 = pts[i];
    const Point2f &p1 = pts[i + 1];
    const Point2f &p2 = pts[i + 2];
    const Point2f &p3 = pts[i + 3];

    for (int s = 0; s < samplesPerSeg; ++s) {
      float t = (float)s / (float)samplesPerSeg;
      float t2 = t * t;
      float t3 = t2 * t;

      float x = 0.5f * ((2.0f * p1.x) + (-p0.x + p2.x) * t +
                        (2.0f * p0.x - 5.0f * p1.x + 4.0f * p2.x - p3.x) * t2 +
                        (-p0.x + 3.0f * p1.x - 3.0f * p2.x + p3.x) * t3);
      float y = 0.5f * ((2.0f * p1.y) + (-p0.y + p2.y) * t +
                        (2.0f * p0.y - 5.0f * p1.y + 4.0f * p2.y - p3.y) * t2 +
                        (-p0.y + 3.0f * p1.y - 3.0f * p2.y + p3.y) * t3);

      out.push_back({x, y});
    }
  }
  out.push_back(pts[n - 2]);
  out.push_back(pts[n - 1]);
  return out;
}

static void drawTapered(float length, float baseW, float tipW) {
  float hb = baseW * 0.5f;
  float ht = tipW * 0.5f;

  glBegin(GL_POLYGON);
  glVertex2f(-hb, 0.0f);
  glVertex2f(hb, 0.0f);
  glVertex2f(ht, length);
  glVertex2f(-ht, length);
  glEnd();
}

static Point2f makePoint(float x, float y) {
  Point2f p;
  p.x = x;
  p.y = y;
  return p;
}

static Point2f addPoint(const Point2f &a, const Point2f &b) {
  return makePoint(a.x + b.x, a.y + b.y);
}

static Point2f subPoint(const Point2f &a, const Point2f &b) {
  return makePoint(a.x - b.x, a.y - b.y);
}

static Point2f mulPoint(const Point2f &a, float s) {
  return makePoint(a.x * s, a.y * s);
}

static float lenPoint(const Point2f &a) {
  return (float)sqrt(a.x * a.x + a.y * a.y);
}

static Point2f lerpPoint(const Point2f &a, const Point2f &b, float t) {
  return makePoint(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t);
}

static float distPoint(const Point2f &a, const Point2f &b) {
  float dx = b.x - a.x;
  float dy = b.y - a.y;
  return (float)sqrt(dx * dx + dy * dy);
}

static Point2f catmullRomCentripetal(const Point2f &p0, const Point2f &p1,
                                     const Point2f &p2, const Point2f &p3,
                                     float t) {
  const float alpha = 0.5f;
  const float eps = 0.0001f;

  float t0 = 0.0f;
  float t1 = t0 + (float)pow(distPoint(p0, p1), alpha);
  float t2 = t1 + (float)pow(distPoint(p1, p2), alpha);
  float t3 = t2 + (float)pow(distPoint(p2, p3), alpha);

  if (t1 - t0 < eps)
    t1 = t0 + eps;
  if (t2 - t1 < eps)
    t2 = t1 + eps;
  if (t3 - t2 < eps)
    t3 = t2 + eps;

  float tt = t1 + (t2 - t1) * t;

  Point2f A1 = lerpPoint(p0, p1, (tt - t0) / (t1 - t0));
  Point2f A2 = lerpPoint(p1, p2, (tt - t1) / (t2 - t1));
  Point2f A3 = lerpPoint(p2, p3, (tt - t2) / (t3 - t2));

  Point2f B1 = lerpPoint(A1, A2, (tt - t0) / (t2 - t0));
  Point2f B2 = lerpPoint(A2, A3, (tt - t1) / (t3 - t1));

  return lerpPoint(B1, B2, (tt - t1) / (t2 - t1));
}

static void buildSmoothPolyline(const Point2f *pts, int count,
                                int samplesPerSegment,
                                std::vector<Point2f> &out) {
  out.clear();
  if (!pts || count < 2)
    return;
  if (samplesPerSegment < 2)
    samplesPerSegment = 2;

  for (int i = 0; i < count - 1; i++) {
    const Point2f &p0 = pts[(i == 0) ? 0 : (i - 1)];
    const Point2f &p1 = pts[i];
    const Point2f &p2 = pts[i + 1];
    const Point2f &p3 = pts[(i + 2 >= count) ? (count - 1) : (i + 2)];

    int start = (i == 0) ? 0 : 1;
    for (int j = start; j <= samplesPerSegment; j++) {
      float t = (float)j / (float)samplesPerSegment;
      out.push_back(catmullRomCentripetal(p0, p1, p2, p3, t));
    }
  }
}

static void resamplePolylineByDistance(const std::vector<Point2f> &in,
                                       float step, std::vector<Point2f> &out) {
  out.clear();
  if (in.size() < 2)
    return;
  if (step <= 0.0f) {
    out = in;
    return;
  }

  const float eps = 0.0001f;

  Point2f current = in[0];
  out.push_back(current);

  float carry = 0.0f;
  for (size_t i = 1; i < in.size(); i++) {
    Point2f next = in[i];
    Point2f seg = subPoint(next, current);
    float segLen = lenPoint(seg);

    if (segLen < eps) {
      current = next;
      continue;
    }

    Point2f dir = makePoint(seg.x / segLen, seg.y / segLen);

    while (carry + segLen >= step) {
      float move = step - carry;
      current = addPoint(current, mulPoint(dir, move));
      out.push_back(current);
      segLen -= move;
      carry = 0.0f;
    }

    carry += segLen;
    current = next;
  }

  if (out.empty() || distPoint(out.back(), in.back()) > 0.01f) {
    out.push_back(in.back());
  }
}

static void buildXOffsetCurve(const std::vector<Point2f> &center, float dx,
                              std::vector<Point2f> &out) {
  out.clear();
  out.resize(center.size());

  for (size_t i = 0; i < center.size(); i++) {
    out[i] = makePoint(center[i].x + dx, center[i].y);
  }
}

static void drawLineStrip(const std::vector<Point2f> &pts) {
  glBegin(GL_LINE_STRIP);
  for (size_t i = 0; i < pts.size(); i++) {
    glVertex2f(pts[i].x, pts[i].y);
  }
  glEnd();
}

static void drawQuadFilled(const Point2f &p1, const Point2f &p2,
                           const Point2f &p3, const Point2f &p4, float r,
                           float g, float b) {
  glColor3f(r, g, b);
  glBegin(GL_POLYGON);
  glVertex2f(p1.x, p1.y);
  glVertex2f(p2.x, p2.y);
  glVertex2f(p3.x, p3.y);
  glVertex2f(p4.x, p4.y);
  glEnd();
}

static void drawQuadOutline(const Point2f &p1, const Point2f &p2,
                            const Point2f &p3, const Point2f &p4, float r,
                            float g, float b) {
  glColor3f(r, g, b);
  glBegin(GL_LINE_LOOP);
  glVertex2f(p1.x, p1.y);
  glVertex2f(p2.x, p2.y);
  glVertex2f(p3.x, p3.y);
  glVertex2f(p4.x, p4.y);
  glEnd();
}

static float quadBezier(float a, float b, float c, float t) {
  float u = 1.0f - t;
  return u * u * a + 2.0f * u * t * b + t * t * c;
}

static void drawNaturalWideCurve(const Point2f &p0, const Point2f &p1,
                                 const Point2f &p2, float width, float r,
                                 float g, float b, int samples = 120) {
  if (samples < 16)
    samples = 16;
  if (width < 1.0f)
    width = 1.0f;
  float halfW = width * 0.5f;

  glColor3f(r, g, b);
  glBegin(GL_TRIANGLE_STRIP);
  for (int i = 0; i <= samples; ++i) {
    float t = (float)i / (float)samples;
    float x = quadBezier(p0.x, p1.x, p2.x, t);
    float y = quadBezier(p0.y, p1.y, p2.y, t);

    float tPrev = (i > 0) ? (float)(i - 1) / (float)samples : t;
    float tNext = (i < samples) ? (float)(i + 1) / (float)samples : t;

    float xPrev = quadBezier(p0.x, p1.x, p2.x, tPrev);
    float yPrev = quadBezier(p0.y, p1.y, p2.y, tPrev);
    float xNext = quadBezier(p0.x, p1.x, p2.x, tNext);
    float yNext = quadBezier(p0.y, p1.y, p2.y, tNext);

    float tx = xNext - xPrev;
    float ty = yNext - yPrev;
    float len = sqrtf(tx * tx + ty * ty);
    if (len < 0.0001f) {
      tx = 0.0f;
      ty = 1.0f;
      len = 1.0f;
    }
    tx /= len;
    ty /= len;

    float nx = -ty;
    float ny = tx;

    glVertex2f(x + nx * halfW, y + ny * halfW);
    glVertex2f(x - nx * halfW, y - ny * halfW);
  }
  glEnd();

  // Black border on both sides of the wide curve
  glColor3f(0.0f, 0.0f, 0.0f);
  glLineWidth(1.5f);
  glBegin(GL_LINE_STRIP);
  for (int i = 0; i <= samples; ++i) {
    float t = (float)i / (float)samples;
    float x = quadBezier(p0.x, p1.x, p2.x, t);
    float y = quadBezier(p0.y, p1.y, p2.y, t);

    float tPrev = (i > 0) ? (float)(i - 1) / (float)samples : t;
    float tNext = (i < samples) ? (float)(i + 1) / (float)samples : t;
    float xPrev = quadBezier(p0.x, p1.x, p2.x, tPrev);
    float yPrev = quadBezier(p0.y, p1.y, p2.y, tPrev);
    float xNext = quadBezier(p0.x, p1.x, p2.x, tNext);
    float yNext = quadBezier(p0.y, p1.y, p2.y, tNext);

    float tx = xNext - xPrev;
    float ty = yNext - yPrev;
    float len = sqrtf(tx * tx + ty * ty);
    if (len < 0.0001f) {
      tx = 0.0f;
      ty = 1.0f;
      len = 1.0f;
    }
    tx /= len;
    ty /= len;

    float nx = -ty;
    float ny = tx;
    glVertex2f(x + nx * halfW, y + ny * halfW);
  }
  glEnd();

  glBegin(GL_LINE_STRIP);
  for (int i = 0; i <= samples; ++i) {
    float t = (float)i / (float)samples;
    float x = quadBezier(p0.x, p1.x, p2.x, t);
    float y = quadBezier(p0.y, p1.y, p2.y, t);

    float tPrev = (i > 0) ? (float)(i - 1) / (float)samples : t;
    float tNext = (i < samples) ? (float)(i + 1) / (float)samples : t;
    float xPrev = quadBezier(p0.x, p1.x, p2.x, tPrev);
    float yPrev = quadBezier(p0.y, p1.y, p2.y, tPrev);
    float xNext = quadBezier(p0.x, p1.x, p2.x, tNext);
    float yNext = quadBezier(p0.y, p1.y, p2.y, tNext);

    float tx = xNext - xPrev;
    float ty = yNext - yPrev;
    float len = sqrtf(tx * tx + ty * ty);
    if (len < 0.0001f) {
      tx = 0.0f;
      ty = 1.0f;
      len = 1.0f;
    }
    tx /= len;
    ty /= len;

    float nx = -ty;
    float ny = tx;
    glVertex2f(x - nx * halfW, y - ny * halfW);
  }
  glEnd();
}

static void drawFilledCircle(float cx, float cy, float radius, float r, float g,
                             float b, int segments = 72) {
  if (segments < 12)
    segments = 12;

  glColor3f(r, g, b);
  glBegin(GL_TRIANGLE_FAN);
  glVertex2f(cx, cy);
  for (int i = 0; i <= segments; i++) {
    float t = (2.0f * 3.1415926f * i) / (float)segments;
    float x = cx + cosf(t) * radius;
    float y = cy + sinf(t) * radius;
    glVertex2f(x, y);
  }
  glEnd();
}

static void drawFilledRing(float cx, float cy, float innerR, float outerR,
                           float r, float g, float b, int segments = 96) {
  if (segments < 12)
    segments = 12;
  if (outerR < innerR) {
    float tmp = innerR;
    innerR = outerR;
    outerR = tmp;
  }

  glColor3f(r, g, b);
  glBegin(GL_TRIANGLE_STRIP);
  for (int i = 0; i <= segments; i++) {
    float t = (2.0f * 3.1415926f * i) / (float)segments;
    float ct = cosf(t);
    float st = sinf(t);
    glVertex2f(cx + ct * innerR, cy + st * innerR);
    glVertex2f(cx + ct * outerR, cy + st * outerR);
  }
  glEnd();
}

static void drawOutlinedBitmapText(const char *text, float x, float y,
                                   void *font, float fillR, float fillG,
                                   float fillB) {
  // Draw 1px black outline around bitmap text for readability.
  glColor3f(0.0f, 0.0f, 0.0f);
  for (int oy = -1; oy <= 1; oy++) {
    for (int ox = -1; ox <= 1; ox++) {
      if (ox == 0 && oy == 0)
        continue;
      glRasterPos2f(x + (float)ox, y + (float)oy);
      for (const char *c = text; *c != '\0'; ++c)
        glutBitmapCharacter(font, *c);
    }
  }

  glColor3f(fillR, fillG, fillB);
  glRasterPos2f(x, y);
  for (const char *c = text; *c != '\0'; ++c)
    glutBitmapCharacter(font, *c);
}

static void drawSlantedDots(const Point2f &p1, const Point2f &p2,
                            const Point2f &p3, const Point2f &p4, float gap) {
  if (gap < 1.0f)
    gap = 1.0f;

  int cols = (int)(1.0f / (gap / 120.0f));
  int rows = (int)(1.0f / (gap / 120.0f));
  if (cols < 3)
    cols = 3;
  if (rows < 3)
    rows = 3;

  glColor3f(0.0f, 0.0f, 0.0f);
  glPointSize(2.0f);
  glBegin(GL_POINTS);
  for (int i = 1; i < cols; i++) {
    float u = (float)i / (float)cols;
    Point2f top = lerpPoint(p1, p4, u);
    Point2f bottom = lerpPoint(p2, p3, u);

    for (int j = 1; j < rows; j++) {
      float v = (float)j / (float)rows;
      Point2f p = lerpPoint(top, bottom, v);
      glVertex2f(p.x, p.y);
    }
  }
  glEnd();
}

static void drawWindowPairLikeLeft(const Point2f &o1, const Point2f &o2,
                                   const Point2f &o3, const Point2f &o4) {
  Point2f i1 = makePoint(o1.x - 3.0f, o1.y - 5.0f);
  Point2f i2 = makePoint(o2.x - 3.0f, o2.y + 8.0f);
  Point2f i3 = makePoint(o3.x + 3.0f, o3.y + 4.0f);
  Point2f i4 = makePoint(o4.x + 3.0f, o4.y - 5.0f);

  drawQuadFilled(o1, o2, o3, o4, 0.224f, 0.161f, 0.067f);
  drawQuadOutline(o1, o2, o3, o4, 0.0f, 0.0f, 0.0f);
  drawQuadFilled(i1, i2, i3, i4, 0.216f, 0.384f, 0.541f);
  drawQuadOutline(i1, i2, i3, i4, 0.0f, 0.0f, 0.0f);
}

static void drawCabDetails() {
  // Dotted black fill inside the slanted yellow side panel.
  Point2f d1 = makePoint(981.0f, 282.0f);
  Point2f d2 = makePoint(981.0f, 260.0f);
  Point2f d3 = makePoint(882.0f, 357.0f);
  Point2f d4 = makePoint(882.0f, 374.0f);

  drawQuadFilled(d1, d2, d3, d4, 0.416f, 0.424f, 0.427f);
  drawQuadOutline(d1, d2, d3, d4, 0.0f, 0.0f, 0.0f);
  drawSlantedDots(d1, d2, d3, d4, 20.0f);

  // Three roof circles (r = 8).
  drawFilledCircle(1175.0f, 247.0f, 8.0f, 0.216f, 0.306f, 0.337f);
  drawFilledCircle(1105.0f, 242.0f, 8.0f, 0.216f, 0.306f, 0.337f);
  drawFilledCircle(1027.0f, 247.0f, 8.0f, 0.216f, 0.306f, 0.337f);

  // Door outer and inner.
  drawQuadFilled(makePoint(981.0f, 465.0f), makePoint(981.0f, 282.0f),
                 makePoint(966.0f, 292.0f), makePoint(966.0f, 468.0f), 0.643f,
                 0.553f, 0.271f);
  drawQuadOutline(makePoint(981.0f, 465.0f), makePoint(981.0f, 282.0f),
                  makePoint(966.0f, 292.0f), makePoint(966.0f, 468.0f), 0.0f,
                  0.0f, 0.0f);

  drawQuadFilled(makePoint(977.0f, 453.0f), makePoint(977.0f, 301.0f),
                 makePoint(970.0f, 307.0f), makePoint(970.0f, 456.0f), 0.149f,
                 0.200f, 0.220f);
  drawQuadOutline(makePoint(977.0f, 453.0f), makePoint(977.0f, 301.0f),
                  makePoint(970.0f, 307.0f), makePoint(970.0f, 456.0f), 0.0f,
                  0.0f, 0.0f);

  // Left window 1 (given) + additional windows using same style.
  drawWindowPairLikeLeft(makePoint(961.0f, 459.0f), makePoint(961.0f, 385.0f),
                         makePoint(946.0f, 393.0f), makePoint(946.0f, 462.0f));

  drawWindowPairLikeLeft(makePoint(939.0f, 461.0f), makePoint(939.0f, 400.0f),
                         makePoint(928.0f, 405.0f), makePoint(928.0f, 462.0f));

  drawWindowPairLikeLeft(makePoint(920.0f, 463.0f), makePoint(919.0f, 411.0f),
                         makePoint(910.0f, 415.0f), makePoint(910.0f, 466.0f));

  drawWindowPairLikeLeft(makePoint(902.0f, 467.0f), makePoint(902.0f, 420.0f),
                         makePoint(892.0f, 424.0f), makePoint(890.0f, 469.0f));
}

static void drawTopLayerPanels() {
  // Far back panel (draw first): sits behind the curved black cap.
  Point2f k1 = makePoint(1020.0f, 545.0f);
  Point2f k2 = makePoint(1019.0f, 519.0f);
  Point2f k3 = makePoint(910.0f, 507.0f);
  Point2f k4 = makePoint(909.0f, 522.0f);
  drawQuadFilled(k1, k2, k3, k4, 0.925f, 0.682f, 0.318f);
  drawQuadOutline(k1, k2, k3, k4, 0.0f, 0.0f, 0.0f);

  // Back panel (draw second): curved upper edge.
  const float bx1 = 1012.0f, byTopL = 544.0f;
  const float bx2 = 1119.0f, byTopR = 544.0f;
  const float bx3 = 1123.0f, byBotR = 513.0f;
  const float bx4 = 1012.0f, byBotL = 513.0f;
  const float bTopCtrlY = 560.0f;

  glColor3f(0.267f, 0.282f, 0.294f);
  glBegin(GL_POLYGON);
  for (int i = 0; i <= 80; i++) {
    float t = i / 80.0f;
    float x = bx1 + (bx2 - bx1) * t;
    float y = quadBezier(byTopL, bTopCtrlY, byTopR, t);
    glVertex2f(x, y);
  }
  glVertex2f(bx3, byBotR);
  glVertex2f(bx4, byBotL);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glLineWidth(2.0f);
  glBegin(GL_LINE_STRIP);
  for (int i = 0; i <= 80; i++) {
    float t = i / 80.0f;
    float x = bx1 + (bx2 - bx1) * t;
    float y = quadBezier(byTopL, bTopCtrlY, byTopR, t);
    glVertex2f(x, y);
  }
  glVertex2f(bx3, byBotR);
  glVertex2f(bx4, byBotL);
  glEnd();

  // Front panel.
  Point2f p1 = makePoint(1119.0f, 544.0f);
  Point2f p2 = makePoint(1121.0f, 524.0f);
  Point2f p3 = makePoint(1012.0f, 519.0f);
  Point2f p4 = makePoint(1012.0f, 544.0f);

  drawQuadFilled(p1, p2, p3, p4, 0.937f, 0.698f, 0.357f);
  drawQuadOutline(p1, p2, p3, p4, 0.0f, 0.0f, 0.0f);

  // Extra black line details.
  glColor3f(0.0f, 0.0f, 0.0f);
  glLineWidth(2.0f);

  glBegin(GL_LINE_LOOP);
  glVertex2i(1003, 538);
  glVertex2i(1003, 523);
  glVertex2i(980, 521);
  glVertex2i(979, 533);
  glEnd();

  glBegin(GL_LINE_LOOP);
  glVertex2i(973, 531);
  glVertex2i(972, 519);
  glVertex2i(961, 518);
  glVertex2i(961, 529);
  glEnd();

  glBegin(GL_LINE_LOOP);
  glVertex2i(955, 527);
  glVertex2i(955, 518);
  glVertex2i(945, 516);
  glVertex2i(945, 526);
  glEnd();

  glBegin(GL_LINE_LOOP);
  glVertex2i(939, 524);
  glVertex2i(939, 515);
  glVertex2i(932, 514);
  glVertex2i(931, 522);
  glEnd();

  glBegin(GL_LINE_LOOP);
  glVertex2i(925, 522);
  glVertex2i(925, 512);
  glVertex2i(916, 511);
  glVertex2i(916, 520);
  glEnd();
}

void drawDome(float cx, float cy, float width, float height) {
  float rx = width / 2.0f;
  float ry = height;

  glColor3f(0.88f, 0.64f, 0.28f);
  glBegin(GL_POLYGON);
  glVertex2f(cx - rx, cy);
  for (int i = 0; i <= 80; i++) {
    float t = 3.1415926f - (3.1415926f * i / 80.0f);
    float x = cx + cosf(t) * rx;
    float y = cy + sinf(t) * ry;
    glVertex2f(x, y);
  }
  glVertex2f(cx + rx, cy);
  glEnd();

  glColor3f(0.64f, 0.42f, 0.15f);
  glBegin(GL_POLYGON);
  glVertex2f(cx - rx, cy);
  glVertex2f(cx + rx, cy);
  glVertex2f(cx + rx * 0.98f, cy + 10.0f);
  glVertex2f(cx - rx * 0.98f, cy + 10.0f);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glLineWidth(2.0f);

  // Full black border for the upper dome shape.
  glBegin(GL_LINE_STRIP);
  glVertex2f(cx - rx, cy);
  for (int i = 0; i <= 80; i++) {
    float t = 3.1415926f - (3.1415926f * i / 80.0f);
    float x = cx + cosf(t) * rx;
    float y = cy + sinf(t) * ry;
    glVertex2f(x, y);
  }
  glVertex2f(cx + rx, cy);
  glEnd();

  glBegin(GL_LINES);
  glVertex2f(cx - rx, cy);
  glVertex2f(cx + rx, cy);
  glEnd();
}

static void drawSplitBody() {
  // Left yellow part
  Point2f a1 = makePoint(882.0f, 481.0f);
  Point2f a2 = makePoint(997.0f, 473.0f);
  Point2f a3 = makePoint(997.0f, 270.0f);
  Point2f a4 = makePoint(882.0f, 373.0f);

  // Right green part with curved bottom
  const float leftX = 997.0f;
  const float rightX = 1194.0f;
  const float topLeftY = 271.0f;
  const float topRightY = 270.0f;
  const float topCtrlY = 240.0f;
  const float baseY = 473.0f;
  const float ctrlY = 492.0f;

  drawQuadFilled(a1, a2, a3, a4, 0.969f, 0.780f, 0.333f);
  drawQuadOutline(a1, a2, a3, a4, 0.0f, 0.0f, 0.0f);

  std::vector<Point2f> greenTop;
  std::vector<Point2f> greenBottom;
  greenTop.reserve(121);
  greenBottom.reserve(121);
  for (int i = 0; i <= 120; i++) {
    float t = i / 120.0f;
    float x = leftX + (rightX - leftX) * t;
    float yTop = quadBezier(topLeftY, topCtrlY, topRightY, t);
    float yBottom = quadBezier(baseY, ctrlY, baseY, t);
    greenTop.push_back(makePoint(x, yTop));
    greenBottom.push_back(makePoint(x, yBottom));
  }

  glColor3f(0.216f, 0.529f, 0.227f);
  glBegin(GL_TRIANGLE_STRIP);
  for (size_t i = 0; i < greenBottom.size(); i++) {
    glVertex2f(greenTop[i].x, greenTop[i].y);
    glVertex2f(greenBottom[i].x, greenBottom[i].y);
  }
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glLineWidth(2.0f);

  glBegin(GL_LINE_STRIP);
  for (size_t i = 0; i < greenTop.size(); i++) {
    glVertex2f(greenTop[i].x, greenTop[i].y);
  }
  glEnd();

  glBegin(GL_LINE_STRIP);
  for (size_t i = 0; i < greenBottom.size(); i++) {
    glVertex2f(greenBottom[i].x, greenBottom[i].y);
  }
  glEnd();

  glBegin(GL_LINES);
  glVertex2f(greenTop.front().x, greenTop.front().y);
  glVertex2f(leftX, baseY);
  glVertex2f(greenTop.back().x, greenTop.back().y);
  glVertex2f(rightX, baseY);
  glEnd();
}

static void drawWindowFrame(const Point2f &o1, const Point2f &o2,
                            const Point2f &o3, const Point2f &o4,
                            const Point2f &i1, const Point2f &i2,
                            const Point2f &i3, const Point2f &i4) {
  drawQuadFilled(o1, o2, o3, o4, 0.510f, 0.376f, 0.200f);
  drawQuadOutline(o1, o2, o3, o4, 0.0f, 0.0f, 0.0f);

  drawQuadFilled(i1, i2, i3, i4, 0.169f, 0.341f, 0.478f);
  drawQuadOutline(i1, i2, i3, i4, 0.0f, 0.0f, 0.0f);
}

void drawShape() {
  int i;
  float t, xt, yt, xb, yb;

  float x1 = 996.0f, y1 = 268.0f;
  float x2 = 1197.0f, y2 = 270.0f;
  float x3 = 1197.0f, y3 = 244.0f;
  float x4 = 996.0f, y4 = 244.0f;

  float topCx = 1095.0f, topCy = 240.0f;
  float botCx = 1095.0f, botCy = 228.0f;

  glColor3f(0.180f, 0.227f, 0.282f);

  glBegin(GL_POLYGON);
  glVertex2f(981.0f, 260.0f);
  glVertex2f(996.0f, 244.0f);
  glVertex2f(996.0f, 268.0f);
  glVertex2f(981.0f, 282.0f);
  glEnd();

  glBegin(GL_TRIANGLE_STRIP);
  for (i = 0; i <= 100; i++) {
    t = i / 100.0f;

    xt = (1 - t) * (1 - t) * x1 + 2 * (1 - t) * t * topCx + t * t * x2;
    yt = (1 - t) * (1 - t) * y1 + 2 * (1 - t) * t * topCy + t * t * y2;

    xb = (1 - t) * (1 - t) * x4 + 2 * (1 - t) * t * botCx + t * t * x3;
    yb = (1 - t) * (1 - t) * y4 + 2 * (1 - t) * t * botCy + t * t * y3;

    glVertex2f(xt, yt);
    glVertex2f(xb, yb);
  }
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glLineWidth(2.0f);

  glBegin(GL_LINE_STRIP);
  for (i = 0; i <= 100; i++) {
    t = i / 100.0f;
    xt = (1 - t) * (1 - t) * x1 + 2 * (1 - t) * t * topCx + t * t * x2;
    yt = (1 - t) * (1 - t) * y1 + 2 * (1 - t) * t * topCy + t * t * y2;
    glVertex2f(xt, yt);
  }
  glEnd();

  glBegin(GL_LINE_STRIP);
  for (i = 0; i <= 100; i++) {
    t = i / 100.0f;
    xb = (1 - t) * (1 - t) * x4 + 2 * (1 - t) * t * botCx + t * t * x3;
    yb = (1 - t) * (1 - t) * y4 + 2 * (1 - t) * t * botCy + t * t * y3;
    glVertex2f(xb, yb);
  }
  glEnd();

  glBegin(GL_LINE_STRIP);
  glVertex2f(x2, y2);
  glVertex2f(x3, y3);
  glEnd();

  glBegin(GL_LINE_STRIP);
  glVertex2f(996.0f, 268.0f);
  glVertex2f(981.0f, 282.0f);
  glVertex2f(981.0f, 260.0f);
  glVertex2f(996.0f, 244.0f);
  glEnd();
}

static void drawWheelStyled(float cx, float cy, float rOuter) {
  // Tire and rim.
  drawFilledCircle(cx, cy, rOuter, 0.055f, 0.086f, 0.133f);
  drawFilledRing(cx, cy, rOuter - 6.0f, rOuter, 0.020f, 0.024f, 0.031f);
  drawFilledCircle(cx, cy, rOuter - 7.0f, 0.365f, 0.510f, 0.678f);

  // Spokes.
  glColor3f(0.180f, 0.263f, 0.380f);
  glLineWidth(2.0f);
  glBegin(GL_LINES);
  for (int i = 0; i < 8; i++) {
    float t = (2.0f * 3.1415926f * i) / 8.0f;
    float x = cx + cosf(t) * (rOuter - 8.0f);
    float y = cy + sinf(t) * (rOuter - 8.0f);
    glVertex2f(cx, cy);
    glVertex2f(x, y);
  }
  glEnd();

  // Hub.
  drawFilledCircle(cx, cy, 6.0f, 0.204f, 0.235f, 0.282f);
  drawQuadOutline(makePoint(cx - rOuter, cy), makePoint(cx, cy + rOuter),
                  makePoint(cx + rOuter, cy), makePoint(cx, cy - rOuter), 0.0f,
                  0.0f, 0.0f);
}

static void drawFrontEngineDetails() {
  // Front sign structure (drawn first where needed for back layering).
  drawQuadFilled(makePoint(197.0f, 469.0f), makePoint(197.0f, 525.0f),
                 makePoint(192.0f, 525.0f), makePoint(192.0f, 469.0f), 0.263f,
                 0.200f, 0.169f);
  drawQuadOutline(makePoint(197.0f, 469.0f), makePoint(197.0f, 525.0f),
                  makePoint(192.0f, 525.0f), makePoint(192.0f, 469.0f), 0.0f,
                  0.0f, 0.0f);

  // Main body quads.
  drawQuadFilled(makePoint(226.0f, 325.0f), makePoint(226.0f, 243.0f),
                 makePoint(174.0f, 260.0f), makePoint(174.0f, 338.0f), 0.314f,
                 0.255f, 0.224f);
  drawQuadOutline(makePoint(226.0f, 325.0f), makePoint(226.0f, 243.0f),
                  makePoint(174.0f, 260.0f), makePoint(174.0f, 338.0f), 0.0f,
                  0.0f, 0.0f);

  drawQuadFilled(makePoint(398.0f, 348.0f), makePoint(398.0f, 275.0f),
                 makePoint(226.0f, 243.0f), makePoint(226.0f, 326.0f), 0.604f,
                 0.404f, 0.220f);
  drawQuadOutline(makePoint(398.0f, 348.0f), makePoint(398.0f, 275.0f),
                  makePoint(226.0f, 243.0f), makePoint(226.0f, 326.0f), 0.0f,
                  0.0f, 0.0f);

  drawQuadFilled(makePoint(351.0f, 356.0f), makePoint(398.0f, 348.0f),
                 makePoint(226.0f, 325.0f), makePoint(174.0f, 338.0f), 0.769f,
                 0.529f, 0.306f);
  drawQuadOutline(makePoint(351.0f, 356.0f), makePoint(398.0f, 348.0f),
                  makePoint(226.0f, 325.0f), makePoint(174.0f, 338.0f), 0.0f,
                  0.0f, 0.0f);

  // Vertical strip details on the front face.
  drawQuadFilled(makePoint(224.0f, 326.0f), makePoint(224.0f, 441.0f),
                 makePoint(221.0f, 444.0f), makePoint(221.0f, 325.0f), 0.314f,
                 0.239f, 0.192f);
  drawQuadOutline(makePoint(224.0f, 326.0f), makePoint(224.0f, 441.0f),
                  makePoint(221.0f, 444.0f), makePoint(221.0f, 325.0f), 0.0f,
                  0.0f, 0.0f);

  drawQuadFilled(makePoint(224.0f, 326.0f), makePoint(229.0f, 326.0f),
                 makePoint(229.0f, 437.0f), makePoint(224.0f, 441.0f), 0.631f,
                 0.420f, 0.188f);
  drawQuadOutline(makePoint(224.0f, 326.0f), makePoint(229.0f, 326.0f),
                  makePoint(229.0f, 437.0f), makePoint(224.0f, 441.0f), 0.0f,
                  0.0f, 0.0f);

  // 2nd strip (starts at 392,346 -> 398,348).
  drawQuadFilled(makePoint(392.0f, 346.0f), makePoint(390.0f, 461.0f),
                 makePoint(387.0f, 464.0f), makePoint(387.0f, 345.0f), 0.314f,
                 0.239f, 0.192f);
  drawQuadOutline(makePoint(392.0f, 346.0f), makePoint(390.0f, 461.0f),
                  makePoint(387.0f, 464.0f), makePoint(387.0f, 345.0f), 0.0f,
                  0.0f, 0.0f);
  drawQuadFilled(makePoint(392.0f, 346.0f), makePoint(398.0f, 348.0f),
                 makePoint(398.0f, 459.0f), makePoint(390.0f, 461.0f), 0.631f,
                 0.420f, 0.188f);
  drawQuadOutline(makePoint(392.0f, 346.0f), makePoint(398.0f, 348.0f),
                  makePoint(398.0f, 459.0f), makePoint(390.0f, 461.0f), 0.0f,
                  0.0f, 0.0f);

  // 3rd strip (starts at 347,354 -> 355,354).
  drawQuadFilled(makePoint(347.0f, 354.0f), makePoint(345.0f, 469.0f),
                 makePoint(342.0f, 472.0f), makePoint(342.0f, 353.0f), 0.314f,
                 0.239f, 0.192f);
  drawQuadOutline(makePoint(347.0f, 354.0f), makePoint(345.0f, 469.0f),
                  makePoint(342.0f, 472.0f), makePoint(342.0f, 353.0f), 0.0f,
                  0.0f, 0.0f);
  drawQuadFilled(makePoint(347.0f, 354.0f), makePoint(355.0f, 354.0f),
                 makePoint(355.0f, 465.0f), makePoint(345.0f, 469.0f), 0.631f,
                 0.420f, 0.188f);
  drawQuadOutline(makePoint(347.0f, 354.0f), makePoint(355.0f, 354.0f),
                  makePoint(355.0f, 465.0f), makePoint(345.0f, 469.0f), 0.0f,
                  0.0f, 0.0f);

  // Extra left strip detail.
  drawQuadFilled(makePoint(174.0f, 446.0f), makePoint(179.0f, 446.0f),
                 makePoint(179.0f, 337.0f), makePoint(174.0f, 338.0f), 0.259f,
                 0.192f, 0.161f);
  drawQuadOutline(makePoint(174.0f, 446.0f), makePoint(179.0f, 446.0f),
                  makePoint(179.0f, 337.0f), makePoint(174.0f, 338.0f), 0.0f,
                  0.0f, 0.0f);

  drawQuadFilled(makePoint(183.0f, 338.0f), makePoint(183.0f, 446.0f),
                 makePoint(179.0f, 446.0f), makePoint(179.0f, 337.0f), 0.459f,
                 0.325f, 0.208f);
  drawQuadOutline(makePoint(183.0f, 338.0f), makePoint(183.0f, 446.0f),
                  makePoint(179.0f, 446.0f), makePoint(179.0f, 337.0f), 0.0f,
                  0.0f, 0.0f);

  // 1st and 2nd sign connectors.
  drawQuadFilled(makePoint(195.0f, 464.0f), makePoint(195.0f, 473.0f),
                 makePoint(155.0f, 443.0f), makePoint(155.0f, 436.0f), 0.294f,
                 0.239f, 0.196f);
  drawQuadOutline(makePoint(195.0f, 464.0f), makePoint(195.0f, 473.0f),
                  makePoint(155.0f, 443.0f), makePoint(155.0f, 436.0f), 0.0f,
                  0.0f, 0.0f);

  drawQuadFilled(makePoint(239.0f, 427.0f), makePoint(239.0f, 437.0f),
                 makePoint(195.0f, 473.0f), makePoint(195.0f, 464.0f), 0.294f,
                 0.239f, 0.196f);
  drawQuadOutline(makePoint(239.0f, 427.0f), makePoint(239.0f, 437.0f),
                  makePoint(195.0f, 473.0f), makePoint(195.0f, 464.0f), 0.0f,
                  0.0f, 0.0f);

  // Sign outer and inner board.
  drawQuadFilled(makePoint(388.0f, 522.0f), makePoint(388.0f, 476.0f),
                 makePoint(197.0f, 472.0f), makePoint(197.0f, 525.0f), 0.616f,
                 0.392f, 0.173f);
  drawQuadOutline(makePoint(388.0f, 522.0f), makePoint(388.0f, 476.0f),
                  makePoint(197.0f, 472.0f), makePoint(197.0f, 525.0f), 0.0f,
                  0.0f, 0.0f);

  drawQuadFilled(makePoint(384.0f, 518.0f), makePoint(384.0f, 481.0f),
                 makePoint(204.0f, 477.0f), makePoint(204.0f, 520.0f), 0.424f,
                 0.235f, 0.075f);
  drawQuadOutline(makePoint(384.0f, 518.0f), makePoint(384.0f, 481.0f),
                  makePoint(204.0f, 477.0f), makePoint(204.0f, 520.0f), 0.0f,
                  0.0f, 0.0f);

  // Awning inside requested quad: (388,476)-(421,448)-(239,437)-(197,472)
  Point2f awTopL = makePoint(197.0f, 472.0f);
  Point2f awTopR = makePoint(388.0f, 476.0f);
  Point2f awBotR = makePoint(421.0f, 448.0f);
  Point2f awBotL = makePoint(239.0f, 437.0f);

  drawQuadFilled(awTopL, awTopR, awBotR, awBotL, 0.937f, 0.792f, 0.514f);
  const int stripeCount = 9;
  for (int i = 0; i < stripeCount; i++) {
    if (i % 2 == 0)
      continue;
    float t0 = (float)i / (float)stripeCount;
    float t1 = (float)(i + 1) / (float)stripeCount;
    Point2f pTop0 = lerpPoint(awTopL, awTopR, t0);
    Point2f pTop1 = lerpPoint(awTopL, awTopR, t1);
    Point2f pBot0 = lerpPoint(awBotL, awBotR, t0);
    Point2f pBot1 = lerpPoint(awBotL, awBotR, t1);
    drawQuadFilled(pTop0, pTop1, pBot1, pBot0, 0.816f, 0.451f, 0.251f);
  }
  drawQuadOutline(awTopL, awTopR, awBotR, awBotL, 0.0f, 0.0f, 0.0f);

  // Display items above the coffee shop sign
  glColor3f(0.851f, 0.808f, 0.690f);
  glBegin(GL_POLYGON);
  glVertex2i(258, 359);
  glVertex2i(258, 335);
  glVertex2i(244, 334);
  glVertex2i(238, 336);
  glVertex2i(237, 361);
  glEnd();
  glBegin(GL_TRIANGLES);
  glVertex2i(248, 370);
  glVertex2i(258, 363);
  glVertex2i(237, 363);
  glEnd();
  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2i(258, 359);
  glVertex2i(258, 335);
  glVertex2i(244, 334);
  glVertex2i(238, 336);
  glVertex2i(237, 361);
  glEnd();
  glBegin(GL_LINE_LOOP);
  glVertex2i(248, 370);
  glVertex2i(258, 363);
  glVertex2i(237, 363);
  glEnd();

  drawQuadFilled(makePoint(281.0f, 358.0f), makePoint(281.0f, 339.0f),
                 makePoint(269.0f, 340.0f), makePoint(269.0f, 359.0f), 0.898f,
                 0.816f, 0.655f);
  drawQuadOutline(makePoint(281.0f, 358.0f), makePoint(281.0f, 339.0f),
                  makePoint(269.0f, 340.0f), makePoint(269.0f, 359.0f), 0.0f,
                  0.0f, 0.0f);

  drawQuadFilled(makePoint(378.0f, 368.0f), makePoint(375.0f, 348.0f),
                 makePoint(367.0f, 349.0f), makePoint(366.0f, 367.0f), 0.729f,
                 0.545f, 0.357f);
  drawQuadOutline(makePoint(378.0f, 368.0f), makePoint(375.0f, 348.0f),
                  makePoint(367.0f, 349.0f), makePoint(366.0f, 367.0f), 0.0f,
                  0.0f, 0.0f);

  drawQuadFilled(makePoint(198.0f, 355.0f), makePoint(197.0f, 337.0f),
                 makePoint(190.0f, 337.0f), makePoint(187.0f, 354.0f), 0.949f,
                 0.839f, 0.475f);
  drawQuadOutline(makePoint(198.0f, 355.0f), makePoint(197.0f, 337.0f),
                  makePoint(190.0f, 337.0f), makePoint(187.0f, 354.0f), 0.0f,
                  0.0f, 0.0f);

  // Sign text.
  drawOutlinedBitmapText("COFFEE STOP", 216.0f, 493.0f,
                         GLUT_BITMAP_TIMES_ROMAN_24, 0.957f, 0.827f, 0.380f);

  glColor3f(0.298f, 0.239f, 0.216f);
  glBegin(GL_TRIANGLES);
  glVertex2i(174, 446);
  glVertex2i(155, 436);
  glVertex2i(174, 436);
  glEnd();
  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2i(174, 446);
  glVertex2i(155, 436);
  glVertex2i(174, 436);
  glEnd();

  glColor3f(0.522f, 0.455f, 0.373f);
  glBegin(GL_TRIANGLES);
  glVertex2i(195, 463);
  glVertex2i(217, 446);
  glVertex2i(170, 446);
  glEnd();
  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_LINE_LOOP);
  glVertex2i(195, 463);
  glVertex2i(217, 446);
  glVertex2i(170, 446);
  glEnd();

  // Top strip + shadow under it.
  drawQuadFilled(makePoint(226.0f, 325.0f), makePoint(398.0f, 348.0f),
                 makePoint(398.0f, 340.0f), makePoint(226.0f, 319.0f), 0.310f,
                 0.216f, 0.118f);
  drawQuadOutline(makePoint(226.0f, 325.0f), makePoint(398.0f, 348.0f),
                  makePoint(398.0f, 340.0f), makePoint(226.0f, 319.0f), 0.0f,
                  0.0f, 0.0f);
  drawQuadFilled(makePoint(226.0f, 319.0f), makePoint(398.0f, 340.0f),
                 makePoint(398.0f, 336.0f), makePoint(226.0f, 315.0f), 0.180f,
                 0.141f, 0.090f);

  // Center badge circles.
  drawFilledCircle(319.0f, 297.0f, 7.0f, 0.467f, 0.255f, 0.059f);
  drawFilledRing(319.0f, 297.0f, 19.0f, 25.0f, 0.541f, 0.333f, 0.188f);
  glColor3f(0.0f, 0.0f, 0.0f);
  glBegin(GL_LINE_LOOP);
  for (int i = 0; i < 72; i++) {
    float t = (2.0f * 3.1415926f * i) / 72.0f;
    glVertex2f(319.0f + cosf(t) * 19.0f, 297.0f + sinf(t) * 19.0f);
  }
  glEnd();
  glBegin(GL_LINE_LOOP);
  for (int i = 0; i < 72; i++) {
    float t = (2.0f * 3.1415926f * i) / 72.0f;
    glVertex2f(319.0f + cosf(t) * 25.0f, 297.0f + sinf(t) * 25.0f);
  }
  glEnd();

  // Wheels.
  drawWheelStyled(267.0f, 246.0f, 24.0f);
  drawWheelStyled(379.0f, 266.0f, 22.0f);
}

static void drawBenchDetailedLeft() {
  // Backrest slat 1
  drawQuadFilled(makePoint(176.0f, 269.0f), makePoint(186.0f, 264.0f),
                 makePoint(4.0f, 233.0f), makePoint(1.0f, 236.0f), 0.714f,
                 0.447f, 0.153f);
  drawQuadOutline(makePoint(176.0f, 269.0f), makePoint(186.0f, 264.0f),
                  makePoint(4.0f, 233.0f), makePoint(1.0f, 236.0f), 0.0f, 0.0f,
                  0.0f);

  // Backrest slat 2 (shadow band)
  drawQuadFilled(makePoint(186.0f, 264.0f), makePoint(186.0f, 257.0f),
                 makePoint(4.0f, 224.0f), makePoint(4.0f, 233.0f), 0.451f,
                 0.251f, 0.043f);
  drawQuadOutline(makePoint(186.0f, 264.0f), makePoint(186.0f, 257.0f),
                  makePoint(4.0f, 224.0f), makePoint(4.0f, 233.0f), 0.0f, 0.0f,
                  0.0f);

  // Seat plank with black border
  drawQuadFilled(makePoint(144.0f, 275.0f), makePoint(171.0f, 270.0f),
                 makePoint(0.0f, 239.0f), makePoint(0.0f, 251.0f), 0.565f,
                 0.298f, 0.031f);
  drawQuadOutline(makePoint(144.0f, 275.0f), makePoint(171.0f, 270.0f),
                  makePoint(0.0f, 239.0f), makePoint(0.0f, 251.0f), 0.0f, 0.0f,
                  0.0f);

  // Right leg (dark and lit faces)
  drawQuadFilled(makePoint(168.0f, 253.0f), makePoint(180.0f, 213.0f),
                 makePoint(173.0f, 214.0f), makePoint(161.0f, 251.0f), 0.255f,
                 0.133f, 0.051f);
  drawQuadFilled(makePoint(177.0f, 255.0f), makePoint(186.0f, 214.0f),
                 makePoint(180.0f, 213.0f), makePoint(168.0f, 253.0f), 0.616f,
                 0.384f, 0.086f);

  // Left leg (dark and lit faces)
  drawQuadFilled(makePoint(14.0f, 225.0f), makePoint(24.0f, 182.0f),
                 makePoint(19.0f, 185.0f), makePoint(8.0f, 225.0f), 0.220f,
                 0.118f, 0.020f);
  drawQuadFilled(makePoint(24.0f, 227.0f), makePoint(34.0f, 184.0f),
                 makePoint(24.0f, 182.0f), makePoint(14.0f, 225.0f), 0.569f,
                 0.322f, 0.086f);

  // Inner seat support
  drawQuadFilled(makePoint(135.0f, 247.0f), makePoint(130.0f, 227.0f),
                 makePoint(120.0f, 228.0f), makePoint(124.0f, 245.0f), 0.263f,
                 0.153f, 0.055f);

  // Extra parallel slats with black border
  drawQuadFilled(makePoint(0.0f, 302.0f), makePoint(133.0f, 318.0f),
                 makePoint(129.0f, 329.0f), makePoint(0.0f, 314.0f), 0.702f,
                 0.431f, 0.122f);
  drawQuadOutline(makePoint(0.0f, 302.0f), makePoint(133.0f, 318.0f),
                  makePoint(129.0f, 329.0f), makePoint(0.0f, 314.0f), 0.0f,
                  0.0f, 0.0f);

  drawQuadFilled(makePoint(134.0f, 315.0f), makePoint(137.0f, 305.0f),
                 makePoint(0.0f, 286.0f), makePoint(0.0f, 298.0f), 0.651f,
                 0.388f, 0.106f);
  drawQuadOutline(makePoint(134.0f, 315.0f), makePoint(137.0f, 305.0f),
                  makePoint(0.0f, 286.0f), makePoint(0.0f, 298.0f), 0.0f, 0.0f,
                  0.0f);

  drawQuadFilled(makePoint(138.0f, 300.0f), makePoint(140.0f, 292.0f),
                 makePoint(0.0f, 271.0f), makePoint(0.0f, 281.0f), 0.604f,
                 0.353f, 0.090f);
  drawQuadOutline(makePoint(138.0f, 300.0f), makePoint(140.0f, 292.0f),
                  makePoint(0.0f, 271.0f), makePoint(0.0f, 281.0f), 0.0f, 0.0f,
                  0.0f);

  drawQuadFilled(makePoint(140.0f, 287.0f), makePoint(141.0f, 279.0f),
                 makePoint(0.0f, 256.0f), makePoint(0.0f, 266.0f), 0.549f,
                 0.314f, 0.078f);
  drawQuadOutline(makePoint(140.0f, 287.0f), makePoint(141.0f, 279.0f),
                  makePoint(0.0f, 256.0f), makePoint(0.0f, 266.0f), 0.0f, 0.0f,
                  0.0f);

  // Ground shadow to blend naturally
  glColor4f(0.020f, 0.020f, 0.020f, 0.20f);
  glBegin(GL_POLYGON);
  glVertex2f(8.0f, 176.0f);
  glVertex2f(196.0f, 204.0f);
  glVertex2f(184.0f, 188.0f);
  glVertex2f(0.0f, 162.0f);
  glEnd();
}

static void drawTreeFromPoints(int offsetX, bool mirrorX, int mirrorAxisX) {
  static const Point2i treeShape[] = {
      {558, 456}, {561, 457}, {564, 457}, {567, 457}, {570, 456}, {543, 459},
      {546, 459}, {549, 458}, {552, 457}, {555, 457}, {531, 466}, {533, 464},
      {536, 463}, {528, 467}, {538, 462}, {541, 461}, {528, 467}, {515, 476},
      {518, 475}, {520, 473}, {522, 470}, {525, 468}, {512, 488}, {511, 485},
      {510, 482}, {511, 479}, {513, 477}, {500, 498}, {502, 496}, {505, 494},
      {507, 492}, {510, 490}, {499, 512}, {500, 510}, {501, 507}, {500, 504},
      {500, 500}, {490, 523}, {492, 520}, {493, 518}, {493, 515}, {496, 514},
      {486, 534}, {488, 533}, {490, 531}, {491, 529}, {490, 526}, {484, 548},
      {485, 545}, {485, 543}, {484, 540}, {484, 537}, {491, 559}, {488, 558},
      {487, 555}, {486, 552}, {485, 550}, {493, 571}, {496, 570}, {496, 566},
      {496, 563}, {494, 561}, {488, 586}, {487, 582}, {487, 578}, {489, 575},
      {491, 573}, {495, 599}, {492, 597}, {490, 594}, {489, 592}, {488, 590},
      {497, 611}, {499, 609}, {499, 606}, {500, 604}, {498, 601}, {497, 625},
      {495, 622}, {496, 619}, {495, 617}, {495, 614}, {498, 638}, {499, 635},
      {497, 633}, {496, 630}, {497, 627}, {506, 652}, {506, 649}, {503, 647},
      {501, 644}, {499, 642}, {518, 659}, {515, 658}, {512, 657}, {510, 655},
      {508, 654}, {519, 672}, {522, 670}, {520, 667}, {517, 665}, {518, 662},
      {521, 682}, {523, 680}, {522, 677}, {520, 676}, {518, 675}, {528, 690},
      {525, 690}, {521, 690}, {520, 688}, {520, 685}, {527, 702}, {525, 700},
      {525, 697}, {527, 695}, {528, 693}, {528, 713}, {527, 710}, {527, 707},
      {529, 705}, {530, 703}, {529, 728}, {528, 723}, {528, 720}, {530, 717},
      {530, 715}, {533, 741}, {533, 738}, {535, 735}, {533, 733}, {531, 730},
      {540, 752}, {538, 751}, {538, 748}, {537, 746}, {535, 744}, {551, 760},
      {548, 759}, {546, 757}, {544, 755}, {542, 754}, {564, 764}, {562, 764},
      {559, 763}, {556, 763}, {554, 761}, {567, 763}};

  int minY = 456;
  int maxY = 764;

  glBegin(GL_POLYGON);
  for (int i = 0; i < (int)(sizeof(treeShape) / sizeof(treeShape[0])); ++i) {
    int x = treeShape[i].x + offsetX;

    if (mirrorX) {
      int topInwardPull = (treeShape[i].y - 456) / 75;
      x += topInwardPull;
      x = 2 * mirrorAxisX - x;
    }

    setTreeGradientColor(treeShape[i].y, minY, maxY);
    glVertex2i(x, treeShape[i].y);
  }
  glEnd();
}

static void drawBranchShape(void) {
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

static void drawCanopyDetails() {
  static const Point2f shadowPatches[] = {{555, 520}, {540, 556}, {568, 558},
                                          {545, 602}, {566, 620}, {552, 662},
                                          {573, 680}, {546, 710}, {561, 736}};
  static const Point2f lightPatches[] = {{550, 530}, {565, 540}, {545, 580},
                                         {563, 596}, {541, 636}, {559, 654},
                                         {548, 692}, {566, 710}, {555, 744}};

  float mult = (mode == 0) ? 1.0f : (mode == 1 ? 0.7f : 0.4f);
  glColor4f(0.258f * mult, 0.494f * mult, 0.220f * mult, 0.26f);
  for (int i = 0; i < (int)(sizeof(shadowPatches) / sizeof(shadowPatches[0]));
       ++i)
    drawFilledCircleCurrentColor(shadowPatches[i].x, shadowPatches[i].y, 20.0f,
                                 22);

  glColor4f(0.792f * mult, 0.820f * mult, 0.467f * mult, 0.22f);
  for (int i = 0; i < (int)(sizeof(lightPatches) / sizeof(lightPatches[0]));
       ++i)
    drawFilledCircleCurrentColor(lightPatches[i].x, lightPatches[i].y, 16.0f,
                                 20);
}

static void drawCanopyFineDetails() {
  static const float rowY[] = {498, 526, 554, 582, 610,
                               638, 666, 694, 722, 748};
  static const float rowHalfW[] = {34, 40, 44, 48, 52, 46, 40, 34, 28, 18};
  const int rowCount = (int)(sizeof(rowY) / sizeof(rowY[0]));

  glColor4f(0.348f, 0.588f, 0.286f, 0.18f);
  for (int r = 0; r < rowCount; ++r) {
    float y = rowY[r];
    float x0 = 556.0f - rowHalfW[r];
    float x1 = 556.0f + rowHalfW[r];
    for (int i = 0; i < 7; ++i) {
      float t = (float)i / 6.0f;
      float x = x0 + (x1 - x0) * t;
      float yy = y + ((i % 2 == 0) ? -3.0f : 3.0f);
      drawFilledCircleCurrentColor(x, yy, 7.0f, 14);
    }
  }

  glColor4f(0.780f, 0.840f, 0.502f, 0.14f);
  for (int r = 0; r < rowCount; ++r) {
    float y = rowY[r] + 9.0f;
    float x0 = 556.0f - rowHalfW[r] * 0.76f;
    float x1 = 556.0f + rowHalfW[r] * 0.76f;
    for (int i = 0; i < 5; ++i) {
      float t = (float)i / 4.0f;
      float x = x0 + (x1 - x0) * t;
      float yy = y + ((i % 2 == 0) ? 2.0f : -2.0f);
      drawFilledCircleCurrentColor(x, yy, 5.0f, 12);
    }
  }
}

static float canopyHalfWidthAtY(float y) {
  if (y < 492.0f || y > 752.0f)
    return 0.0f;
  if (y <= 620.0f) {
    float t = (y - 492.0f) / (620.0f - 492.0f);
    return 26.0f + (54.0f - 26.0f) * t;
  } else {
    float t = (y - 620.0f) / (752.0f - 620.0f);
    return 54.0f + (16.0f - 54.0f) * t;
  }
}

static void drawCanopyExtra100() {
  unsigned int state = 2463534242u;
  auto rnd01 = [&state]() -> float {
    state = 1664525u * state + 1013904223u;
    return ((state >> 8) & 0x00FFFFFF) / 16777215.0f;
  };

  float mult = (mode == 0) ? 1.0f : (mode == 1 ? 0.75f : 0.45f);
  for (int i = 0; i < 100; ++i) {
    float y = 496.0f + rnd01() * (748.0f - 496.0f);
    float hw = canopyHalfWidthAtY(y);
    if (hw <= 1.0f)
      continue;

    float r = 2.4f + rnd01() * 2.4f;
    float x = 556.0f + (rnd01() * 2.0f - 1.0f) * (hw - r - 1.0f);

    if (i % 3 == 0)
      glColor4f(0.765f * mult, 0.830f * mult, 0.490f * mult, 0.15f);
    else
      glColor4f(0.305f * mult, 0.565f * mult, 0.255f * mult, 0.16f);

    drawFilledCircleCurrentColor(x, y, r, 10);
  }
}

static void drawFence() {
  const float postR = 0.063f, postG = 0.255f, postB = 0.353f;
  const float railR = 0.071f, railG = 0.286f, railB = 0.388f;
  const float yOffset = 53.0f;
  const float startX = 0.0f, startY = 409.0f;
  const float endX = 645.0f, endY = 450.0f;

  glPushMatrix();
  glTranslatef(0.0f, yOffset, 0.0f);

  glColor3f(railR, railG, railB);
  glBegin(GL_POLYGON);
  glVertex2f(startX, startY);
  glVertex2f(endX, endY);
  glVertex2f(endX, endY + 8.0f);
  glVertex2f(startX, startY + 8.0f);
  glEnd();

  for (int x = 8; x <= 640; x += 24) {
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

  static const float mainPostX[] = {0.0f, 205.0f, 420.0f, 640.0f};
  for (int i = 0; i < (int)(sizeof(mainPostX) / sizeof(mainPostX[0])); ++i) {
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

static void drawPottedBushCluster() {
  const float cx = (668.0f + 802.0f) * 0.5f;
  const float baseY = 100.0f;

  auto drawPot = [](float x, float y, float w, float h) {
    glColor3f(0.694f, 0.439f, 0.204f);
    glBegin(GL_POLYGON);
    glVertex2f(x - w * 0.42f, y);
    glVertex2f(x + w * 0.42f, y);
    glVertex2f(x + w * 0.30f, y + h);
    glVertex2f(x - w * 0.30f, y + h);
    glEnd();

    glColor4f(0.420f, 0.243f, 0.106f, 0.36f);
    glBegin(GL_POLYGON);
    glVertex2f(x + w * 0.02f, y + 2.0f);
    glVertex2f(x + w * 0.38f, y + 2.0f);
    glVertex2f(x + w * 0.26f, y + h - 1.0f);
    glVertex2f(x + w * 0.06f, y + h - 1.0f);
    glEnd();

    glColor4f(0.878f, 0.639f, 0.357f, 0.20f);
    glBegin(GL_POLYGON);
    glVertex2f(x - w * 0.30f, y + 3.0f);
    glVertex2f(x - w * 0.08f, y + 3.0f);
    glVertex2f(x - w * 0.04f, y + h - 2.0f);
    glVertex2f(x - w * 0.22f, y + h - 2.0f);
    glEnd();

    glColor3f(0.537f, 0.318f, 0.145f);
    glBegin(GL_POLYGON);
    glVertex2f(x - w * 0.48f, y + h);
    glVertex2f(x + w * 0.48f, y + h);
    glVertex2f(x + w * 0.40f, y + h + 6.0f);
    glVertex2f(x - w * 0.40f, y + h + 6.0f);
    glEnd();

    glColor3f(0.255f, 0.173f, 0.090f);
    glBegin(GL_POLYGON);
    glVertex2f(x - w * 0.34f, y + h + 1.5f);
    glVertex2f(x + w * 0.34f, y + h + 1.5f);
    glVertex2f(x + w * 0.28f, y + h + 4.3f);
    glVertex2f(x - w * 0.28f, y + h + 4.3f);
    glEnd();

    glColor4f(0.255f, 0.153f, 0.063f, 0.55f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x - w * 0.42f, y);
    glVertex2f(x + w * 0.42f, y);
    glVertex2f(x + w * 0.30f, y + h);
    glVertex2f(x - w * 0.30f, y + h);
    glEnd();
  };

  drawPot(cx - 40.0f, baseY, 48.0f, 34.0f);
  drawPot(cx + 2.0f, baseY - 2.0f, 52.0f, 36.0f);
  drawPot(cx + 42.0f, baseY + 1.0f, 46.0f, 32.0f);

  glColor3f(0.180f, 0.565f, 0.180f);
  drawFilledCircleCurrentColor(cx - 30.0f, baseY + 62.0f, 26.0f, 20);
  drawFilledCircleCurrentColor(cx + 0.0f, baseY + 66.0f, 31.0f, 22);
  drawFilledCircleCurrentColor(cx + 28.0f, baseY + 61.0f, 24.0f, 20);
  drawFilledCircleCurrentColor(cx - 8.0f, baseY + 81.0f, 25.0f, 20);
  drawFilledCircleCurrentColor(cx + 20.0f, baseY + 82.0f, 22.0f, 18);

  static const Point2f leafPts[] = {
      {-38, 58}, {-28, 64}, {-18, 60}, {-8, 66},   {2, 62},    {12, 66},
      {24, 62},  {34, 58},  {-34, 74}, {-24, 78},  {-14, 74},  {-4, 80},
      {6, 76},   {16, 80},  {28, 75},  {-26, 88},  {-16, 92},  {-6, 88},
      {4, 94},   {14, 90},  {24, 93},  {-20, 102}, {-10, 106}, {0, 103},
      {10, 107}, {20, 103}};
  glColor4f(0.124f, 0.463f, 0.153f, 0.44f);
  for (int i = 0; i < (int)(sizeof(leafPts) / sizeof(leafPts[0])); ++i)
    drawFilledCircleCurrentColor(cx + leafPts[i].x, baseY + leafPts[i].y, 8.0f,
                                 14);

  glColor4f(0.490f, 0.792f, 0.286f, 0.34f);
  for (int i = 0; i < (int)(sizeof(leafPts) / sizeof(leafPts[0])); i += 2)
    drawFilledCircleCurrentColor(cx + leafPts[i].x + 2.0f,
                                 baseY + leafPts[i].y + 4.0f, 5.4f, 12);

  glColor4f(0.506f, 0.765f, 0.263f, 0.40f);
  drawFilledCircleCurrentColor(cx - 22.0f, baseY + 72.0f, 10.0f, 16);
  drawFilledCircleCurrentColor(cx - 2.0f, baseY + 74.0f, 11.0f, 16);
  drawFilledCircleCurrentColor(cx + 16.0f, baseY + 72.0f, 10.0f, 16);
  drawFilledCircleCurrentColor(cx + 2.0f, baseY + 88.0f, 9.0f, 14);

  glColor3f(0.976f, 0.816f, 0.231f);
  drawFilledCircleCurrentColor(cx - 10.0f, baseY + 84.0f, 3.0f, 10);
  drawFilledCircleCurrentColor(cx + 10.0f, baseY + 86.0f, 3.0f, 10);
  drawFilledCircleCurrentColor(cx + 22.0f, baseY + 76.0f, 3.0f, 10);
  drawFilledCircleCurrentColor(cx - 26.0f, baseY + 76.0f, 2.7f, 10);
  drawFilledCircleCurrentColor(cx + 0.0f, baseY + 95.0f, 2.7f, 10);
  drawFilledCircleCurrentColor(cx + 28.0f, baseY + 88.0f, 2.4f, 10);

  glColor3f(0.780f, 0.498f, 0.102f);
  drawFilledCircleCurrentColor(cx - 10.0f, baseY + 84.0f, 1.1f, 8);
  drawFilledCircleCurrentColor(cx + 10.0f, baseY + 86.0f, 1.1f, 8);
  drawFilledCircleCurrentColor(cx + 22.0f, baseY + 76.0f, 1.1f, 8);
}

static void drawGrassBorder() {
  std::vector<Point2f> ctrl = {
      {0, 460},   {13, 460},  {22, 460},  {34, 460},  {46, 460},  {57, 460},
      {69, 461},  {80, 461},  {93, 461},  {108, 461}, {121, 461}, {136, 461},
      {150, 461}, {163, 461}, {173, 461}, {185, 460}, {195, 460}, {205, 460},
      {217, 459}, {228, 459}, {241, 459}, {254, 458}, {267, 458}, {276, 458},
      {285, 458}, {296, 457}, {305, 457}, {316, 456}, {327, 455}, {339, 454},
      {352, 454}, {364, 454}, {375, 454}, {385, 454}, {393, 454}, {402, 454},
      {412, 453}, {423, 453}, {430, 452}, {439, 452}, {448, 452}, {460, 452},
      {470, 452}, {479, 451}, {479, 450}, {488, 451}, {496, 451}, {503, 451},
      {511, 451}, {519, 451}, {527, 451}, {535, 450}, {542, 449}, {549, 448},
      {554, 447}, {559, 446}, {559, 446}, {565, 445}, {572, 444}, {580, 443},
      {588, 441}, {596, 440}, {603, 439}, {611, 437}, {619, 435}, {627, 433},
      {634, 431}, {639, 429}, {646, 428}, {652, 427}, {659, 424}, {664, 423},
      {669, 421}, {675, 418}, {679, 416}, {684, 413}, {688, 410}, {691, 407},
      {693, 404}, {695, 401}, {696, 397}, {693, 388}, {690, 385}, {686, 382},
      {681, 379}, {674, 376}, {668, 373}, {660, 370}, {652, 368}, {645, 366},
      {637, 365}, {630, 363}, {620, 361}, {609, 358}, {599, 356}, {588, 353},
      {577, 352}, {564, 350}, {555, 347}, {544, 346}, {532, 345}, {523, 342},
      {511, 340}, {497, 337}, {480, 334}, {469, 333}, {457, 331}, {442, 328},
      {427, 325}, {412, 322}, {394, 320}, {377, 318}, {360, 315}, {344, 313},
      {326, 311}, {308, 307}, {275, 299}, {257, 297}, {239, 294}, {221, 290},
      {200, 287}, {178, 285}, {161, 281}, {146, 278}, {127, 275}, {107, 272},
      {86, 269},  {64, 266},  {44, 264},  {20, 260},  {0, 258}};

  std::vector<Point2f> smooth = catmullRomVector(ctrl, 24);
  if (smooth.size() < 2)
    return;
  const float thickness = 5.0f;
  const float ur = 0.718f, ug = 0.722f, ub = 0.639f;
  const float lr = 0.365f, lg = 0.420f, lb = 0.518f;

  glBegin(GL_TRIANGLE_STRIP);
  for (size_t i = 0; i < smooth.size(); ++i) {
    Point2f p = smooth[i];
    Point2f next = (i + 1 < smooth.size()) ? smooth[i + 1] : smooth[i];
    Point2f prev = (i > 0) ? smooth[i - 1] : smooth[i];
    float tx = next.x - prev.x;
    float ty = next.y - prev.y;
    float len = sqrtf(tx * tx + ty * ty);
    if (len == 0.0f) {
      tx = 0;
      ty = 1;
      len = 1;
    }
    tx /= len;
    ty /= len;
    float nx = -ty;
    float ny = tx;
    glColor3f(ur, ug, ub);
    glVertex2f(p.x + nx * thickness, p.y + ny * thickness);
    glColor3f(lr, lg, lb);
    glVertex2f(p.x - nx * thickness, p.y - ny * thickness);
  }
  glEnd();
}

static void drawGrassShape(void) {
  static const Point2i grassPts[] = {
      {0, 460},   {13, 460},  {22, 460},  {34, 460},  {46, 460},  {57, 460},
      {69, 461},  {80, 461},  {93, 461},  {108, 461}, {121, 461}, {136, 461},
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
      {64, 266},  {44, 264},  {20, 260},  {0, 258}};
  const int n = (int)(sizeof(grassPts) / sizeof(grassPts[0]));
  const int subdivisions = 4;
  glColor3f(0.290f, 0.553f, 0.357f);
  glBegin(GL_POLYGON);
  for (int i = 0; i < n; ++i) {
    int j = (i + 1) % n;
    glVertex2i(grassPts[i].x, grassPts[i].y);
    for (int s = 1; s < subdivisions; ++s) {
      float t = (float)s / (float)subdivisions;
      int x = (int)(grassPts[i].x + (grassPts[j].x - grassPts[i].x) * t + 0.5f);
      int y = (int)(grassPts[i].y + (grassPts[j].y - grassPts[i].y) * t + 0.5f);
      glVertex2i(x, y);
    }
  }
  glEnd();
  drawGrassBorder();
}

static void drawMountain(void) {
  glColor3f(0.45f, 0.58f, 0.86f);
  glBegin(GL_POLYGON);
  glVertex2i(467, 536);
  glVertex2i(589, 593);
  glVertex2i(711, 648);
  glVertex2i(735, 658);
  glVertex2i(747, 662);
  glVertex2i(758, 666);
  glVertex2i(768, 670);
  glVertex2i(777, 673);
  glVertex2i(786, 677);
  glVertex2i(795, 681);
  glVertex2i(803, 684);
  glVertex2i(810, 687);
  glVertex2i(815, 689);
  glVertex2i(821, 693);
  glVertex2i(827, 695);
  glVertex2i(832, 698);
  glVertex2i(836, 700);
  glVertex2i(840, 702);
  glVertex2i(844, 704);
  glVertex2i(849, 706);
  glVertex2i(853, 709);
  glVertex2i(858, 712);
  glVertex2i(868, 718);
  glVertex2i(872, 721);
  glVertex2i(877, 724);
  glVertex2i(882, 727);
  glVertex2i(886, 730);
  glVertex2i(891, 733);
  glVertex2i(894, 735);
  glVertex2i(898, 737);
  glVertex2i(902, 739);
  glVertex2i(906, 741);
  glVertex2i(909, 743);
  glVertex2i(912, 744);
  glVertex2i(916, 745);
  glVertex2i(920, 745);
  glVertex2i(923, 745);
  glVertex2i(926, 745);
  glVertex2i(930, 744);
  glVertex2i(934, 743);
  glVertex2i(938, 742);
  glVertex2i(942, 741);
  glVertex2i(946, 739);
  glVertex2i(949, 737);
  glVertex2i(952, 735);
  glVertex2i(955, 732);
  glVertex2i(958, 730);
  glVertex2i(970, 721);
  glVertex2i(972, 719);
  glVertex2i(975, 717);
  glVertex2i(978, 715);
  glVertex2i(983, 713);
  glVertex2i(985, 711);
  glVertex2i(988, 709);
  glVertex2i(991, 707);
  glVertex2i(994, 705);
  glVertex2i(998, 703);
  glVertex2i(1002, 701);
  glVertex2i(1006, 699);
  glVertex2i(1010, 698);
  glVertex2i(1014, 696);
  glVertex2i(1018, 694);
  glVertex2i(1022, 692);
  glVertex2i(1026, 690);
  glVertex2i(1030, 688);
  glVertex2i(1034, 686);
  glVertex2i(1399, 536);
  glVertex2i(1399, 260);
  glVertex2i(467, 260);
  glEnd();

  glColor3f(0.38f, 0.50f, 0.80f);
  glBegin(GL_POLYGON);
  glVertex2i(467, 536);
  glVertex2i(589, 593);
  glVertex2i(711, 648);
  glVertex2i(735, 658);
  glVertex2i(747, 662);
  glVertex2i(758, 666);
  glVertex2i(768, 670);
  glVertex2i(777, 673);
  glVertex2i(786, 677);
  glVertex2i(795, 681);
  glVertex2i(803, 684);
  glVertex2i(810, 687);
  glVertex2i(815, 689);
  glVertex2i(821, 693);
  glVertex2i(827, 695);
  glVertex2i(832, 698);
  glVertex2i(836, 700);
  glVertex2i(840, 702);
  glVertex2i(844, 704);
  glVertex2i(849, 706);
  glVertex2i(853, 709);
  glVertex2i(858, 712);
  glVertex2i(868, 718);
  glVertex2i(872, 721);
  glVertex2i(877, 724);
  glVertex2i(882, 727);
  glVertex2i(886, 730);
  glVertex2i(891, 733);
  glVertex2i(894, 735);
  glVertex2i(898, 737);
  glVertex2i(902, 739);
  glVertex2i(906, 741);
  glVertex2i(909, 743);
  glVertex2i(912, 744);
  glVertex2i(916, 745);
  glVertex2i(920, 745);
  glVertex2i(923, 745);
  glVertex2i(926, 745);
  glVertex2i(926, 260);
  glVertex2i(467, 260);
  glEnd();
}

static void drawSnow() {
  glPushMatrix();
  glTranslatef(-2.0f, 0.0f, 0.0f);
  glColor3f(0.875f, 0.949f, 0.996f); // Specified snow color

  // 1. Fill polygon with slight nudge to overlap mountain top
  glBegin(GL_POLYGON);
  // Ridge points for the cap (nudge y+1)
  glVertex2i(777, 674);
  glVertex2i(786, 678);
  glVertex2i(795, 682);
  glVertex2i(803, 685);
  glVertex2i(810, 688);
  glVertex2i(815, 690);
  glVertex2i(821, 694);
  glVertex2i(827, 696);
  glVertex2i(832, 699);
  glVertex2i(836, 701);
  glVertex2i(840, 703);
  glVertex2i(844, 705);
  glVertex2i(849, 707);
  glVertex2i(853, 710);
  glVertex2i(858, 713);
  glVertex2i(868, 719);
  glVertex2i(872, 722);
  glVertex2i(877, 725);
  glVertex2i(882, 728);
  glVertex2i(886, 731);
  glVertex2i(891, 734);
  glVertex2i(894, 736);
  glVertex2i(898, 738);
  glVertex2i(902, 740);
  glVertex2i(906, 742);
  glVertex2i(909, 744);
  glVertex2i(912, 745);
  glVertex2i(916, 746);
  glVertex2i(920, 746);
  glVertex2i(923, 746);
  glVertex2i(926, 746);
  glVertex2i(930, 745);
  glVertex2i(934, 744);
  glVertex2i(938, 743);
  glVertex2i(942, 742);
  glVertex2i(946, 740);
  glVertex2i(949, 738);
  glVertex2i(952, 736);
  glVertex2i(955, 733);
  glVertex2i(958, 731);
  glVertex2i(970, 722);
  glVertex2i(972, 720);
  glVertex2i(975, 718);
  glVertex2i(978, 716);
  glVertex2i(983, 714);
  glVertex2i(985, 712);
  glVertex2i(988, 710);
  glVertex2i(991, 708);
  glVertex2i(994, 706);
  glVertex2i(998, 704);
  glVertex2i(1002, 702);
  glVertex2i(1006, 700);
  glVertex2i(1010, 699);
  glVertex2i(1014, 697);
  glVertex2i(1018, 695);
  glVertex2i(1022, 693);
  glVertex2i(1026, 691);
  glVertex2i(1030, 689);
  glVertex2i(1034, 687);
  glVertex2i(1052, 680);

  // Jagged bottom edge (Right to Left) - no nudge
  glVertex2i(1052, 679);
  glVertex2i(1028, 682);
  glVertex2i(998, 687);
  glVertex2i(1024, 666);
  glVertex2i(978, 685);
  glVertex2i(960, 684);
  glVertex2i(974, 656);
  glVertex2i(944, 676);
  glVertex2i(949, 665);
  glVertex2i(937, 675);
  glVertex2i(920, 651);
  glVertex2i(920, 685);
  glVertex2i(903, 670);
  glVertex2i(905, 681);
  glVertex2i(864, 656);
  glVertex2i(879, 684);
  glVertex2i(855, 671);
  glVertex2i(861, 682);
  glVertex2i(799, 658);
  glVertex2i(838, 688);
  glVertex2i(826, 684);
  glVertex2i(808, 679);
  glVertex2i(812, 683);
  glVertex2i(796, 680);
  glVertex2i(776, 673);
  glEnd();

  // 2. Extra line seal on top ridge
  glLineWidth(2.0f);
  glBegin(GL_LINE_STRIP);
  glVertex2i(777, 673);
  glVertex2i(786, 677);
  glVertex2i(795, 681);
  glVertex2i(803, 684);
  glVertex2i(810, 687);
  glVertex2i(815, 689);
  glVertex2i(821, 693);
  glVertex2i(827, 695);
  glVertex2i(832, 698);
  glVertex2i(836, 700);
  glVertex2i(840, 702);
  glVertex2i(844, 704);
  glVertex2i(849, 706);
  glVertex2i(853, 709);
  glVertex2i(858, 712);
  glVertex2i(868, 718);
  glVertex2i(872, 721);
  glVertex2i(877, 724);
  glVertex2i(882, 727);
  glVertex2i(886, 730);
  glVertex2i(891, 733);
  glVertex2i(894, 735);
  glVertex2i(898, 737);
  glVertex2i(902, 739);
  glVertex2i(906, 741);
  glVertex2i(909, 743);
  glVertex2i(912, 744);
  glVertex2i(916, 745);
  glVertex2i(920, 745);
  glVertex2i(923, 745);
  glVertex2i(926, 745);
  glVertex2i(930, 744);
  glVertex2i(934, 743);
  glVertex2i(938, 742);
  glVertex2i(942, 741);
  glVertex2i(946, 739);
  glVertex2i(949, 737);
  glVertex2i(952, 735);
  glVertex2i(955, 732);
  glVertex2i(958, 730);
  glVertex2i(970, 721);
  glVertex2i(972, 719);
  glVertex2i(975, 717);
  glVertex2i(978, 715);
  glVertex2i(983, 713);
  glVertex2i(985, 711);
  glVertex2i(988, 709);
  glVertex2i(991, 707);
  glVertex2i(994, 705);
  glVertex2i(998, 703);
  glVertex2i(1002, 701);
  glVertex2i(1006, 699);
  glVertex2i(1010, 698);
  glVertex2i(1014, 696);
  glVertex2i(1018, 694);
  glVertex2i(1022, 692);
  glVertex2i(1026, 690);
  glVertex2i(1030, 688);
  glVertex2i(1034, 686);
  glVertex2i(1052, 679);
  glEnd();
  glPopMatrix();
}

static void drawTreeAtBase(int baseX, int baseY) {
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
  glTranslatef((float)branchShiftLeftX, -10.0f, 0.0f);
  drawBranchShape();
  glPopMatrix();
  glPopMatrix();
}

// ===================== NIGHT SKY SHADERS =====================
static void moonGlow(float cx, float cy, float radius, int segments = 100, bool manageState = true) {
  if (manageState) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  }
  glBegin(GL_TRIANGLE_FAN);
  glColor4f(1.0f, 1.0f, 1.0f, 0.12f);
  glVertex2f(cx, cy);
  for (int i = 0; i <= segments; i++) {
    float a = 2.0f * 3.1415926f * i / (float)segments;
    glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
    glVertex2f(cx + cosf(a) * radius, cy + sinf(a) * radius);
  }
  glEnd();
  if (manageState) glDisable(GL_BLEND);
}

static void cornerGlow(float x, float y, float size, int segments = 50, bool manageState = true) {
  if (manageState) {
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
  }
  float glowSize = size * 1.1f;
  float p[4][2] = {{x, y + size}, {x + size, y}, {x, y - size}, {x - size, y}};
  for (int i = 0; i < 4; i++) {
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(1.0f, 1.0f, 1.0f, 0.18f);
    glVertex2f(p[i][0], p[i][1]);
    for (int j = 0; j <= segments; j++) {
      float a = 2.0f * 3.1415926f * j / (float)segments;
      glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
      glVertex2f(p[i][0] + cosf(a) * glowSize, p[i][1] + sinf(a) * glowSize);
    }
    glEnd();
  }
  if (manageState) glDisable(GL_BLEND);
}

static void drawQuadStar(float x, float y, float size) {
  moonGlow(x, y, size * 2.2f);
  cornerGlow(x, y, size);
  glColor3f(1.0f, 1.0f, 1.0f);
  glBegin(GL_POLYGON);
  glVertex2f(x, y + size);
  glVertex2f(x + size, y);
  glVertex2f(x, y - size);
  glVertex2f(x - size, y);
  glEnd();
}

static void drawStars() {
  if (mode != 2) return;

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  for (int i = 0; i < 150; i++) {
    float x = fmodf((float)i * 137.0f, SCREEN_W);
    float y = HORIZON_Y + 80.0f + fmodf((float)i * 93.0f, SCREEN_H - HORIZON_Y - 80.0f);
    float size = 1.0f + fmodf((float)i, 1.5f);

    // Call glows with very low poly counts (8 and 6 segments) and manageState=false
    moonGlow(x, y, size * 2.2f, 8, false);
    cornerGlow(x, y, size, 6, false);

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_POLYGON);
    glVertex2f(x, y + size); glVertex2f(x + size, y);
    glVertex2f(x, y - size); glVertex2f(x - size, y);
    glEnd();
  }

  glDisable(GL_BLEND);
}

static void drawMoon() {
  if (mode != 2)
    return;

  float cx = 250.0f; // Shifted to left side
  float cy = 840.0f; // Shifted +20Y as requested

  // -------- MOON GLOW (soft white shade) --------
  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  // outer glow
  glBegin(GL_TRIANGLE_FAN);
  glColor4f(1.0f, 1.0f, 1.0f, 0.12f);
  glVertex2f(cx, cy);
  for (int i = 0; i <= 100; i++) {
    float angle = 2.0f * 3.1416f * float(i) / 100.0f;
    glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
    glVertex2f(cx + cosf(angle) * 120.0f, cy + sinf(angle) * 120.0f);
  }
  glEnd();

  // inner glow
  glBegin(GL_TRIANGLE_FAN);
  glColor4f(1.0f, 1.0f, 1.0f, 0.20f);
  glVertex2f(cx, cy);
  for (int i = 0; i <= 100; i++) {
    float angle = 2.0f * 3.1416f * float(i) / 100.0f;
    glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
    glVertex2f(cx + cosf(angle) * 70.0f, cy + sinf(angle) * 70.0f);
  }
  glEnd();

  glDisable(GL_BLEND);

  // -------- MOON BODY --------
  glColor3f(1.0f, 1.0f, 0.95f);
  glBegin(GL_TRIANGLE_FAN);
  glVertex2f(cx, cy);
  for (int i = 0; i <= 100; i++) {
    float angle = 2.0f * 3.1416f * float(i) / 100.0f;
    float x = cx + cosf(angle) * 35.0f;
    float y = cy + sinf(angle) * 35.0f;
    glVertex2f(x, y);
  }
  glEnd();
}

static void drawSun() {
  if (mode != 0)
    return;

  float cx = 250.0f;
  float cy = 840.0f; // Same position as the moon

  glEnable(GL_BLEND);
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

  // Sun outer glow
  glBegin(GL_TRIANGLE_FAN);
  glColor4f(1.0f, 0.95f, 0.5f, 0.3f);
  glVertex2f(cx, cy);
  for (int i = 0; i <= 100; i++) {
    float angle = 2.0f * 3.1416f * float(i) / 100.0f;
    glColor4f(1.0f, 0.8f, 0.2f, 0.0f);
    glVertex2f(cx + cosf(angle) * 160.0f, cy + sinf(angle) * 160.0f);
  }
  glEnd();

  glDisable(GL_BLEND);

  // Sun body
  glColor3f(1.0f, 0.98f, 0.8f);
  glBegin(GL_TRIANGLE_FAN);
  glVertex2f(cx, cy);
  for (int i = 0; i <= 100; i++) {
    float angle = 2.0f * 3.1416f * float(i) / 100.0f;
    glVertex2f(cx + cosf(angle) * 45.0f, cy + sinf(angle) * 45.0f);
  }
  glEnd();
}

void display(void) {
  glClear(GL_COLOR_BUFFER_BIT);
  glLoadIdentity();

  // 1. Draw Sky (Backmost)
  drawSky();
  drawStars();
  drawMoon();
  drawSun();
  drawClouds();

  // Draw Airplane in the sky
  if (planeFly) {
    planeX += 4.5f;
    if (planeX > 1700.0f)
      planeX = -250.0f; // loop
  }
  if (planeVisible) {
    glPushMatrix();
    glTranslatef(planeX, planeY, 0.0f);
    glScalef(0.75f, 0.40f, 1.0f);
    drawPlaneShape();
    glPopMatrix();
  }

  // 2. Draw Mountain and Snow (Behind Ground)
  drawMountain();
  drawSnow();

  // 3. Draw Ground (Overlaps Mountain Base)
  drawGround();

  // Draw Buildings (Background)
  drawRightSideBackgroundLayers();
  drawBuilding_Left_3();
  drawBuilding_Left_2();
  drawBuilding_Left_1();

  // Draw Foreground Buildings
  drawRightSideForegroundBuildings();
  drawRightSideBuildingTopStrip();
  drawRightSideBuildingTopmostShape();
  drawRightSideBuildingTopLayerShape();

  // Tree and Grass Scene
  drawGrassShape();
  drawFence();
  drawPottedBushCluster();
  drawTreeAtBase(560, 380);
  drawTreeAtBase(330, 340);
  drawTreeAtBase(90, 320);

  // Draw Train Rail Lines
  drawNaturalWideCurve(makePoint(1236.0f, 0.0f), makePoint(836.0f, 396.0f),
                       makePoint(925.0f, 500.0f), 5.0f, 0.788f, 0.694f, 0.573f);
  drawNaturalWideCurve(makePoint(1471.0f, 0.0f), makePoint(943.0f, 396.0f),
                       makePoint(925.0f, 500.0f), 5.0f, 0.788f, 0.694f, 0.573f);

  // Draw Train and Bench
  // 1. Train Engine Assembly (Shifted to +24.0f)
  glPushMatrix();
  glTranslatef(24.0f, 0.0f, 0.0f);
  glTranslatef(-5.0f, 6.0f, 0.0f);
  glTranslatef(980.0f, 430.0f, 0.0f);
  glScalef(0.85f, 0.85f, 1.0f);
  glTranslatef(-980.0f, -430.0f, 0.0f);

  // Sub-block for top front (Shifted -3 units relative to the body)
  glPushMatrix();
  glTranslatef(-3.0f, 0.0f, 0.0f);
  drawTopLayerPanels();

  // Background polygon behind the dome
  glColor3f(0.957f, 0.722f, 0.337f);
  glBegin(GL_POLYGON);
  glVertex2i(993, 473);
  glVertex2i(1073, 525);
  glVertex2i(907, 506);
  glVertex2i(904, 505);
  glVertex2i(900, 504);
  glVertex2i(897, 503);
  glVertex2i(893, 502);
  glVertex2i(890, 500);
  glVertex2i(887, 498);
  glVertex2i(884, 496);
  glVertex2i(882, 493);
  glVertex2i(881, 491);
  glVertex2i(881, 487);
  glVertex2i(878, 487);
  glVertex2i(878, 483);
  glVertex2i(880, 483);
  glVertex2i(993, 473);
  glEnd();

  glColor3f(0.0f, 0.0f, 0.0f);
  glLineWidth(2.0f);
  glBegin(GL_LINE_STRIP);
  glVertex2i(993, 473);
  glVertex2i(1073, 525);
  glVertex2i(907, 506);
  glVertex2i(904, 505);
  glVertex2i(900, 504);
  glVertex2i(897, 503);
  glVertex2i(893, 502);
  glVertex2i(890, 500);
  glVertex2i(887, 498);
  glVertex2i(884, 496);
  glVertex2i(882, 493);
  glVertex2i(881, 491);
  glVertex2i(881, 487);
  glVertex2i(878, 487);
  glVertex2i(878, 483);
  glVertex2i(880, 483);
  glVertex2i(993, 473);
  glEnd();

  float left = 993.0f, right = 1194.0f, baseY = 473.0f;
  float cx = (left + right) / 2.0f, width = right - left,
        height = 525.0f - baseY;
  drawDome(cx, baseY, width, height);
  glPopMatrix(); // End of top front sub-block

  drawSplitBody();
  drawShape();
  drawCabDetails();

  drawFilledCircle(1103.0f, 291.0f, 15.0f, 0.980f, 0.867f, 0.306f);
  drawFilledRing(1103.0f, 291.0f, 15.0f, 21.0f, 0.216f, 0.306f, 0.337f);

  drawWindowFrame(makePoint(1133, 454), makePoint(1133, 355),
                  makePoint(1067, 355), makePoint(1067, 454),
                  makePoint(1128, 447), makePoint(1128, 361),
                  makePoint(1073, 361), makePoint(1073, 447));
  drawWindowFrame(makePoint(1053, 455), makePoint(1053, 355),
                  makePoint(1006, 363), makePoint(1006, 458),
                  makePoint(1049, 448), makePoint(1049, 362),
                  makePoint(1013, 367), makePoint(1013, 452));
  drawWindowFrame(makePoint(1186, 457), makePoint(1186, 361),
                  makePoint(1145, 358), makePoint(1145, 453),
                  makePoint(1181, 450), makePoint(1181, 367),
                  makePoint(1151, 365), makePoint(1151, 446));

  glPopMatrix();

  // 2. Coffee Shop Group (Cart & Bench) (Shifted +50X, -10Y)
  glPushMatrix();
  glTranslatef(-150.0f, -10.0f, 0.0f);
  glTranslatef(-5.0f, 6.0f, 0.0f);
  glTranslatef(980.0f, 430.0f, 0.0f);
  glScalef(0.85f, 0.85f, 1.0f);
  glTranslatef(-980.0f, -430.0f, 0.0f);
  drawFrontEngineDetails();
  drawBenchDetailedLeft();
  glPopMatrix();

  // TOP OF ALL SHAPES: Lamp Posts
  drawLampPost(mode, 402, 276, 402, 630);
  drawLampPost(mode, 699, 407, 699, 538);
  drawLampPost(mode, 787, 449, 787, 527);
  drawLampPost(mode, 860, 475, 860, 525);
  drawLampPost(mode, 1278, 275, 1278, 584);

  glFlush();
}

int main(int argc, char **argv) {
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(1536, 1024);
  glutInitWindowPosition(0, 0);
  glutCreateWindow("Combined Building, Train and Lamp Scene");

  init();
  glutDisplayFunc(display);
  glutKeyboardFunc(keyboard);
  glutSpecialFunc(specialKeyboard);
  glutTimerFunc(0, timer, 0); // Start animation loop

  glutMainLoop();
  return 0;
}
