/* RAC5 role
 * Symbol: func_0A3080
 * Name: BuildRingStrip
 * Kind: descriptive
 * Subsystem: Rendering / Procedural mesh
 * Confidence: high
 * Behavior: Fills an array of vertices with a closed strip around a unit
 *   circle, two vertices per step, one at height -1 and one at height 1.
 *   Texture S follows the angle from 0 to 1, T is 0 or 1, and every vertex
 *   gets the colour value 128 in all four parts. Two final vertices close the
 *   ring.
 * Evidence: The angle step is a full turn divided by the segment count, and
 *   one rotation built from cosf and sqrtf is applied repeatedly to the
 *   current point. Accepted callers allocate 48 bytes per vertex and pass two
 *   vertices per segment plus two.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0A3080, LEVEL_09.REL + 0x099A48,
 *   LEVEL_15.REL + 0x07EE10 and 1 more placements of this source; 4 complete
 *   USA placements share this behavior
 */

/* LEVEL_02.REL:0x0A3080 */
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

void func_0A3080(Vertex *vertices, int count, int segments)
{
    float step;
    float cosine;
    float sine;
    float x;
    float y;
    float next;
    int turn;
    int increment;
    Vertex *v;
    Vertex *end;

    step = 1.0f / (float)segments * 6.2831855f;
    cosine = cosf(step);
    sine = SineOf(step, cosine);
    increment = 0x8000 / segments;
    turn = 0;
    x = 1.0f;
    y = 0.0f;
    v = vertices;
    end = vertices + count - 2;
    do {
        SET_VERTEX(v, turn * 3.0517578e-05f, 0.0f, x, y, -1.0f);
        SET_VERTEX(v + 1, turn * 3.0517578e-05f, 1.0f, x, y, 1.0f);
        next = cosine * x - sine * y;
        y = cosine * y + sine * x;
        x = next;
        turn += increment;
        v += 2;
    } while (v != end);
    SET_VERTEX(v, 1.0f, 0.0f, 1.0f, 0.0f, -1.0f);
    SET_VERTEX(v + 1, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f);
}
