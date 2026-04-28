#include <windows.h>
#include <GL/glut.h>

// Include left building source with renamed entry symbols.
#define init init_left
#define display display_left
#define main main_left_entry
#include "building_left_3.cpp"
#undef init
#undef display
#undef main

// Include right building source with renamed entry symbols.
#define init init_right
#define display display_right
#define main main_right_entry
#include "building_right_3.cpp"
#undef init
#undef display
#undef main

void initAll(void)
{
    glClearColor(0.94f, 0.94f, 0.94f, 0.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1536.0, 0.0, 1024.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void displayAll(void)
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw right-side background layers first so they stay behind all buildings.
    drawRightSideBackgroundLayers();

    // Left-side building set.
    drawBuilding_Left_3();
    drawBuilding_Left_2();
    drawBuilding_Left_1();

    // Right-side foreground set and top layers.
    drawRightSideForegroundBuildings();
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
    glutCreateWindow("All Buildings Combined");

    initAll();
    glutDisplayFunc(displayAll);
    glutMainLoop();
    return 0;
}
