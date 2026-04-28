#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <vector>

struct Point2f
{
    float x;
    float y;
};

static Point2f makePoint(float x, float y)
{
    Point2f p;
    p.x = x;
    p.y = y;
    return p;
}

static Point2f addPoint(const Point2f& a, const Point2f& b)
{
    return makePoint(a.x + b.x, a.y + b.y);
}

static Point2f subPoint(const Point2f& a, const Point2f& b)
{
    return makePoint(a.x - b.x, a.y - b.y);
}

static Point2f mulPoint(const Point2f& a, float s)
{
    return makePoint(a.x * s, a.y * s);
}

static float lenPoint(const Point2f& a)
{
    return (float)sqrt(a.x * a.x + a.y * a.y);
}

static Point2f lerpPoint(const Point2f& a, const Point2f& b, float t)
{
    return makePoint(a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t);
}

static float distPoint(const Point2f& a, const Point2f& b)
{
    float dx = b.x - a.x;
    float dy = b.y - a.y;
    return (float)sqrt(dx * dx + dy * dy);
}

static Point2f catmullRomCentripetal(const Point2f& p0, const Point2f& p1,
                                     const Point2f& p2, const Point2f& p3,
                                     float t)
{
    const float alpha = 0.5f;
    const float eps = 0.0001f;

    float t0 = 0.0f;
    float t1 = t0 + (float)pow(distPoint(p0, p1), alpha);
    float t2 = t1 + (float)pow(distPoint(p1, p2), alpha);
    float t3 = t2 + (float)pow(distPoint(p2, p3), alpha);

    if (t1 - t0 < eps) t1 = t0 + eps;
    if (t2 - t1 < eps) t2 = t1 + eps;
    if (t3 - t2 < eps) t3 = t2 + eps;

    float tt = t1 + (t2 - t1) * t;

    Point2f A1 = lerpPoint(p0, p1, (tt - t0) / (t1 - t0));
    Point2f A2 = lerpPoint(p1, p2, (tt - t1) / (t2 - t1));
    Point2f A3 = lerpPoint(p2, p3, (tt - t2) / (t3 - t2));

    Point2f B1 = lerpPoint(A1, A2, (tt - t0) / (t2 - t0));
    Point2f B2 = lerpPoint(A2, A3, (tt - t1) / (t3 - t1));

    return lerpPoint(B1, B2, (tt - t1) / (t2 - t1));
}

static void buildSmoothPolyline(const Point2f* pts, int count, int samplesPerSegment, std::vector<Point2f>& out)
{
    out.clear();
    if (!pts || count < 2) return;
    if (samplesPerSegment < 2) samplesPerSegment = 2;

    for (int i = 0; i < count - 1; i++)
    {
        const Point2f& p0 = pts[(i == 0) ? 0 : (i - 1)];
        const Point2f& p1 = pts[i];
        const Point2f& p2 = pts[i + 1];
        const Point2f& p3 = pts[(i + 2 >= count) ? (count - 1) : (i + 2)];

        int start = (i == 0) ? 0 : 1;
        for (int j = start; j <= samplesPerSegment; j++)
        {
            float t = (float)j / (float)samplesPerSegment;
            out.push_back(catmullRomCentripetal(p0, p1, p2, p3, t));
        }
    }
}

static void resamplePolylineByDistance(const std::vector<Point2f>& in, float step, std::vector<Point2f>& out)
{
    out.clear();
    if (in.size() < 2) return;
    if (step <= 0.0f)
    {
        out = in;
        return;
    }

    const float eps = 0.0001f;

    Point2f current = in[0];
    out.push_back(current);

    float carry = 0.0f;
    for (size_t i = 1; i < in.size(); i++)
    {
        Point2f next = in[i];
        Point2f seg = subPoint(next, current);
        float segLen = lenPoint(seg);

        if (segLen < eps)
        {
            current = next;
            continue;
        }

        Point2f dir = makePoint(seg.x / segLen, seg.y / segLen);

        while (carry + segLen >= step)
        {
            float move = step - carry;
            current = addPoint(current, mulPoint(dir, move));
            out.push_back(current);
            segLen -= move;
            carry = 0.0f;
        }

        carry += segLen;
        current = next;
    }

    if (out.empty() || distPoint(out.back(), in.back()) > 0.01f)
    {
        out.push_back(in.back());
    }
}

static void buildXOffsetCurve(const std::vector<Point2f>& center, float dx, std::vector<Point2f>& out)
{
    out.clear();
    out.resize(center.size());

    for (size_t i = 0; i < center.size(); i++)
    {
        out[i] = makePoint(center[i].x + dx, center[i].y);
    }
}

static void drawLineStrip(const std::vector<Point2f>& pts)
{
    glBegin(GL_LINE_STRIP);
    for (size_t i = 0; i < pts.size(); i++)
    {
        glVertex2f(pts[i].x, pts[i].y);
    }
    glEnd();
}

