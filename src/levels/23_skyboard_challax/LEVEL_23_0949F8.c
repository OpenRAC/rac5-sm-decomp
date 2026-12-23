/* RAC5 role
 * Symbol: func_0949F8
 * Name: BuildRingStrip
 * Kind: descriptive
 * Subsystem: Rendering / Geometry
 * Confidence: high
 * Behavior: Writes a closed triangle strip of vertex pairs for a flat ring
 *   around the origin. Each pair has one vertex on the given radius with the
 *   outer color and one on the unit circle with the inner color, texture
 *   coordinates that run once around the ring, and color bytes halved to
 *   floats. Returns nothing.
 * Evidence: cosf, sqrtf and fmodf step an angle around the circle,
 *   func_1BE6B8 converts the texture position to a fixed point integer, and
 *   the 48 byte vertex layout is the one the neighbouring builders at 0x08D5E8
 *   and 0x08D858 write. No caller was read.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0949F8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0949F8 */
extern float cosf(float x);
extern float sqrtf(float x);
extern float fmodf(float x, float y);
extern unsigned int func_1BE6B8(float value);

typedef struct {
    float u;
    float v;
    float q;
    int pad_0C;
    float color[4];
    float x;
    float y;
    float z;
    float w;
} Vertex;

#define SET_VERTEX(p, uv, rgba, px, py, pz)                       \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which is used once, only steers the compiler; without it the code is 4 bytes shorter */ \
        (p)->u = ((uv) & 0xFFFF) * (1.0f / 32768.0f);             \
        (p)->v = (((uv) >> 16) & 0xFFFF) * (1.0f / 32768.0f);     \
        (p)->q = 1.0f;                                            \
        (p)->color[0] = ((rgba) & 0xFF) * 0.5f;                   \
        (p)->color[1] = (((rgba) & 0xFF00) >> 8) * 0.5f;          \
        (p)->color[2] = (((rgba) & 0xFF0000) >> 16) * 0.5f;       \
        (p)->color[3] = (((rgba) & 0xFF000000) >> 24) * 0.5f;     \
        (p)->x = (px);                                            \
        (p)->y = (py);                                            \
        (p)->z = (pz);                                            \
        (p)->w = 1.0f;                                            \
    } while (0)

static __inline__ unsigned int PackUv(float u, unsigned int v)
{
    return func_1BE6B8(u) | (v << 16);
}

static __inline__ void SetVertex(Vertex *vertex, float u, unsigned int v, unsigned int rgba, float x, float y)
{
    SET_VERTEX(vertex, PackUv(u, v), rgba, x, y, 0.0f);
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float angle, float *s, float *c)
{
    *c = cosf(angle);
    *s = Sqrt(1.0f - *c * *c);
    if (angle < 0.0f)
        *s = -*s;
}

static __inline__ float WrapAngle(float angle)
{
    angle = fmodf(angle, 6.2831855f);
    if (angle < -3.1415927f)
        angle += 6.2831855f;
    else if (angle >= 3.1415927f)
        angle -= 6.2831855f;
    return angle;
}

void func_0949F8(Vertex *vertex, unsigned int count, int segments, unsigned int outer, unsigned int inner, float radius)
{
    float step = 1.0f / (float)segments * 6.2831855f;
    float angle = 0.0f;
    int i;

    for (i = 0; i <= segments; i++) {
        float s;
        float c;
        float x;
        float y;
        float u;

        SinCos(angle, &s, &c);
        x = radius * c;
        y = radius * s;
        u = (float)i * 32768.0f / (float)segments;
        SetVertex(&vertex[0], u, 0, outer, x, y);
        SetVertex(&vertex[1], u, 0x8000, inner, c, s);
        angle = WrapAngle(angle + step);
        vertex += 2;
    }
}
