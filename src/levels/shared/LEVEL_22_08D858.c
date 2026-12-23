/* RAC5 role
 * Symbol: func_08D858
 * Name: BuildSphereStrip
 * Kind: descriptive
 * Subsystem: Rendering / Geometry
 * Confidence: high
 * Behavior: Fills a vertex buffer with one triangle strip that covers a unit
 *   sphere between two polar angles. It steps through the given number of
 *   stacks and slices with precomputed sines and cosines, writes texture
 *   coordinates in 1/32768 steps, a gray color of 128 and the position for
 *   each vertex, and closes every ring with a vertex at u = 1. Between two
 *   rings it adds one repeated vertex, and it stops when the vertex count is
 *   reached. Returns nothing.
 * Evidence: Each vertex has 48 bytes with texture coordinates, four color
 *   floats and x, y, z, 1. The caller LEVEL_22_112900 passes the angles 0 and
 *   pi with 10 stacks and 10 slices. That the strip is drawn as a sky or a
 *   mine is not established here.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x08D858, LEVEL_23.REL + 0x095238; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_22.REL:0x08D858 */
extern float sqrtf(float x);
extern float cosf(float x);

typedef struct {
    float u;
    float v;
    float q;
    float pad0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float Sin(float angle, float c)
{
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f) {
        s = -s;
    }
    return s;
}

static __inline__ void SetVertex(Vertex *p, int u, int v, float x, float y, float z)
{
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 20 bytes longer */
        p->u = (float)u * 3.0517578e-05f;
        p->v = (float)v * 3.0517578e-05f;
        p->q = 1.0f;
        p->r = 128.0f;
        p->g = 128.0f;
        p->b = 128.0f;
        p->a = 128.0f;
        p->x = x;
        p->y = y;
        p->z = z;
        p->w = 1.0f;
    } while (0);
}

void func_08D858(float start, float end, Vertex *vertices, int count, int stacks, int slices)
{
    float stackStep;
    float sliceStep;
    float stackAngle;
    float sliceAngle;
    float stackSin;
    float stackCos;
    float sliceSin;
    float sliceCos;
    float s;
    float c;
    float s0;
    float c0;
    float x0;
    float y0;
    float x1;
    float y1;
    float rowSin;
    float rowCos;
    float t0;
    float t1;
    float startCos;
    int du;
    int dv;
    int u;
    int v;
    int next;
    Vertex *p;
    Vertex *last;
    Vertex *row;

    stackStep = 1.0f / ((float)stacks - 1.0f);
    sliceStep = 1.0f / (float)slices;
    stackAngle = (end - start) * stackStep;
    stackCos = cosf(stackAngle);
    stackSin = Sin(stackAngle, stackCos);
    sliceAngle = sliceStep * 6.2831855f;
    sliceCos = cosf(sliceAngle);
    sliceSin = Sin(sliceAngle, sliceCos);
    dv = 0x8000 / (stacks - 1);
    du = 0x8000 / slices;
    v = 0;
    startCos = cosf(start);
    s = Sin(start, startCos);
    c = startCos;
    p = vertices;
    last = vertices + count;
    do {
        rowSin = s;
        rowCos = c;
        s0 = rowSin;
        c0 = rowCos;
        c = stackCos * rowCos - stackSin * rowSin;
        s = stackCos * rowSin + stackSin * rowCos;
        next = v + dv;
        x0 = s0;
        u = 0;
        y0 = 0.0f;
        x1 = s;
        y1 = 0.0f;
        row = p + slices * 2;
        do {
            SetVertex(&p[0], u, v, x0, y0, c0);
            SetVertex(&p[1], u, next, x1, y1, c);
            p += 2;
            t0 = x0;
            x0 = sliceCos * x0 - sliceSin * y0;
            y0 = sliceCos * y0 + sliceSin * t0;
            t1 = x1;
            x1 = sliceCos * x1 - sliceSin * y1;
            y1 = sliceCos * y1 + sliceSin * t1;
            u += du;
        } while (p != row);
        SetVertex(&p[0], 0x8000, v, s0, 0.0f, c0);
        SetVertex(&p[1], 0x8000, next, s, 0.0f, c);
        p += 2;
        if (p != last) {
            SetVertex(p, 0x8000, next, s, 0.0f, c);
            p++;
        }
        v = next;
    } while (p != last);
}