static void drawQuadFilled(const Point2f& p1, const Point2f& p2, const Point2f& p3, const Point2f& p4,
                           float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_POLYGON);
        glVertex2f(p1.x, p1.y);
        glVertex2f(p2.x, p2.y);
        glVertex2f(p3.x, p3.y);
        glVertex2f(p4.x, p4.y);
    glEnd();
}

static void drawQuadOutline(const Point2f& p1, const Point2f& p2, const Point2f& p3, const Point2f& p4,
                            float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
        glVertex2f(p1.x, p1.y);
        glVertex2f(p2.x, p2.y);
        glVertex2f(p3.x, p3.y);
        glVertex2f(p4.x, p4.y);
    glEnd();
}

static float quadBezier(float a, float b, float c, float t)
{
    float u = 1.0f - t;
    return u * u * a + 2.0f * u * t * b + t * t * c;
}

static void drawNaturalWideCurve(const Point2f& p0, const Point2f& p1, const Point2f& p2,
                                 float width, float r, float g, float b, int samples = 120)
{
    if (samples < 16) samples = 16;
    if (width < 1.0f) width = 1.0f;
    float halfW = width * 0.5f;

    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_STRIP);
    for (int i = 0; i <= samples; ++i)
    {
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
        if (len < 0.0001f) { tx = 0.0f; ty = 1.0f; len = 1.0f; }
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
    for (int i = 0; i <= samples; ++i)
    {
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
        if (len < 0.0001f) { tx = 0.0f; ty = 1.0f; len = 1.0f; }
        tx /= len;
        ty /= len;

        float nx = -ty;
        float ny = tx;
        glVertex2f(x + nx * halfW, y + ny * halfW);
    }
    glEnd();

    glBegin(GL_LINE_STRIP);
    for (int i = 0; i <= samples; ++i)
    {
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
        if (len < 0.0001f) { tx = 0.0f; ty = 1.0f; len = 1.0f; }
        tx /= len;
        ty /= len;

        float nx = -ty;
        float ny = tx;
        glVertex2f(x - nx * halfW, y - ny * halfW);
    }
    glEnd();
}

static void drawFilledCircle(float cx, float cy, float radius, float r, float g, float b, int segments = 72)
{
    if (segments < 12) segments = 12;

    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= segments; i++)
        {
            float t = (2.0f * 3.1415926f * i) / (float)segments;
            float x = cx + cosf(t) * radius;
            float y = cy + sinf(t) * radius;
            glVertex2f(x, y);
        }
    glEnd();
}

static void drawFilledRing(float cx, float cy, float innerR, float outerR, float r, float g, float b, int segments = 96)
{
    if (segments < 12) segments = 12;
    if (outerR < innerR)
    {
        float tmp = innerR;
        innerR = outerR;
        outerR = tmp;
    }

    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_STRIP);
    for (int i = 0; i <= segments; i++)
    {
        float t = (2.0f * 3.1415926f * i) / (float)segments;
        float ct = cosf(t);
        float st = sinf(t);
        glVertex2f(cx + ct * innerR, cy + st * innerR);
        glVertex2f(cx + ct * outerR, cy + st * outerR);
    }
    glEnd();
}

static void drawOutlinedBitmapText(const char* text, float x, float y, void* font,
                                   float fillR, float fillG, float fillB)
{
    // Draw 1px black outline around bitmap text for readability.
    glColor3f(0.0f, 0.0f, 0.0f);
    for (int oy = -1; oy <= 1; oy++)
    {
        for (int ox = -1; ox <= 1; ox++)
        {
            if (ox == 0 && oy == 0) continue;
            glRasterPos2f(x + (float)ox, y + (float)oy);
            for (const char* c = text; *c != '\0'; ++c) glutBitmapCharacter(font, *c);
        }
    }

    glColor3f(fillR, fillG, fillB);
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; ++c) glutBitmapCharacter(font, *c);
}

static void drawSlantedDots(const Point2f& p1, const Point2f& p2, const Point2f& p3, const Point2f& p4, float gap)
{
    if (gap < 1.0f) gap = 1.0f;

    int cols = (int)(1.0f / (gap / 120.0f));
    int rows = (int)(1.0f / (gap / 120.0f));
    if (cols < 3) cols = 3;
    if (rows < 3) rows = 3;

    glColor3f(0.0f, 0.0f, 0.0f);
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    for (int i = 1; i < cols; i++)
    {
        float u = (float)i / (float)cols;
        Point2f top = lerpPoint(p1, p4, u);
        Point2f bottom = lerpPoint(p2, p3, u);

        for (int j = 1; j < rows; j++)
        {
            float v = (float)j / (float)rows;
            Point2f p = lerpPoint(top, bottom, v);
            glVertex2f(p.x, p.y);
        }
    }
    glEnd();
}

