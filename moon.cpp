// ---------------- MOON ----------------
void drawMoon(int mode) {

    // ONLY NIGHT
    if (mode != 3) return;

    float cx = 650.0f;
    float cy = 500.0f;

    // -------- MOON GLOW (soft white shade) --------
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // outer glow
    glBegin(GL_TRIANGLE_FAN);
        glColor4f(1.0f, 1.0f, 1.0f, 0.12f);
        glVertex2f(cx, cy);

        for (int i = 0; i <= 100; i++) {
            float angle = 2 * 3.1416f * i / 100;
            glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
            glVertex2f(cx + cos(angle) * 90,
                       cy + sin(angle) * 90);
        }
    glEnd();

    // inner glow
    glBegin(GL_TRIANGLE_FAN);
        glColor4f(1.0f, 1.0f, 1.0f, 0.20f);
        glVertex2f(cx, cy);

        for (int i = 0; i <= 100; i++) {
            float angle = 2 * 3.1416f * i / 100;
            glColor4f(1.0f, 1.0f, 1.0f, 0.0f);
            glVertex2f(cx + cos(angle) * 55,
                       cy + sin(angle) * 55);
        }
    glEnd();

    glDisable(GL_BLEND);

    // -------- MOON BODY --------
    glColor3f(1.0f, 1.0f, 0.95f);

    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);

        for (int i = 0; i <= 100; i++) {
            float angle = 2 * 3.1416f * i / 100;
            float x = cx + cos(angle) * 28;
            float y = cy + sin(angle) * 28;
            glVertex2f(x, y);
        }
    glEnd();
}