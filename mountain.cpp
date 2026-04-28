#include <windows.h>
#include <GL/glut.h>
#include <math.h>
// Initialize screen
void init(void)
{
    glClearColor(0.94f, 0.94f, 0.94f, 0.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 1536.0, 0.0, 1024.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// Draw small block helper
void drawBlock(int x1,int y1,int x2,int y2,int x3,int y3,int x4,int y4)
{
    glColor3f(0.80f, 0.60f, 0.40f);
    glBegin(GL_POLYGON);
        glVertex2i(x1,y1);
        glVertex2i(x2,y2);
        glVertex2i(x3,y3);
        glVertex2i(x4,y4);
    glEnd();
}

// Draw black outline (+2 offset)
void drawOutline(int x1,int y1,int x2,int y2,int x3,int y3,int x4,int y4)
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
        glVertex2i(x1 + 2, y1 + 2);
        glVertex2i(x2 + 2, y2 + 2);
        glVertex2i(x3 + 2, y3 + 2);
        glVertex2i(x4 + 2, y4 + 2);
    glEnd();
}

// ================= MOUNTAIN =================
void drawMountain(void)
{
    // Main mountain from custom left and right ridge points.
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

    // Subtle left-face shade for depth.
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

// Draw Snow Cap
void drawSnow(void)
{
    glColor3f(0.875f, 0.949f, 0.996f); // Specified snow color
    
    // 1. Fill polygon with slight nudge to overlap
    glBegin(GL_POLYGON);
        // Ridge points for the cap (nudge y+1)
        glVertex2i(777, 674); glVertex2i(786, 678); glVertex2i(795, 682); glVertex2i(803, 685);
        glVertex2i(810, 688); glVertex2i(815, 690); glVertex2i(821, 694); glVertex2i(827, 696);
        glVertex2i(832, 699); glVertex2i(836, 701); glVertex2i(840, 703); glVertex2i(844, 705);
        glVertex2i(849, 707); glVertex2i(853, 710); glVertex2i(858, 713); glVertex2i(868, 719);
        glVertex2i(872, 722); glVertex2i(877, 725); glVertex2i(882, 728); glVertex2i(886, 731);
        glVertex2i(891, 734); glVertex2i(894, 736); glVertex2i(898, 738); glVertex2i(902, 740);
        glVertex2i(906, 742); glVertex2i(909, 744); glVertex2i(912, 745); glVertex2i(916, 746);
        glVertex2i(920, 746); glVertex2i(923, 746); glVertex2i(926, 746); glVertex2i(930, 745);
        glVertex2i(934, 744); glVertex2i(938, 743); glVertex2i(942, 742); glVertex2i(946, 740);
        glVertex2i(949, 738); glVertex2i(952, 736); glVertex2i(955, 733); glVertex2i(958, 731);
        glVertex2i(970, 722); glVertex2i(972, 720); glVertex2i(975, 718); glVertex2i(978, 716);
        glVertex2i(983, 714); glVertex2i(985, 712); glVertex2i(988, 710); glVertex2i(991, 708);
        glVertex2i(994, 706); glVertex2i(998, 704); glVertex2i(1002, 702); glVertex2i(1006, 700);
        glVertex2i(1010, 699); glVertex2i(1014, 697); glVertex2i(1018, 695); glVertex2i(1022, 693);
        glVertex2i(1026, 691); glVertex2i(1030, 689); glVertex2i(1034, 687); glVertex2i(1052, 680);

        // Jagged bottom edge (Right to Left) - no nudge
        glVertex2i(1052, 679); glVertex2i(1028, 682); glVertex2i(998, 687); glVertex2i(1024, 666);
        glVertex2i(978, 685); glVertex2i(960, 684); glVertex2i(974, 656); glVertex2i(944, 676);
        glVertex2i(949, 665); glVertex2i(937, 675); glVertex2i(920, 651); glVertex2i(920, 685);
        glVertex2i(903, 670); glVertex2i(905, 681); glVertex2i(864, 656); glVertex2i(879, 684);
        glVertex2i(855, 671); glVertex2i(861, 682); glVertex2i(799, 658); glVertex2i(838, 688);
        glVertex2i(826, 684); glVertex2i(808, 679); glVertex2i(812, 683); glVertex2i(796, 680);
        glVertex2i(776, 673);
    glEnd();

    // 2. Extra line seal on top ridge
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
        glVertex2i(777, 673); glVertex2i(786, 677); glVertex2i(795, 681); glVertex2i(803, 684);
        glVertex2i(810, 687); glVertex2i(815, 689); glVertex2i(821, 693); glVertex2i(827, 695);
        glVertex2i(832, 698); glVertex2i(836, 700); glVertex2i(840, 702); glVertex2i(844, 704);
        glVertex2i(849, 706); glVertex2i(853, 709); glVertex2i(858, 712); glVertex2i(868, 718);
        glVertex2i(872, 721); glVertex2i(877, 724); glVertex2i(882, 727); glVertex2i(886, 730);
        glVertex2i(891, 733); glVertex2i(894, 735); glVertex2i(898, 737); glVertex2i(902, 739);
        glVertex2i(906, 741); glVertex2i(909, 743); glVertex2i(912, 744); glVertex2i(916, 745);
        glVertex2i(920, 745); glVertex2i(923, 745); glVertex2i(926, 745); glVertex2i(930, 744);
        glVertex2i(934, 743); glVertex2i(938, 742); glVertex2i(942, 741); glVertex2i(946, 739);
        glVertex2i(949, 737); glVertex2i(952, 735); glVertex2i(955, 732); glVertex2i(958, 730);
        glVertex2i(970, 721); glVertex2i(972, 719); glVertex2i(975, 717); glVertex2i(978, 715);
        glVertex2i(983, 713); glVertex2i(985, 711); glVertex2i(988, 709); glVertex2i(991, 707);
        glVertex2i(994, 705); glVertex2i(998, 703); glVertex2i(1002, 701); glVertex2i(1006, 699);
        glVertex2i(1010, 698); glVertex2i(1014, 696); glVertex2i(1018, 694); glVertex2i(1022, 692);
        glVertex2i(1026, 690); glVertex2i(1030, 688); glVertex2i(1034, 686); glVertex2i(1052, 679);
    glEnd();
}

// Display
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    drawMountain();
    drawSnow();
    glFlush();
}

// Main
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1536, 1024);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Mountain Visualization");

    init();
    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}
