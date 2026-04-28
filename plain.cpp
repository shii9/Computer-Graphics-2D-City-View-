#include <math.h>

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
//  Plane State
// ============================================================
static float planeX       = -250.0f;  // starts off-screen left
static float planeY       = 750.0f;   // sky height (below the sun)
static bool  planeFly     = false;    // is the plane currently moving?
static bool  planeVisible = false;    // once started, stays visible even when stopped

// ============================================================
//  Draw a detailed airplane shape at (0,0), facing right
// ============================================================
static void drawPlaneShape() {

    /* ---- BOTTOM WING (swept, more corners) ---- */
    glColor3f(0.72f, 0.08f, 0.08f);
    glBegin(GL_POLYGON);
        glVertex2f(  45.0f,  -6.0f);   // root front
        glVertex2f(  58.0f,  -6.0f);   // root front outer
        glVertex2f(  48.0f, -30.0f);   // mid leading edge
        glVertex2f(  35.0f, -58.0f);   // tip leading
        glVertex2f(  22.0f, -88.0f);   // wingtip front
        glVertex2f(  10.0f, -90.0f);   // wingtip point
        glVertex2f(  -8.0f, -88.0f);   // wingtip rear
        glVertex2f( -22.0f, -78.0f);   // tip trailing
        glVertex2f( -38.0f, -50.0f);   // mid trailing
        glVertex2f( -50.0f, -22.0f);   // near root trailing
        glVertex2f( -58.0f,  -6.0f);   // root rear outer
        glVertex2f( -38.0f,  -6.0f);   // root rear
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(  45.0f,  -6.0f);
        glVertex2f(  58.0f,  -6.0f);
        glVertex2f(  48.0f, -30.0f);
        glVertex2f(  35.0f, -58.0f);
        glVertex2f(  22.0f, -88.0f);
        glVertex2f(  10.0f, -90.0f);
        glVertex2f(  -8.0f, -88.0f);
        glVertex2f( -22.0f, -78.0f);
        glVertex2f( -38.0f, -50.0f);
        glVertex2f( -50.0f, -22.0f);
        glVertex2f( -58.0f,  -6.0f);
        glVertex2f( -38.0f,  -6.0f);
    glEnd();

    /* ---- TOP WING (swept, more corners, mirror of bottom) ---- */
    glColor3f(0.85f, 0.12f, 0.12f);
    glBegin(GL_POLYGON);
        glVertex2f(  45.0f,   8.0f);   // root front
        glVertex2f(  58.0f,   8.0f);   // root front outer
        glVertex2f(  48.0f,  30.0f);   // mid leading edge
        glVertex2f(  35.0f,  58.0f);   // tip leading
        glVertex2f(  22.0f,  88.0f);   // wingtip front
        glVertex2f(  10.0f,  92.0f);   // wingtip point
        glVertex2f(  -8.0f,  88.0f);   // wingtip rear
        glVertex2f( -22.0f,  78.0f);   // tip trailing
        glVertex2f( -38.0f,  50.0f);   // mid trailing
        glVertex2f( -50.0f,  22.0f);   // near root trailing
        glVertex2f( -58.0f,   8.0f);   // root rear outer
        glVertex2f( -38.0f,   8.0f);   // root rear
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(  45.0f,   8.0f);
        glVertex2f(  58.0f,   8.0f);
        glVertex2f(  48.0f,  30.0f);
        glVertex2f(  35.0f,  58.0f);
        glVertex2f(  22.0f,  88.0f);
        glVertex2f(  10.0f,  92.0f);
        glVertex2f(  -8.0f,  88.0f);
        glVertex2f( -22.0f,  78.0f);
        glVertex2f( -38.0f,  50.0f);
        glVertex2f( -50.0f,  22.0f);
        glVertex2f( -58.0f,   8.0f);
        glVertex2f( -38.0f,   8.0f);
    glEnd();

    /* ---- FUSELAGE (body) - drawn on top so it covers wing roots ---- */
    glColor3f(0.92f, 0.92f, 0.95f);
    glBegin(GL_POLYGON);
        glVertex2f(-120.0f,   2.0f);    // tail
        glVertex2f( -80.0f,  16.0f);    // upper back
        glVertex2f(  65.0f,  16.0f);    // upper front
        glVertex2f( 112.0f,   8.0f);    // nose top
        glVertex2f( 122.0f,   2.0f);    // nose tip
        glVertex2f( 112.0f,  -5.0f);    // nose bottom
        glVertex2f(  65.0f, -12.0f);    // lower front
        glVertex2f( -80.0f, -12.0f);    // lower back
        glVertex2f(-120.0f,   2.0f);    // tail close
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-120.0f,   2.0f);
        glVertex2f( -80.0f,  16.0f);
        glVertex2f(  65.0f,  16.0f);
        glVertex2f( 112.0f,   8.0f);
        glVertex2f( 122.0f,   2.0f);
        glVertex2f( 112.0f,  -5.0f);
        glVertex2f(  65.0f, -12.0f);
        glVertex2f( -80.0f, -12.0f);
    glEnd();

    /* ---- VERTICAL TAIL FIN (up) ---- */
    glColor3f(0.78f, 0.10f, 0.10f);
    glBegin(GL_POLYGON);
        glVertex2f(-120.0f,  16.0f);
        glVertex2f( -78.0f,  16.0f);
        glVertex2f( -95.0f,  62.0f);
        glVertex2f(-120.0f,  68.0f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-120.0f,  16.0f);
        glVertex2f( -78.0f,  16.0f);
        glVertex2f( -95.0f,  62.0f);
        glVertex2f(-120.0f,  68.0f);
    glEnd();

    /* ---- HORIZONTAL TAIL FIN (bottom) ---- */
    glColor3f(0.72f, 0.08f, 0.08f);
    glBegin(GL_POLYGON);
        glVertex2f( -78.0f, -12.0f);
        glVertex2f( -65.0f, -12.0f);
        glVertex2f( -88.0f, -48.0f);
        glVertex2f(-120.0f, -48.0f);
        glVertex2f(-120.0f, -12.0f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f( -78.0f, -12.0f);
        glVertex2f( -65.0f, -12.0f);
        glVertex2f( -88.0f, -48.0f);
        glVertex2f(-120.0f, -48.0f);
        glVertex2f(-120.0f, -12.0f);
    glEnd();

    /* ---- COCKPIT WINDOW ---- */
    glColor3f(0.45f, 0.82f, 0.95f);
    glBegin(GL_POLYGON);
        glVertex2f(  72.0f,  13.0f);
        glVertex2f( 104.0f,   7.0f);
        glVertex2f( 104.0f,   1.0f);
        glVertex2f(  72.0f,   4.0f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(  72.0f,  13.0f);
        glVertex2f( 104.0f,   7.0f);
        glVertex2f( 104.0f,   1.0f);
        glVertex2f(  72.0f,   4.0f);
    glEnd();

    /* ---- PASSENGER WINDOWS ---- */
    float winXs[] = {22.0f, -3.0f, -28.0f, -53.0f};
    glColor3f(0.6f, 0.88f, 1.0f);
    for (int i = 0; i < 4; ++i) {
        float wx = winXs[i];
        glBegin(GL_POLYGON);
            glVertex2f(wx - 7.0f, 11.0f);
            glVertex2f(wx + 7.0f, 11.0f);
            glVertex2f(wx + 7.0f,  3.0f);
            glVertex2f(wx - 7.0f,  3.0f);
        glEnd();
        glColor3f(0.0f, 0.0f, 0.0f);
        glBegin(GL_LINE_LOOP);
            glVertex2f(wx - 7.0f, 11.0f);
            glVertex2f(wx + 7.0f, 11.0f);
            glVertex2f(wx + 7.0f,  3.0f);
            glVertex2f(wx - 7.0f,  3.0f);
        glEnd();
        glColor3f(0.6f, 0.88f, 1.0f);
    }

    /* ---- ENGINE POD (bottom wing) ---- */
    glColor3f(0.50f, 0.50f, 0.55f);
    glBegin(GL_POLYGON);
        glVertex2f(  12.0f, -85.0f);
        glVertex2f(  28.0f, -85.0f);
        glVertex2f(  28.0f, -100.0f);
        glVertex2f(  12.0f, -100.0f);
    glEnd();
    glColor3f(0.18f, 0.18f, 0.18f);
    glBegin(GL_POLYGON);  // engine nozzle tip
        glVertex2f(  28.0f,  -89.0f);
        glVertex2f(  40.0f,  -92.5f);
        glVertex2f(  28.0f,  -96.0f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(  12.0f, -85.0f);
        glVertex2f(  28.0f, -85.0f);
        glVertex2f(  28.0f, -100.0f);
        glVertex2f(  12.0f, -100.0f);
    glEnd();

    /* ---- ENGINE POD (top wing) ---- */
    glColor3f(0.50f, 0.50f, 0.55f);
    glBegin(GL_POLYGON);
        glVertex2f(  10.0f,  82.0f);
        glVertex2f(  26.0f,  82.0f);
        glVertex2f(  26.0f,  97.0f);
        glVertex2f(  10.0f,  97.0f);
    glEnd();
    glColor3f(0.18f, 0.18f, 0.18f);
    glBegin(GL_POLYGON);  // nozzle tip
        glVertex2f(  26.0f,  86.0f);
        glVertex2f(  38.0f,  89.5f);
        glVertex2f(  26.0f,  93.0f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(  10.0f,  82.0f);
        glVertex2f(  26.0f,  82.0f);
        glVertex2f(  26.0f,  97.0f);
        glVertex2f(  10.0f,  97.0f);
    glEnd();

    /* ---- AIRLINE STRIPE along body ---- */
    glColor3f(0.20f, 0.40f, 0.80f);
    glBegin(GL_POLYGON);
        glVertex2f( -78.0f,  0.0f);
        glVertex2f(  62.0f,  0.0f);
        glVertex2f(  62.0f, -5.0f);
        glVertex2f( -78.0f, -5.0f);
    glEnd();
}

// ============================================================
//  drawPlane() - called from display()
// ============================================================
void drawPlane() {
    if (planeFly) {
        planeX += 4.5f;
        if (planeX > 1700.0f) {
            planeX = -250.0f;  // wrap around: endless loop
        }
    }

    // Stay visible after first start even when stopped (E pressed)
    if (!planeVisible) return;

    glPushMatrix();
    glTranslatef(planeX, planeY, 0.0f);
    glScalef(0.75f, 0.75f, 1.0f);
    drawPlaneShape();
    glPopMatrix();
}

// ============================================================
//  Keyboard handler for S / E
// ============================================================
void planeKeyboard(unsigned char key, int /*x*/, int /*y*/) {
    if (key == 's' || key == 'S') {
        planeFly     = true;
        if (!planeVisible) {
            planeX = -250.0f;  // first-ever start: begin from left edge
        }
        // if already visible (was stopped mid-flight), resume from current planeX
        planeVisible = true;
    } else if (key == 'e' || key == 'E') {
        planeFly = false;      // stop moving — stays visible at current position
    }
    glutPostRedisplay();
}

// ============================================================
//  GLUT callbacks for standalone testing
// ============================================================
static void displayPlane() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Simple sky gradient background
    glBegin(GL_QUADS);
        glColor3f(0.20f, 0.65f, 1.0f);   // top
        glVertex2f(0, 1024); glVertex2f(1536, 1024);
        glColor3f(0.85f, 0.95f, 1.0f);   // bottom
        glVertex2f(1536, 0); glVertex2f(0, 0);
    glEnd();

    // Sun
    glColor3f(1.0f, 0.98f, 0.75f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(250.0f, 840.0f);
        for (int i = 0; i <= 60; ++i) {
            float a = 2.0f * 3.14159f * i / 60.0f;
            glVertex2f(250.0f + cosf(a)*48.0f, 840.0f + sinf(a)*48.0f);
        }
    glEnd();

    drawPlane();

    // Info text
    glColor3f(0.1f, 0.1f, 0.1f);
    glRasterPos2f(20.0f, 30.0f);
    const char* msg = "Press S = Start    E = Stop";
    for (const char* c = msg; *c; ++c)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);

    glutSwapBuffers();
}

static void timerPlane(int val) {
    glutPostRedisplay();
    glutTimerFunc(16, timerPlane, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1536, 1024);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Airplane - S:Start  E:Stop");

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1536.0, 0.0, 1024.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glutDisplayFunc(displayPlane);
    glutKeyboardFunc(planeKeyboard);
    glutTimerFunc(16, timerPlane, 0);
    glutMainLoop();
    return 0;
}
