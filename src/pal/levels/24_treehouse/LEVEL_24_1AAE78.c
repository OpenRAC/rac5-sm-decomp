/* RAC5 role
 * Symbol: func_1AAE78
 * Name: UpdateTrailSparks
 * Kind: descriptive
 * Subsystem: Effects / Trail
 * Confidence: high
 * Behavior: Moves twenty sparks along a trail of seven segments. Each spark
 *   turns around the trail at a radius that swells and shrinks with the phase
 *   of its segment, shrinks in size, and moves on toward the head segment by
 *   segment. When it has passed the head it starts again with a new angle,
 *   color and texture. Every spark is drawn as a turned quad and fades in.
 * Evidence: The segments and the twenty records are the ones filled by the
 *   neighbor that sets up the trail, and func_1AB650 resets one spark.
 *   func_11A118 rotates D_001E8C08 around the direction of the segment by the
 *   angle of the spark, func_094400 draws a quad for the views in the mask
 *   D_001C70F4, and the speeds of the segments are read from D_003629C8.
 * Scope: SCES_550.19, LEVEL_24.REL + 0x1AC298
 */

/* LEVEL_24.REL:0x1AC298 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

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
    void *owner;
    int unk04;
    int unk08;
    Segment segments[7];
    Spark sparks[20];
} Trail;

typedef struct View View;

extern struct {
    unsigned int mask;
} D_001C70F4;
extern Vec3 D_001E8C08;
extern float D_003629C8[];

extern float sqrtf(float x);
extern float cosf(float x);
extern View *func_092280(unsigned int slot, int alternate);
extern void func_094400(const View *view, const Vec3 *point, int material, float width, float height, unsigned int color, float axis_x, float axis_y,
                        int depth_bias);
extern void func_11A118(Vec3 *out, const Vec3 *v, const Vec3 *axis, float angle);
extern void func_1AB650(Spark *spark, int first);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Sub(Vec3 *o, const Vec3 *a, const Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *o, const Vec3 *a, const Vec3 *b, float k)
{
    o->x = a->x + b->x * k;
    o->y = a->y + b->y * k;
    o->z = a->z + b->z * k;
}

static inline void Lerp(Vec3 *o, const Vec3 *a, const Vec3 *b, float t)
{
    o->x = (b->x - a->x) * t + a->x;
    o->y = (b->y - a->y) * t + a->y;
    o->z = (b->z - a->z) * t + a->z;
}

static inline void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (!(square < 2.3841858e-7f)) {
        k = 1.0f / Sqrt(square);
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static inline float Mix(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline float Cubic(float t, float slope, float start, float cubic, float quadratic)
{
    float square = t * t;

    return square * cubic * t + square * quadratic + t * slope + start;
}

static inline void Floor(float *value, float low)
{
    if (*value < low)
        *value = low;
}

static inline void Wrap(float *value, float low, float high)
{
    if (*value < low)
        *value = high - (low - *value);
    else if (*value > high)
        *value = *value - high + low;
}

static inline const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static inline float SegmentRadius(const Trail *trail, int i)
{
    float phase = trail->segments[i].phase;
    float radius = trail->segments[i].radius;

    if (phase < 0.5f)
        phase += phase;
    else
        phase = 1.0f - (phase - 0.5f) * 2.0f;
    return radius + radius * Cubic(phase, 0.0f, 0.0f, -2.0f, 3.0f) * 0.35f;
}

static inline void DrawQuad(const Vec3 *point, int material, float size, float angle, unsigned int color)
{
    float c;
    float s;
    unsigned int i;

    c = cosf(angle);
    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    for (i = 0; i < 1; i++) {
        if (D_001C70F4.mask & (1 << i))
            func_094400(func_092280(i, 0), point, material, size, size, color, c, s, 0);
    }
}

void func_1AAE78(Trail *trail, const Vec3 *head)
{
    int i;

    for (i = 0; i < 20; i++) {
        Vec3 pos;
        Vec3 direction;
        Vec3 offset;
        float radius;
        int segment;

        trail->sparks[i].angle += -0.36f;
        trail->sparks[i].size -= 0.024f;
        Floor(&trail->sparks[i].size, 0.1f);
        Wrap(&trail->sparks[i].angle, -3.1415927f, 3.1415927f);
        if (trail->sparks[i].progress >= 1.0f) {
            if (trail->sparks[i].segment != 0) {
                trail->sparks[i].progress -= 1.0f;
                trail->sparks[i].segment--;
            } else {
                func_1AB650(&trail->sparks[i], 0);
            }
        }
        segment = trail->sparks[i].segment;
        radius = SegmentRadius(trail, segment) * 1.2f;
        if (segment != 0) {
            Lerp(&pos, &trail->segments[segment].pos, &trail->segments[segment - 1].pos, trail->sparks[i].progress);
            Sub(&direction, &trail->segments[segment].pos, &trail->segments[segment - 1].pos);
            Normalize(&direction);
            radius = Mix(radius, SegmentRadius(trail, segment - 1), trail->sparks[i].progress);
            trail->sparks[i].progress += D_003629C8[segment - 1] * (0.20000002f * STEP);
        } else {
            pos.x = (head->x - trail->segments[0].pos.x) * trail->sparks[i].progress + trail->segments[0].pos.x;
            pos.y = (head->y - trail->segments[0].pos.y) * trail->sparks[i].progress + trail->segments[0].pos.y;
            pos.z = (head->z - trail->segments[0].pos.z) * trail->sparks[i].progress + trail->segments[0].pos.z;
            Sub(&direction, &trail->segments[0].pos, head);
            Normalize(&direction);
            radius = Mix(radius, 0.06f, trail->sparks[i].progress);
            trail->sparks[i].progress += (3.333334f * STEP);
        }
        func_11A118(&offset, &D_001E8C08, &direction, trail->sparks[i].angle);
        AddScaled(&pos, &pos, &offset, radius);
        D_001C70F4.mask = 0xFFFFFFFF;
        DrawQuad(&pos, trail->sparks[i].material, trail->sparks[i].size, trail->sparks[i].angle, trail->sparks[i].color);
        if (trail->sparks[i].color >> 24 < 0x55) {
            unsigned int alpha = (trail->sparks[i].color >> 24) + 0x25;
            unsigned int most = 0xFF;

            trail->sparks[i].color = (trail->sparks[i].color & 0xFFFFFF) | *Min(&alpha, &most) << 24;
        }
    }
}
