/* RAC5 role
 * Symbol: func_1D7B30
 * Name: UpdateAndDrawTrail
 * Kind: descriptive
 * Subsystem: Effects / Trail
 * Confidence: high
 * Behavior: Moves the seven segments and the twenty sparks of a trail, then
 *   draws the trail as a tube of thirteen-sided rings from the head to the
 *   last segment. The ring radius swells and shrinks with the phase of its
 *   segment, which moves on by 0.05 each call, and the segments take their own
 *   packed colors. A turned glow quad with 0.4 of the segment opacity is drawn
 *   at the first six joints, and both texture offsets scroll and wrap between
 *   0 and 1.
 * Evidence: func_1D8B80 and func_1D9110 are the accepted updates of the
 *   segments and the sparks of the same record, and func_09C180 draws a quad
 *   on a surface. Nothing is drawn when func_098970 gives no room for the 182
 *   vertices. LEVEL_01:0x1B3EB0 calls it with the trail of a gadget, the start
 *   point and a target. Which gadget owns the trail is not known from this
 *   body.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x1D9008
 */

/* LEVEL_01.REL:0x1D9008 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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

typedef struct {
    Vec3 pos;
    Vec3 up;
    float radius;
    float phase;
    unsigned int color;
} Segment;

typedef struct {
    int segment;
    float angle;
    float progress;
    int material;
    float size;
    unsigned int color;
} Spark;

typedef struct {
    char pad_00[0x10];
    Vec3 forward;
} Source;

typedef struct {
    Source *source;
} Work;

typedef struct {
    char pad_00[0x58];
    Work *work;
} Owner;

typedef struct {
    Owner *owner;
    float scroll_s;
    float scroll_t;
    Segment segments[7];
    Spark sparks[20];
} Trail;

extern "C" {
extern struct {
    unsigned int mask;
} D_001F6474;
extern unsigned int D_0020941C;
extern int D_00209420;
extern int D_00210978[];
extern int D_002109A0[];
extern Vec3 D_00217E88;
extern int D_0029C608[];
extern int D_0029C610[];
extern int D_0029C628[];
extern int D_0029C630[];
extern int D_0029C638[];

extern float cosf(float angle);
extern float sqrtf(float x);
extern int func_098970(int vertices, int count, int state, int d, int e, void *mesh, unsigned int view);
extern void func_09C180(const Vec3 *position, const Vec3 *normal, unsigned int state, unsigned int color, float width, float height, float sine, float cosine);
extern void func_1D8B80(Trail *trail, const Vec3 *head, void *target);
extern void func_1D9110(Trail *trail, const Vec3 *head);
extern unsigned int func_1EB278(float value) __attribute__((const));
void func_1D7B30(Trail *trail, const Vec3 *head, void *target);
}

static inline Vertex *Reserve(int count, unsigned int state, unsigned int view)
{
    int cursor = D_0029C608[view];
    int mask = D_002109A0[(state >> 2) & 0xF] - 1;
    int start = (cursor + mask) & ~mask;
    int left = D_0029C610[view] - (start - cursor);
    int size = count * D_00210978[(state >> 2) & 0xF];

    if (left < size)
        return 0;
    D_0029C628[view] = 0;
    D_0029C630[view] = 0;
    D_0029C638[view] = -1;
    D_0029C610[view] = left - size;
    D_0029C608[view] = start + size;
    if (!func_098970(start, count, state, 0, 0, 0, view))
        return 0;
    return (Vertex *)start;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (!(square < 2.384185791015625e-07f)) {
        scale = 1.0f / Sqrt(square);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static inline void CosSin(float *sine, float *cosine, float angle)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static inline float Cubic(float t, float slope, float start, float cubic, float quadratic)
{
    float square = t * t;

    return square * cubic * t + square * quadratic + t * slope + start;
}

static inline void Wrap(float *value, const float &low, const float &high)
{
    if (*value < low)
        *value = high - (low - *value);
    else if (*value > high)
        *value = *value - high + low;
}

static inline float Swell(float phase)
{
    if (phase < 0.5f) {
        phase += phase;
    } else {
        float past = phase - 0.5f;

        phase = 1.0f - past * 2.0f;
    }
    return Cubic(phase, 0.0f, 0.0f, -2.0f, 3.0f);
}

static inline unsigned int PackCoord(unsigned int s, unsigned int t)
{
    return s | (t << 16);
}

static inline void DrawGlow(const Vec3 *point, const Vec3 *normal, int material, float size, float angle, unsigned int color)
{
    float cosine;
    float sine;

    CosSin(&sine, &cosine, angle);
    func_09C180(point, normal, material, color, size, size, sine, cosine);
}

#define SET_VERTEX(vertex, coord, color, position) \
    do { \
        Vertex *dst = (vertex); \
 \
        dst->s = ((coord) & 0xFFFF) * 3.0517578125e-05f; \
        dst->t = (((coord) >> 16) & 0xFFFF) * 3.0517578125e-05f; \
        dst->q = 1.0f; \
        dst->r = ((color) & 0xFF) * 0.5f; \
        dst->g = (((color) & 0xFF00) >> 8) * 0.5f; \
        dst->b = (((color) & 0xFF0000) >> 16) * 0.5f; \
        dst->a = (((color) & 0xFF000000) >> 24) * 0.5f; \
        dst->x = (position).x; \
        dst->y = (position).y; \
        dst->z = (position).z; \
        dst->w = 1.0f; \
    } while (0)

void func_1D7B30(Trail *trail, const Vec3 *head, void *target)
{
    Source *source = trail->owner->work->source;
    int stride = 26;
    Vertex *vertices;

    func_1D8B80(trail, head, target);
    func_1D9110(trail, head);
    vertices = Reserve(stride * 7, D_0020941C, 0);
    if (vertices != 0) {
        Vec3 ring[13];
        float cosines[13];
        float sines[13];
        Vec3 direction;
        Vec3 forward;
        Vec3 side;
        Vec3 up;
        Vec3 start;
        float step = 0.5235988f;
        float angle = -3.1415927f;

        Subtract(&direction, &trail->segments[0].pos, head);
        Normalize(&direction);
        Copy(&forward, &source->forward);
        Cross(&side, &forward, &direction);
        Normalize(&side);
        Cross(&up, &direction, &side);
        Copy(&start, head);
        for (unsigned int i = 0; i < 13; i++) {
            CosSin(&sines[i], &cosines[i], angle);
            AddScaled(&ring[i], &start, &side, cosines[i] * 0.06f);
            AddScaled(&ring[i], &ring[i], &up, sines[i] * 0.06f);
            angle += step;
        }
        for (unsigned int i = 0; i < 7; i++) {
            Vec3 center;
            Vec3 position;
            float radius = trail->segments[i].radius;

            radius += radius * Swell(trail->segments[i].phase) * 0.35f;
            trail->segments[i].phase += (0.050000004f * STEP);
            Wrap(&trail->segments[i].phase, 0.0f, 1.0f);
            Copy(&center, &trail->segments[i].pos);
            for (unsigned int k = 0; k < 13; k++) {
                unsigned int near_coord;
                unsigned int far_coord;
                unsigned int near_color;
                unsigned int far_color;
                int s;

                AddScaled(&position, &center, &side, cosines[k] * radius);
                AddScaled(&position, &position, &up, sines[k] * radius);
                s = (int)(k * 0x8000 / 12.0f + trail->scroll_s * 32768.0f);
                near_coord = PackCoord(s, func_1EB278(trail->scroll_t * 32768.0f + 32768.0f));
                far_coord = PackCoord(s, func_1EB278(trail->scroll_t * 32768.0f + 0.0f));
                near_color = trail->segments[i].color;
                far_color = near_color;
                if (i >= 3)
                    far_color = trail->segments[i - 1].color;
                SET_VERTEX(&vertices[k * 2], near_coord, near_color, ring[k]);
                SET_VERTEX(&vertices[k * 2 + 1], far_coord, far_color, position);
                Copy(&ring[k], &position);
            }
            trail->scroll_s += (0.10000000894069672f * STEP);
            Wrap(&trail->scroll_s, 0.0f, 1.0f);
            Copy(&start, &center);
            if (i < 6) {
                float turn;
                unsigned int color;

                radius *= 1.3f;
                turn = -trail->scroll_s * 6.2831855f + i * 0.7853982f;
                Wrap(&turn, -3.1415927f, 3.1415927f);
                color = ((int)((trail->segments[i].color >> 24 & 0xFF) * 0.4f) << 24) | 0xFFFFFF;
                D_001F6474.mask = 0xFFFFFFFF;
                DrawGlow(&trail->segments[i].pos, &direction, D_00209420, radius, turn, color);
                Subtract(&direction, &trail->segments[i + 1].pos, &trail->segments[i].pos);
                Normalize(&direction);
                Cross(&side, &D_00217E88, &direction);
                Normalize(&side);
                Cross(&up, &direction, &side);
            }
            vertices += stride;
        }
        trail->scroll_s += -0.048f;
        Wrap(&trail->scroll_s, 0.0f, 1.0f);
        trail->scroll_t += -(0.20000002f * STEP);
        Wrap(&trail->scroll_t, 0.0f, 1.0f);
    }
}