static void drawWindowPairLikeLeft(const Point2f& o1, const Point2f& o2, const Point2f& o3, const Point2f& o4)
{
    Point2f i1 = makePoint(o1.x - 3.0f, o1.y - 5.0f);
    Point2f i2 = makePoint(o2.x - 3.0f, o2.y + 8.0f);
    Point2f i3 = makePoint(o3.x + 3.0f, o3.y + 4.0f);
    Point2f i4 = makePoint(o4.x + 3.0f, o4.y - 5.0f);

    drawQuadFilled(o1, o2, o3, o4, 0.224f, 0.161f, 0.067f);
    drawQuadOutline(o1, o2, o3, o4, 0.0f, 0.0f, 0.0f);
    drawQuadFilled(i1, i2, i3, i4, 0.216f, 0.384f, 0.541f);
    drawQuadOutline(i1, i2, i3, i4, 0.0f, 0.0f, 0.0f);
}

static void drawCabDetails()
{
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
    drawQuadFilled(
        makePoint(981.0f, 465.0f), makePoint(981.0f, 282.0f), makePoint(966.0f, 292.0f), makePoint(966.0f, 468.0f),
        0.643f, 0.553f, 0.271f
    );
    drawQuadOutline(
        makePoint(981.0f, 465.0f), makePoint(981.0f, 282.0f), makePoint(966.0f, 292.0f), makePoint(966.0f, 468.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(977.0f, 453.0f), makePoint(977.0f, 301.0f), makePoint(970.0f, 307.0f), makePoint(970.0f, 456.0f),
        0.149f, 0.200f, 0.220f
    );
    drawQuadOutline(
        makePoint(977.0f, 453.0f), makePoint(977.0f, 301.0f), makePoint(970.0f, 307.0f), makePoint(970.0f, 456.0f),
        0.0f, 0.0f, 0.0f
    );

    // Left window 1 (given) + additional windows using same style.
    drawWindowPairLikeLeft(
        makePoint(961.0f, 459.0f), makePoint(961.0f, 385.0f), makePoint(946.0f, 393.0f), makePoint(946.0f, 462.0f)
    );

    drawWindowPairLikeLeft(
        makePoint(939.0f, 461.0f), makePoint(939.0f, 400.0f), makePoint(928.0f, 405.0f), makePoint(928.0f, 462.0f)
    );

    drawWindowPairLikeLeft(
        makePoint(920.0f, 463.0f), makePoint(919.0f, 411.0f), makePoint(910.0f, 415.0f), makePoint(910.0f, 466.0f)
    );

    drawWindowPairLikeLeft(
        makePoint(902.0f, 467.0f), makePoint(902.0f, 420.0f), makePoint(892.0f, 424.0f), makePoint(890.0f, 469.0f)
    );
}

static void drawTopLayerPanels()
{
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
        for (int i = 0; i <= 80; i++)
        {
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
        for (int i = 0; i <= 80; i++)
        {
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

// Curve control points
static const Point2f g_curveCtrlPts[] = {
    {914, 488}, {901, 482}, {888, 476}, {876, 470}, {864, 464},
    {853, 458}, {842, 450}, {834, 438}, {830, 428}, {828, 417},
    {834, 395}, {849, 370}, {867, 349}, {888, 331}, {914, 302},
    {943, 274}, {982, 241}, {1015, 200}, {1050, 167}, {1083, 138},
    {1116, 107}, {1155, 70}, {1194, 37}, {1227, 7}
};

static const int g_curveCtrlCount = (int)(sizeof(g_curveCtrlPts) / sizeof(g_curveCtrlPts[0]));

static void drawCurveGroup()
{
    const float leftDist = 6.0f;
    const float rightBandDist = 16.0f;
    const float rightBorderWidth = 4.0f;

    const float leftR = 0.106f, leftG = 0.137f, leftB = 0.173f;
    const float rightR = 0.624f, rightG = 0.569f, rightB = 0.518f;

    std::vector<Point2f> smooth;
    buildSmoothPolyline(g_curveCtrlPts, g_curveCtrlCount, 30, smooth);
    if (smooth.empty()) return;

    std::vector<Point2f> center;
    resamplePolylineByDistance(smooth, 1.0f, center);
    if (center.size() < 2) return;

    std::vector<Point2f> leftCurve;
    std::vector<Point2f> rightInner;
    std::vector<Point2f> rightOuter;

    buildXOffsetCurve(center, -leftDist, leftCurve);
    buildXOffsetCurve(center, rightBandDist, rightInner);
    buildXOffsetCurve(center, rightBandDist + rightBorderWidth, rightOuter);

    glColor3f(leftR, leftG, leftB);
    glBegin(GL_QUAD_STRIP);
    for (size_t i = 0; i < center.size(); i++)
    {
        glVertex2f(leftCurve[i].x, leftCurve[i].y);
        glVertex2f(center[i].x, center[i].y);
    }
    glEnd();

    glColor3f(rightR, rightG, rightB);
    glBegin(GL_QUAD_STRIP);
    for (size_t i = 0; i < center.size(); i++)
    {
        glVertex2f(center[i].x, center[i].y);
        glVertex2f(rightInner[i].x, rightInner[i].y);
    }
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUAD_STRIP);
    for (size_t i = 0; i < center.size(); i++)
    {
        glVertex2f(rightInner[i].x, rightInner[i].y);
        glVertex2f(rightOuter[i].x, rightOuter[i].y);
    }
    glEnd();

    glColor3f(leftR, leftG, leftB);
    drawLineStrip(leftCurve);

    glColor3f(0.0f, 0.0f, 0.0f);
    drawLineStrip(rightInner);

    glBegin(GL_LINES);
        glVertex2f(rightOuter.back().x, rightOuter.back().y);
        glVertex2f(rightInner.back().x, rightInner.back().y);
    glEnd();
}

void drawDome(float cx, float cy, float width, float height)
{
    float rx = width / 2.0f;
    float ry = height;

    glColor3f(0.88f, 0.64f, 0.28f);
    glBegin(GL_POLYGON);
        glVertex2f(cx - rx, cy);
        for (int i = 0; i <= 80; i++)
        {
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
        for (int i = 0; i <= 80; i++)
        {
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

static void drawSplitBody()
{
    // Left yellow part
    Point2f a1 = makePoint(882.0f, 481.0f);
    Point2f a2 = makePoint(997.0f, 473.0f);
    Point2f a3 = makePoint(997.0f, 270.0f);
    Point2f a4 = makePoint(882.0f, 373.0f);

    // Right green part with curved bottom
    const float leftX  = 997.0f;
    const float rightX = 1194.0f;
    const float topLeftY  = 271.0f;
    const float topRightY = 270.0f;
    const float topCtrlY  = 240.0f;
    const float baseY  = 473.0f;
    const float ctrlY  = 492.0f;

    drawQuadFilled(a1, a2, a3, a4, 0.969f, 0.780f, 0.333f);
    drawQuadOutline(a1, a2, a3, a4, 0.0f, 0.0f, 0.0f);

    std::vector<Point2f> greenTop;
    std::vector<Point2f> greenBottom;
    greenTop.reserve(121);
    greenBottom.reserve(121);
    for (int i = 0; i <= 120; i++)
    {
        float t = i / 120.0f;
        float x = leftX + (rightX - leftX) * t;
        float yTop = quadBezier(topLeftY, topCtrlY, topRightY, t);
        float yBottom = quadBezier(baseY, ctrlY, baseY, t);
        greenTop.push_back(makePoint(x, yTop));
        greenBottom.push_back(makePoint(x, yBottom));
    }

    glColor3f(0.216f, 0.529f, 0.227f);
    glBegin(GL_TRIANGLE_STRIP);
    for (size_t i = 0; i < greenBottom.size(); i++)
    {
        glVertex2f(greenTop[i].x, greenTop[i].y);
        glVertex2f(greenBottom[i].x, greenBottom[i].y);
    }
    glEnd();

    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);

    glBegin(GL_LINE_STRIP);
    for (size_t i = 0; i < greenTop.size(); i++)
    {
        glVertex2f(greenTop[i].x, greenTop[i].y);
    }
    glEnd();

    glBegin(GL_LINE_STRIP);
    for (size_t i = 0; i < greenBottom.size(); i++)
    {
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

static void drawWindowFrame(const Point2f& o1, const Point2f& o2, const Point2f& o3, const Point2f& o4,
                            const Point2f& i1, const Point2f& i2, const Point2f& i3, const Point2f& i4)
{
    drawQuadFilled(o1, o2, o3, o4, 0.510f, 0.376f, 0.200f);
    drawQuadOutline(o1, o2, o3, o4, 0.0f, 0.0f, 0.0f);

    drawQuadFilled(i1, i2, i3, i4, 0.169f, 0.341f, 0.478f);
    drawQuadOutline(i1, i2, i3, i4, 0.0f, 0.0f, 0.0f);
}

void drawShape()
{
    int i;
    float t, xt, yt, xb, yb;

    float x1 = 996.0f,  y1 = 268.0f;
    float x2 = 1197.0f, y2 = 270.0f;
    float x3 = 1197.0f, y3 = 244.0f;
    float x4 = 996.0f,  y4 = 244.0f;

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
    for (i = 0; i <= 100; i++)
    {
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
    for (i = 0; i <= 100; i++)
    {
        t = i / 100.0f;
        xt = (1 - t) * (1 - t) * x1 + 2 * (1 - t) * t * topCx + t * t * x2;
        yt = (1 - t) * (1 - t) * y1 + 2 * (1 - t) * t * topCy + t * t * y2;
        glVertex2f(xt, yt);
    }
    glEnd();

    glBegin(GL_LINE_STRIP);
    for (i = 0; i <= 100; i++)
    {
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

static void drawWheelStyled(float cx, float cy, float rOuter)
{
    // Tire and rim.
    drawFilledCircle(cx, cy, rOuter, 0.055f, 0.086f, 0.133f);
    drawFilledRing(cx, cy, rOuter - 6.0f, rOuter, 0.020f, 0.024f, 0.031f);
    drawFilledCircle(cx, cy, rOuter - 7.0f, 0.365f, 0.510f, 0.678f);

    // Spokes.
    glColor3f(0.180f, 0.263f, 0.380f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    for (int i = 0; i < 8; i++)
    {
        float t = (2.0f * 3.1415926f * i) / 8.0f;
        float x = cx + cosf(t) * (rOuter - 8.0f);
        float y = cy + sinf(t) * (rOuter - 8.0f);
        glVertex2f(cx, cy);
        glVertex2f(x, y);
    }
    glEnd();

    // Hub.
    drawFilledCircle(cx, cy, 6.0f, 0.204f, 0.235f, 0.282f);
    drawQuadOutline(makePoint(cx - rOuter, cy), makePoint(cx, cy + rOuter), makePoint(cx + rOuter, cy), makePoint(cx, cy - rOuter), 0.0f, 0.0f, 0.0f);
}

static void drawFrontEngineDetails()
{
    // Front sign structure (drawn first where needed for back layering).
    drawQuadFilled(
        makePoint(197.0f, 469.0f), makePoint(197.0f, 525.0f), makePoint(192.0f, 525.0f), makePoint(192.0f, 469.0f),
        0.263f, 0.200f, 0.169f
    );
    drawQuadOutline(
        makePoint(197.0f, 469.0f), makePoint(197.0f, 525.0f), makePoint(192.0f, 525.0f), makePoint(192.0f, 469.0f),
        0.0f, 0.0f, 0.0f
    );

    // Main body quads.
    drawQuadFilled(
        makePoint(226.0f, 325.0f), makePoint(226.0f, 243.0f), makePoint(174.0f, 260.0f), makePoint(174.0f, 338.0f),
        0.314f, 0.255f, 0.224f
    );
    drawQuadOutline(
        makePoint(226.0f, 325.0f), makePoint(226.0f, 243.0f), makePoint(174.0f, 260.0f), makePoint(174.0f, 338.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(398.0f, 348.0f), makePoint(398.0f, 275.0f), makePoint(226.0f, 243.0f), makePoint(226.0f, 326.0f),
        0.604f, 0.404f, 0.220f
    );
    drawQuadOutline(
        makePoint(398.0f, 348.0f), makePoint(398.0f, 275.0f), makePoint(226.0f, 243.0f), makePoint(226.0f, 326.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(351.0f, 356.0f), makePoint(398.0f, 348.0f), makePoint(226.0f, 325.0f), makePoint(174.0f, 338.0f),
        0.769f, 0.529f, 0.306f
    );
    drawQuadOutline(
        makePoint(351.0f, 356.0f), makePoint(398.0f, 348.0f), makePoint(226.0f, 325.0f), makePoint(174.0f, 338.0f),
        0.0f, 0.0f, 0.0f
    );

    // Vertical strip details on the front face.
    drawQuadFilled(
        makePoint(224.0f, 326.0f), makePoint(224.0f, 441.0f), makePoint(221.0f, 444.0f), makePoint(221.0f, 325.0f),
        0.314f, 0.239f, 0.192f
    );
    drawQuadOutline(
        makePoint(224.0f, 326.0f), makePoint(224.0f, 441.0f), makePoint(221.0f, 444.0f), makePoint(221.0f, 325.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(224.0f, 326.0f), makePoint(229.0f, 326.0f), makePoint(229.0f, 437.0f), makePoint(224.0f, 441.0f),
        0.631f, 0.420f, 0.188f
    );
    drawQuadOutline(
        makePoint(224.0f, 326.0f), makePoint(229.0f, 326.0f), makePoint(229.0f, 437.0f), makePoint(224.0f, 441.0f),
        0.0f, 0.0f, 0.0f
    );

    // 2nd strip (starts at 392,346 -> 398,348).
    drawQuadFilled(
        makePoint(392.0f, 346.0f), makePoint(390.0f, 461.0f), makePoint(387.0f, 464.0f), makePoint(387.0f, 345.0f),
        0.314f, 0.239f, 0.192f
    );
    drawQuadOutline(
        makePoint(392.0f, 346.0f), makePoint(390.0f, 461.0f), makePoint(387.0f, 464.0f), makePoint(387.0f, 345.0f),
        0.0f, 0.0f, 0.0f
    );
    drawQuadFilled(
        makePoint(392.0f, 346.0f), makePoint(398.0f, 348.0f), makePoint(398.0f, 459.0f), makePoint(390.0f, 461.0f),
        0.631f, 0.420f, 0.188f
    );
    drawQuadOutline(
        makePoint(392.0f, 346.0f), makePoint(398.0f, 348.0f), makePoint(398.0f, 459.0f), makePoint(390.0f, 461.0f),
        0.0f, 0.0f, 0.0f
    );

    // 3rd strip (starts at 347,354 -> 355,354).
    drawQuadFilled(
        makePoint(347.0f, 354.0f), makePoint(345.0f, 469.0f), makePoint(342.0f, 472.0f), makePoint(342.0f, 353.0f),
        0.314f, 0.239f, 0.192f
    );
    drawQuadOutline(
        makePoint(347.0f, 354.0f), makePoint(345.0f, 469.0f), makePoint(342.0f, 472.0f), makePoint(342.0f, 353.0f),
        0.0f, 0.0f, 0.0f
    );
    drawQuadFilled(
        makePoint(347.0f, 354.0f), makePoint(355.0f, 354.0f), makePoint(355.0f, 465.0f), makePoint(345.0f, 469.0f),
        0.631f, 0.420f, 0.188f
    );
    drawQuadOutline(
        makePoint(347.0f, 354.0f), makePoint(355.0f, 354.0f), makePoint(355.0f, 465.0f), makePoint(345.0f, 469.0f),
        0.0f, 0.0f, 0.0f
    );

    // Extra left strip detail.
    drawQuadFilled(
        makePoint(174.0f, 446.0f), makePoint(179.0f, 446.0f), makePoint(179.0f, 337.0f), makePoint(174.0f, 338.0f),
        0.259f, 0.192f, 0.161f
    );
    drawQuadOutline(
        makePoint(174.0f, 446.0f), makePoint(179.0f, 446.0f), makePoint(179.0f, 337.0f), makePoint(174.0f, 338.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(183.0f, 338.0f), makePoint(183.0f, 446.0f), makePoint(179.0f, 446.0f), makePoint(179.0f, 337.0f),
        0.459f, 0.325f, 0.208f
    );
    drawQuadOutline(
        makePoint(183.0f, 338.0f), makePoint(183.0f, 446.0f), makePoint(179.0f, 446.0f), makePoint(179.0f, 337.0f),
        0.0f, 0.0f, 0.0f
    );

    // 1st and 2nd sign connectors.
    drawQuadFilled(
        makePoint(195.0f, 464.0f), makePoint(195.0f, 473.0f), makePoint(155.0f, 443.0f), makePoint(155.0f, 436.0f),
        0.294f, 0.239f, 0.196f
    );
    drawQuadOutline(
        makePoint(195.0f, 464.0f), makePoint(195.0f, 473.0f), makePoint(155.0f, 443.0f), makePoint(155.0f, 436.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(239.0f, 427.0f), makePoint(239.0f, 437.0f), makePoint(195.0f, 473.0f), makePoint(195.0f, 464.0f),
        0.294f, 0.239f, 0.196f
    );
    drawQuadOutline(
        makePoint(239.0f, 427.0f), makePoint(239.0f, 437.0f), makePoint(195.0f, 473.0f), makePoint(195.0f, 464.0f),
        0.0f, 0.0f, 0.0f
    );

    // Sign outer and inner board.
    drawQuadFilled(
        makePoint(388.0f, 522.0f), makePoint(388.0f, 476.0f), makePoint(197.0f, 472.0f), makePoint(197.0f, 525.0f),
        0.616f, 0.392f, 0.173f
    );
    drawQuadOutline(
        makePoint(388.0f, 522.0f), makePoint(388.0f, 476.0f), makePoint(197.0f, 472.0f), makePoint(197.0f, 525.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(384.0f, 518.0f), makePoint(384.0f, 481.0f), makePoint(204.0f, 477.0f), makePoint(204.0f, 520.0f),
        0.424f, 0.235f, 0.075f
    );
    drawQuadOutline(
        makePoint(384.0f, 518.0f), makePoint(384.0f, 481.0f), makePoint(204.0f, 477.0f), makePoint(204.0f, 520.0f),
        0.0f, 0.0f, 0.0f
    );

    // Awning inside requested quad: (388,476)-(421,448)-(239,437)-(197,472)
    Point2f awTopL = makePoint(197.0f, 472.0f);
    Point2f awTopR = makePoint(388.0f, 476.0f);
    Point2f awBotR = makePoint(421.0f, 448.0f);
    Point2f awBotL = makePoint(239.0f, 437.0f);

    drawQuadFilled(awTopL, awTopR, awBotR, awBotL, 0.937f, 0.792f, 0.514f);
    const int stripeCount = 9;
    for (int i = 0; i < stripeCount; i++)
    {
        if (i % 2 == 0) continue;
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

    drawQuadFilled(
        makePoint(281.0f, 358.0f), makePoint(281.0f, 339.0f), makePoint(269.0f, 340.0f), makePoint(269.0f, 359.0f),
        0.898f, 0.816f, 0.655f
    );
    drawQuadOutline(
        makePoint(281.0f, 358.0f), makePoint(281.0f, 339.0f), makePoint(269.0f, 340.0f), makePoint(269.0f, 359.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(378.0f, 368.0f), makePoint(375.0f, 348.0f), makePoint(367.0f, 349.0f), makePoint(366.0f, 367.0f),
        0.729f, 0.545f, 0.357f
    );
    drawQuadOutline(
        makePoint(378.0f, 368.0f), makePoint(375.0f, 348.0f), makePoint(367.0f, 349.0f), makePoint(366.0f, 367.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(198.0f, 355.0f), makePoint(197.0f, 337.0f), makePoint(190.0f, 337.0f), makePoint(187.0f, 354.0f),
        0.949f, 0.839f, 0.475f
    );
    drawQuadOutline(
        makePoint(198.0f, 355.0f), makePoint(197.0f, 337.0f), makePoint(190.0f, 337.0f), makePoint(187.0f, 354.0f),
        0.0f, 0.0f, 0.0f
    );

    // Sign text.
    drawOutlinedBitmapText("COFFEE STOP", 216.0f, 493.0f, GLUT_BITMAP_TIMES_ROMAN_24,
                           0.957f, 0.827f, 0.380f);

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
    drawQuadFilled(
        makePoint(226.0f, 325.0f), makePoint(398.0f, 348.0f), makePoint(398.0f, 340.0f), makePoint(226.0f, 319.0f),
        0.310f, 0.216f, 0.118f
    );
    drawQuadOutline(
        makePoint(226.0f, 325.0f), makePoint(398.0f, 348.0f), makePoint(398.0f, 340.0f), makePoint(226.0f, 319.0f),
        0.0f, 0.0f, 0.0f
    );
    drawQuadFilled(
        makePoint(226.0f, 319.0f), makePoint(398.0f, 340.0f), makePoint(398.0f, 336.0f), makePoint(226.0f, 315.0f),
        0.180f, 0.141f, 0.090f
    );

    // Center badge circles.
    drawFilledCircle(319.0f, 297.0f, 7.0f, 0.467f, 0.255f, 0.059f);
    drawFilledRing(319.0f, 297.0f, 19.0f, 25.0f, 0.541f, 0.333f, 0.188f);
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 72; i++)
    {
        float t = (2.0f * 3.1415926f * i) / 72.0f;
        glVertex2f(319.0f + cosf(t) * 19.0f, 297.0f + sinf(t) * 19.0f);
    }
    glEnd();
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < 72; i++)
    {
        float t = (2.0f * 3.1415926f * i) / 72.0f;
        glVertex2f(319.0f + cosf(t) * 25.0f, 297.0f + sinf(t) * 25.0f);
    }
    glEnd();

    // Wheels.
    drawWheelStyled(267.0f, 246.0f, 24.0f);
    drawWheelStyled(379.0f, 266.0f, 22.0f);
}

static void drawBenchDetailedLeft()
{
    // Backrest slat 1
    drawQuadFilled(
        makePoint(176.0f, 269.0f), makePoint(186.0f, 264.0f), makePoint(4.0f, 233.0f), makePoint(1.0f, 236.0f),
        0.714f, 0.447f, 0.153f
    );
    drawQuadOutline(
        makePoint(176.0f, 269.0f), makePoint(186.0f, 264.0f), makePoint(4.0f, 233.0f), makePoint(1.0f, 236.0f),
        0.0f, 0.0f, 0.0f
    );

    // Backrest slat 2 (shadow band)
    drawQuadFilled(
        makePoint(186.0f, 264.0f), makePoint(186.0f, 257.0f), makePoint(4.0f, 224.0f), makePoint(4.0f, 233.0f),
        0.451f, 0.251f, 0.043f
    );
    drawQuadOutline(
        makePoint(186.0f, 264.0f), makePoint(186.0f, 257.0f), makePoint(4.0f, 224.0f), makePoint(4.0f, 233.0f),
        0.0f, 0.0f, 0.0f
    );

    // Seat plank with black border
    drawQuadFilled(
        makePoint(144.0f, 275.0f), makePoint(171.0f, 270.0f), makePoint(0.0f, 239.0f), makePoint(0.0f, 251.0f),
        0.565f, 0.298f, 0.031f
    );
    drawQuadOutline(
        makePoint(144.0f, 275.0f), makePoint(171.0f, 270.0f), makePoint(0.0f, 239.0f), makePoint(0.0f, 251.0f),
        0.0f, 0.0f, 0.0f
    );

    // Right leg (dark and lit faces)
    drawQuadFilled(
        makePoint(168.0f, 253.0f), makePoint(180.0f, 213.0f), makePoint(173.0f, 214.0f), makePoint(161.0f, 251.0f),
        0.255f, 0.133f, 0.051f
    );
    drawQuadFilled(
        makePoint(177.0f, 255.0f), makePoint(186.0f, 214.0f), makePoint(180.0f, 213.0f), makePoint(168.0f, 253.0f),
        0.616f, 0.384f, 0.086f
    );

    // Left leg (dark and lit faces)
    drawQuadFilled(
        makePoint(14.0f, 225.0f), makePoint(24.0f, 182.0f), makePoint(19.0f, 185.0f), makePoint(8.0f, 225.0f),
        0.220f, 0.118f, 0.020f
    );
    drawQuadFilled(
        makePoint(24.0f, 227.0f), makePoint(34.0f, 184.0f), makePoint(24.0f, 182.0f), makePoint(14.0f, 225.0f),
        0.569f, 0.322f, 0.086f
    );

    // Inner seat support
    drawQuadFilled(
        makePoint(135.0f, 247.0f), makePoint(130.0f, 227.0f), makePoint(120.0f, 228.0f), makePoint(124.0f, 245.0f),
        0.263f, 0.153f, 0.055f
    );

    // Extra parallel slats with black border
    drawQuadFilled(
        makePoint(0.0f, 302.0f), makePoint(133.0f, 318.0f), makePoint(129.0f, 329.0f), makePoint(0.0f, 314.0f),
        0.702f, 0.431f, 0.122f
    );
    drawQuadOutline(
        makePoint(0.0f, 302.0f), makePoint(133.0f, 318.0f), makePoint(129.0f, 329.0f), makePoint(0.0f, 314.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(134.0f, 315.0f), makePoint(137.0f, 305.0f), makePoint(0.0f, 286.0f), makePoint(0.0f, 298.0f),
        0.651f, 0.388f, 0.106f
    );
    drawQuadOutline(
        makePoint(134.0f, 315.0f), makePoint(137.0f, 305.0f), makePoint(0.0f, 286.0f), makePoint(0.0f, 298.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(138.0f, 300.0f), makePoint(140.0f, 292.0f), makePoint(0.0f, 271.0f), makePoint(0.0f, 281.0f),
        0.604f, 0.353f, 0.090f
    );
    drawQuadOutline(
        makePoint(138.0f, 300.0f), makePoint(140.0f, 292.0f), makePoint(0.0f, 271.0f), makePoint(0.0f, 281.0f),
        0.0f, 0.0f, 0.0f
    );

    drawQuadFilled(
        makePoint(140.0f, 287.0f), makePoint(141.0f, 279.0f), makePoint(0.0f, 256.0f), makePoint(0.0f, 266.0f),
        0.549f, 0.314f, 0.078f
    );
    drawQuadOutline(
        makePoint(140.0f, 287.0f), makePoint(141.0f, 279.0f), makePoint(0.0f, 256.0f), makePoint(0.0f, 266.0f),
        0.0f, 0.0f, 0.0f
    );

    // Ground shadow to blend naturally
    glColor4f(0.020f, 0.020f, 0.020f, 0.20f);
    glBegin(GL_POLYGON);
        glVertex2f(8.0f, 176.0f);
        glVertex2f(196.0f, 204.0f);
        glVertex2f(184.0f, 188.0f);
        glVertex2f(0.0f, 162.0f);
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
    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Train line 1
    drawNaturalWideCurve(
        makePoint(1236.0f, 0.0f),   // start
        makePoint(836.0f, 396.0f),  // middle control
        makePoint(925.0f, 500.0f),  // end
        5.0f,
        0.788f, 0.694f, 0.573f
    );

    // Train line 2
    drawNaturalWideCurve(
        makePoint(1471.0f, 0.0f),   // start
        makePoint(943.0f, 396.0f),  // middle control
        makePoint(925.0f, 500.0f),  // end
        5.0f,
        0.788f, 0.694f, 0.573f
    );

    // Train line 2
    drawNaturalWideCurve(
        makePoint(1471.0f, 0.0f),   // start
        makePoint(943.0f, 396.0f),  // middle control
        makePoint(925.0f, 500.0f),  // end
        5.0f,
        0.788f, 0.694f, 0.573f
    );

    // Move full train left and a bit up (above rail line)
    glPushMatrix();
    glTranslatef(-5.0f, 6.0f, 0.0f);
    // Uniformly scale down full train shapes.
    glTranslatef(980.0f, 430.0f, 0.0f);
    glScalef(0.85f, 0.85f, 1.0f);
    glTranslatef(-980.0f, -430.0f, 0.0f);

    // Left/front train body and wheels.
    drawFrontEngineDetails();

    // Detailed bench at left side (drawn after shop so bench stays in front).
    drawBenchDetailedLeft();

    // Layered top canopy panels.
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

    // Dome
    float left = 993.0f;
    float right = 1194.0f;
    float baseY = 473.0f;
    float cx = (left + right) / 2.0f;
    float width = right - left;
    float topY = 525.0f;
    float height = topY - baseY;
    drawDome(cx, baseY, width, height);

    // Split body with curved green side
    drawSplitBody();

    // Extra shape
    drawShape();

    // Door, windows, dots, and extra circles.
    drawCabDetails();

    // Circular detail:
    // center (1103, 291), inner radius to x=1118, outer radius to x=1124.
    drawFilledCircle(1103.0f, 291.0f, 15.0f, 0.980f, 0.867f, 0.306f);
    drawFilledRing(1103.0f, 291.0f, 15.0f, 21.0f, 0.216f, 0.306f, 0.337f);

    // Windows on top of everything
    drawWindowFrame(
        makePoint(1133, 454), makePoint(1133, 355), makePoint(1067, 355), makePoint(1067, 454),
        makePoint(1128, 447), makePoint(1128, 361), makePoint(1073, 361), makePoint(1073, 447)
    );

    drawWindowFrame(
        makePoint(1053, 455), makePoint(1053, 355), makePoint(1006, 363), makePoint(1006, 458),
        makePoint(1049, 448), makePoint(1049, 362), makePoint(1013, 367), makePoint(1013, 452)
    );

    drawWindowFrame(
        makePoint(1186, 457), makePoint(1186, 361), makePoint(1145, 358), makePoint(1145, 453),
        makePoint(1181, 450), makePoint(1181, 367), makePoint(1151, 365), makePoint(1151, 446)
    );

    glPopMatrix();
    glFlush();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1536, 1024);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Duplicated Smooth Curve");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
