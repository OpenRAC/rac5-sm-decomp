/* RAC5 role
 * Symbol: func_09C9B0
 * Name: BuildFlatRingStrip
 * Kind: descriptive
 * Subsystem: Rendering / Procedural mesh
 * Confidence: high
 * Behavior: Fills an array of vertices with a closed strip between two
 *   circles, two vertices per step: one on the first radius at height -1 and
 *   one on the second radius at height 1. Texture S follows the angle from 0
 *   to 1, T is 0 or 1, and every vertex gets the colour value 128 in all four
 *   parts. Two final vertices repeat the last points to close the ring.
 * Evidence: The angle step is a full turn divided by the segment count, and
 *   one rotation built from cosf and sqrtf is applied to both points on every
 *   step. The vertex layout and the constants are those of the unit ring
 *   builder at 0x0A3080 of LEVEL_02.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x09C9B0, LEVEL_02.REL + 0x0A32A0,
 *   LEVEL_03.REL + 0x09C738 and 13 more placements of this source; 16 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x09C9B0 */
typedef struct {
    float s;
    float t;
    float q;
    float pad_0C;
    float r;
    float g;
    float b;
    float a;
    float x;
    float y;
    float z;
    float w;
} Vertex;

extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineOf(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

static __inline__ void SetTexture(Vertex *v, float s, float t)
{
    v->s = s;
    v->t = t;
    v->q = 1.0f;
}

static __inline__ void SetColor(Vertex *v, float r, float g, float b, float a)
{
    v->r = r;
    v->g = g;
    v->b = b;
    v->a = a;
}

static __inline__ void SetPosition(Vertex *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = 1.0f;
}

#define SET_VERTEX(v, s, t, x, y, z) \
    do { \
        SetTexture(v, s, t); \
        SetColor(v, 128.0f, 128.0f, 128.0f, 128.0f); \
        SetPosition(v, x, y, z); \
    } while (0)

void func_09C9B0(float inner, Vertex *vertices, int count, float outer, int segments)
{
    float step;
    float cosine;
    float sine;
    float x0;
    float y0;
    float x1;
    float y1;
    float next0;
    float next1;
    int turn;
    int increment;
    Vertex *v;
    Vertex *end;

    step = 1.0f / (float)segments * 6.2831855f;
    cosine = cosf(step);
    sine = SineOf(step, cosine);
    increment = 0x8000 / segments;
    x0 = inner;
    y0 = 0.0f;
    x1 = outer;
    y1 = 0.0f;
    turn = 0;
    v = vertices;
    end = vertices + count - 2;
    do {
        SET_VERTEX(v, turn * 3.0517578e-05f, 0.0f, x0, y0, -1.0f);
        SET_VERTEX(v + 1, turn * 3.0517578e-05f, 1.0f, x1, y1, 1.0f);
        next0 = cosine * x0 - sine * y0;
        y0 = cosine * y0 + sine * x0;
        x0 = next0;
        next1 = cosine * x1 - sine * y1;
        y1 = cosine * y1 + sine * x1;
        x1 = next1;
        turn += increment;
        v += 2;
    } while (v != end);
    SET_VERTEX(v, 1.0f, 0.0f, next0, 0.0f, -1.0f);
    SET_VERTEX(v + 1, 1.0f, 1.0f, next1, 0.0f, 1.0f);
}
