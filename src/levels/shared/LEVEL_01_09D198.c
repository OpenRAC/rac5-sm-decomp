/* RAC5 role
 * Symbol: func_09D198
 * Name: BuildSoftArcBand
 * Kind: descriptive
 * Subsystem: Rendering / Mesh building
 * Confidence: high
 * Behavior: Fills a vertex array with two joined bands that follow an arc of
 *   a unit cylinder from the start to the end angle. The lower band goes from
 *   height -1 to 0 and the upper band from 0 to 1. The vertices at height 0
 *   carry the grey shade of the angle and the outer ones have no colour, so
 *   the band fades out at both edges. A closing vertex for the start angle is
 *   written in front of the upper band.
 * Evidence: LEVEL_01:0x17DEE8 calls it with the vertices of a new mesh and
 *   the angles 0 and 2 pi, next to LEVEL_01:0x09CC10 and LEVEL_01:0x09DA48.
 *   The shade is the fourth power of the sine, as in LEVEL_01 0x09CC10, and
 *   the invert flag turns the opacity around. The second parameter is not
 *   read. Which effects use the mesh is not known.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x09D198, LEVEL_02.REL + 0x0A3A88,
 *   LEVEL_03.REL + 0x09CF20 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x09D198 */
typedef struct {
    float u;
    float v;
    float q;
    float pad0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} Vertex;

extern float cosf(float x);
extern float floorf(float x);
extern float sqrtf(float x);

#define SET_VERTEX(vertex, uv, color, px, py, pz) \
    do { \
        (vertex)->u = ((uv) & 0xFFFF) * (1.0f / 32768.0f); \
        (vertex)->v = (((uv) >> 16) & 0xFFFF) * (1.0f / 32768.0f); \
        (vertex)->q = 1.0f; \
        (vertex)->red = ((color) & 0xFF) * 0.5f; \
        (vertex)->green = (((color) & 0xFF00) >> 8) * 0.5f; \
        (vertex)->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
        (vertex)->alpha = (((color) & 0xFF000000) >> 24) * 0.5f; \
        (vertex)->x = (px); \
        (vertex)->y = (py); \
        (vertex)->z = (pz); \
        (vertex)->w = 1.0f; \
    } while (0)

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float SinFromCos(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static inline float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.15915494f + 0.5f) * 6.2831855f;
}

static inline unsigned int Shade(float sine, int invert)
{
    float square = sine * sine;
    float shade = square * square;
    int gray = (int)(shade * 255.0f);

    if (invert) {
        shade = 1.0f - shade;
    }
    return (int)(shade * 255.0f) << 24 | gray << 16 | gray << 8 | gray;
}

void func_09D198(Vertex *vertices, int count, int segments, int invert, float start, float end)
{
    float inverse = 1.0f / segments;
    float step = (end - start) * inverse;
    float stepCos = cosf(step);
    float stepSin = SinFromCos(step, stepCos);
    float angle = WrapAngle(start);
    float cosine = cosf(angle);
    float sine = SinFromCos(angle, cosine);
    float x = cosine;
    float y = sine;
    int uvStep = 0x8000 / segments;
    unsigned int uv = 0;
    int size = (segments + 1) * 2;
    Vertex *vertex = vertices;
    Vertex *middle = vertices + size;
    Vertex *outer;
    unsigned int color;

    color = Shade(y, invert);
    SET_VERTEX(middle, uv | 0x40000000, color, cosine, sine, 0.0f);
    outer = middle + 1;
    do {
        Vertex *second;
        Vertex *fourth;
        float nextX;
        float nextY;

        color = Shade(y, invert);
        SET_VERTEX(vertex, uv, 0, x, y, -1.0f);
        second = vertex + 1;
        SET_VERTEX(second, uv | 0x40000000, color, x, y, 0.0f);
        vertex += 2;
        SET_VERTEX(outer, uv | 0x40000000, color, x, y, 0.0f);
        fourth = outer + 1;
        SET_VERTEX(fourth, uv | 0x80000000, 0, x, y, 1.0f);
        outer += 2;
        nextX = stepCos * x - stepSin * y;
        nextY = stepCos * y + stepSin * x;
        x = nextX;
        y = nextY;
        uv += uvStep;
    } while (vertex != middle);
}
