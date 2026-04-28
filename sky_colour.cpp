#include <GL/glut.h>

// Current mode (1-3)
int mode = 1;
bool autoPlay = true;

const int MAX_MODE = 3;
const int TIMER_INTERVAL = 1500;

// Gradient structure
struct Gradient {
    float top[3];
    float bottom[3];
};

// SKY gradients (top → horizon)
Gradient skyGradients[MAX_MODE] = {
    // 1) Sunrise / soft warm sky
    {{0.6f, 0.8f, 1.0f}, {1.0f, 0.85f, 0.65f}},

    // 2) Bright day
    {{0.2f, 0.65f, 1.0f}, {0.85f, 0.95f, 1.0f}},

    // 3) Night
    {{0.05f, 0.07f, 0.2f}, {0.15f, 0.18f, 0.35f}}
};

// GROUND gradients (horizon → bottom)
Gradient groundGradients[MAX_MODE] = {
    // 1) Sunrise ground
    {{0.5f, 0.7f, 0.4f}, {0.25f, 0.5f, 0.2f}},

    // 2) Day ground
    {{0.3f, 0.8f, 0.35f}, {0.1f, 0.6f, 0.2f}},

    // 3) Night ground
    {{0.08f, 0.1f, 0.1f}, {0.02f, 0.03f, 0.03f}}
};

// Draw gradient quad
void drawQuad(Gradient grad, float yBottom, float yTop) {
    glBegin(GL_QUADS);
        glColor3fv(grad.bottom); glVertex2f(-1.0f, yBottom);
        glColor3fv(grad.bottom); glVertex2f( 1.0f, yBottom);
        glColor3fv(grad.top);    glVertex2f( 1.0f, yTop);
        glColor3fv(grad.top);    glVertex2f(-1.0f, yTop);
    glEnd();
}

// Display
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Sky
    drawQuad(skyGradients[mode-1], 0.0f, 1.0f);

    // Ground
    drawQuad(groundGradients[mode-1], -1.0f, 0.0f);

    glFlush();
}

// Auto change
void timer(int) {
    if (autoPlay) {
        mode++;
        if (mode > MAX_MODE) mode = 1;
    }

    glutPostRedisplay();
    glutTimerFunc(TIMER_INTERVAL, timer, 0);
}

// Controls
void keyboard(unsigned char key, int, int) {
    if (key == 'n') {
        mode++;
        if (mode > MAX_MODE) mode = 1;
    }
    if (key == 'b') {
        mode--;
        if (mode < 1) mode = MAX_MODE;
    }
    if (key == 'p') {
        autoPlay = !autoPlay;
    }

    glutPostRedisplay();
}

// Init
void init() {
    glClearColor(0,0,0,1);
    glShadeModel(GL_SMOOTH); // IMPORTANT for gradient
}

// Main
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(800,600);
    glutCreateWindow("3 Scene Gradient Sky");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(TIMER_INTERVAL, timer, 0);

    glutMainLoop();
    return 0;
}
