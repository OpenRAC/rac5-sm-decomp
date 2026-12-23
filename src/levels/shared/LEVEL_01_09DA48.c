/* RAC5 role
 * Symbol: func_09DA48
 * Name: BuildSoftEdgedArcBand
 * Kind: descriptive
 * Subsystem: Rendering / Mesh building
 * Confidence: high
 * Behavior: Fills a vertex array with three joined bands that follow an arc
 *   of a unit cylinder from the start to the end angle. The middle band is
 *   solid and the lower and upper bands fade from it to heights -1 and 1; the
 *   edge argument is the height of each fading band. The solid vertices carry
 *   the grey shade of the angle, the fourth power of its sine, which is also
 *   the opacity, and the invert flag turns the opacity around.
 * Evidence: LEVEL_01:0x17DEE8 calls it with the vertices of a new mesh, the
 *   angles 0 and 2 pi and the column's inner radius, next to LEVEL_01:0x09CC10
 *   and LEVEL_01:0x09D198, which build the plain band and the band that fades
 *   from its centre line. The count argument is not read. Texture rows of the
 *   solid band are 0.5 times the edge and 1 minus that.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x09DA48, LEVEL_02.REL + 0x0A4338,
 *   LEVEL_03.REL + 0x09D7D0 and 9 more placements of this source; 12 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x09DA48 */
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
        Vertex *v = (vertex); \
        v->u = ((uv) & 0xFFFF) * (1.0f / 32768.0f); \
        v->v = (((uv) >> 16) & 0xFFFF) * (1.0f / 32768.0f); \
        v->q = 1.0f; \
        v->red = ((color) & 0xFF) * 0.5f; \
        v->green = (((color) & 0xFF00) >> 8) * 0.5f; \
        v->blue = (((color) & 0xFF0000) >> 16) * 0.5f; \
        v->alpha = (((color) & 0xFF000000) >> 24) * 0.5f; \
        v->x = (px); \
        v->y = (py); \
        v->z = (pz); \
        v->w = 1.0f; \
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

void func_09DA48(Vertex *vertices, int count, int segments, float start, float end, float edge, int invert)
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
    Vertex *inner;
    Vertex *outer = middle + size;
    int nearV = (int)(edge * 16384.0f);
    int farV = 0x8000 - nearV;
    float band = 1.0f - edge;
    unsigned int color;
    float low;

    color = Shade(y, invert);
    low = -band;
    SET_VERTEX(middle, uv | nearV << 16, color, cosine, sine, low);
    inner = middle + 1;
    SET_VERTEX(outer, uv | farV << 16, color, cosine, sine, band);
    outer++;
    do {
        unsigned int tint;
        float nextX;
        float nextY;

        tint = Shade(y, invert);
        SET_VERTEX(vertex, uv, 0, x, y, -1.0f);
        SET_VERTEX(vertex + 1, uv | nearV << 16, tint, x, y, -band);
        vertex += 2;
        SET_VERTEX(inner, uv | nearV << 16, tint, x, y, -band);
        SET_VERTEX(inner + 1, uv | farV << 16, tint, x, y, band);
        inner += 2;
        SET_VERTEX(outer, uv | farV << 16, tint, x, y, band);
        SET_VERTEX(outer + 1, uv | 0x80000000, 0, x, y, 1.0f);
        outer += 2;
        nextX = stepCos * x - stepSin * y;
        nextY = stepCos * y + stepSin * x;
        x = nextX;
        y = nextY;
        uv += uvStep;
    } while (vertex != middle);
}
