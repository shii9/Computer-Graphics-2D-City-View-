#include <windows.h>
#include <GL/glut.h>
#include <cmath>

extern int mode;
extern float cloudMove;

static void circle(float r, float ry, float cx, float cy)
{
    int segments = 32;
    glBegin(GL_POLYGON);
    for (int i = 0; i < segments; i++)
    {
        float theta = 2.0f * 3.1415926f * float(i) / float(segments);
        // Slightly squashed circles for a more cloud-like appearance
        float x = r * cosf(theta);
        float y = ry * sinf(theta);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

void setCloudColor()
{
    // Mode-aware but user requested "only day time" in the prompt message 
    // so we handle the condition in drawClouds().
    // For "more white deep colour", we use very high values.
    glColor3f(0.98f, 0.98f, 1.0f); 
}

void drawCloud(float x, float y, float s)
{
    setCloudColor();

    // Purely circular geometry as requested (no polygon base)
    circle(70 * s, 45 * s, x, y);
    circle(95 * s, 55 * s, x + 70 * s, y + 5 * s);
    circle(70 * s, 45 * s, x + 145 * s, y);

    circle(55 * s, 40 * s, x + 20 * s, y + 35 * s);
    circle(70 * s, 50 * s, x + 80 * s, y + 45 * s);
    circle(55 * s, 40 * s, x + 140 * s, y + 35 * s);
    
    // Additional circles to fill the middle/bottom for a "deep" look without polygons
    circle(80 * s, 30 * s, x + 40 * s, y - 5 * s);
    circle(80 * s, 30 * s, x + 110 * s, y - 5 * s);
}

void drawClouds()
{
    if (mode != 0) return; // Only show during day time

    glPushMatrix();
    glTranslatef(cloudMove, 0, 0);

    // Adjusted Y coordinates to be within 0-1024 bound (max ortho)
    drawCloud(40, 850, 0.55f);
    drawCloud(200, 780, 0.80f);
    drawCloud(850, 820, 0.85f);
    drawCloud(1240, 750, 0.35f);
    drawCloud(1550, 880, 1.00f);

    glPopMatrix();

    cloudMove += 0.05f;
    if (cloudMove > 2048)
        cloudMove = -2048;
}
