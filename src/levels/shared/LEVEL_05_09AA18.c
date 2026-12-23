/* RAC5 role
 * Symbol: func_09AA18
 * Name: BuildRingStrip
 * Kind: descriptive
 * Subsystem: Effects / Mesh building
 * Confidence: high
 * Behavior: Fills a triangle strip that forms a ring between two radii at
 *   heights -1 and 1. The points of both edges are turned by one segment angle
 *   per step, each edge has its own color, and the texture runs once around
 *   the ring. The last pair closes the ring exactly at the start height with
 *   full texture coordinates. Returns nothing.
 * Evidence: cosf and sqrtf give the rotation of one segment, the texture
 *   step is 32768 divided by the number of segments, and callers such as
 *   LEVEL_05:0x17F458 pass 34 vertices for 16 segments with two radii and two
 *   colors.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x09AA18, LEVEL_22.REL + 0x08C860,
 *   LEVEL_23.REL + 0x092598; 3 complete USA placements share this behavior
 */

/* LEVEL_05.REL:0x09AA18 */
typedef struct {
    float u, v, q;
    unsigned int pad0C;
    float r, g, b, a;
    float x, y, z, w;
} Vertex;

extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    return sine;
}

/* Writes one vertex: texture coordinates packed in 1/32768 steps, a packed color and a position. */
#define SET_VERTEX(vertex, uv, color, px, py, pz)                           \
    do {                                                                    \
        Vertex *out = vertex;                                               \
                                                                            \
        out->u = (float)((uv) & 0xFFFF) * 0.000030517578f;                  \
        out->v = (float)(((uv) >> 16) & 0xFFFF) * 0.000030517578f;          \
        out->q = 1.0f;                                                      \
        out->r = (float)((color) & 0xFF) * 0.5f;                            \
        out->g = (float)(((color) & 0xFF00) >> 8) * 0.5f;                   \
        out->b = (float)(((color) & 0xFF0000) >> 16) * 0.5f;                \
        out->a = (float)(((color) & 0xFF000000) >> 24) * 0.5f;              \
        out->x = px;                                                        \
        out->y = py;                                                        \
        out->z = pz;                                                        \
        out->w = 1.0f;                                                      \
    } while (0)

static __inline__ void Rotate(float *x, float *y, float cosine, float sine)
{
    float turned = cosine * *x - sine * *y;

    *y = cosine * *y + sine * *x;
    *x = turned;
}

void func_09AA18(Vertex *vertices, int count, int segments, float radius1, float radius2, unsigned int color1, unsigned int color2)
{
    float angle = 1.0f / (float)segments * 6.2831855f;
    float cosine = cosf(angle);
    float sine = SineFromCosine(angle, cosine);
    unsigned int step = 0x8000 / segments;
    float x1 = radius1;
    float y1 = 0.0f;
    float x2 = radius2;
    float y2 = 0.0f;
    unsigned int uv = 0;
    Vertex *vertex = vertices;
    Vertex *end = vertices + count - 2;

    do {
        SET_VERTEX(vertex, uv, color1, x1, y1, -1.0f);
        SET_VERTEX(vertex + 1, uv | 0x80000000, color2, x2, y2, 1.0f);
        Rotate(&x1, &y1, cosine, sine);
        Rotate(&x2, &y2, cosine, sine);
        uv += step;
        vertex += 2;
    } while (vertex != end);
    SET_VERTEX(vertex, 0x8000u, color1, x1, 0.0f, -1.0f);
    SET_VERTEX(vertex + 1, 0x80008000u, color2, x2, 0.0f, 1.0f);
}
