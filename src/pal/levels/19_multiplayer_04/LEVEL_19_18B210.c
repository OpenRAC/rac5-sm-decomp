/* RAC5 role
 * Symbol: func_18B210
 * Name: UpdateExhaustSparks
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: medium
 * Behavior: Moves and draws the twenty sparks of an exhaust trail. Each
 *   spark turns, shrinks down to a limit and advances along the seven trail
 *   nodes, from the last node to the given head point, and is reset when it
 *   passes the head. Its position is set around the line between two nodes at
 *   a distance taken from the widths and phases of these nodes, and a turned
 *   sprite is drawn in every active view while the alpha of the color grows to
 *   full.
 * Evidence: The record layout matches the trail setup LEVEL_19:0x189958 and
 *   the spark reset func_18B9E8. func_103970 turns a fixed vector around the
 *   node direction, D_002E6120 holds the step per node, D_001A55C4 is read as
 *   a view mask before func_08C048 draws the sprite. What the trail represents
 *   on screen is not confirmed.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x18C620
 */

/* LEVEL_19.REL:0x18C620 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned int u32;

typedef struct { float x, y, z; } Vec3;

typedef struct {
    int node;
    float angle;
    float step;
    int texture;
    float size;
    u32 color;
} Spark;

typedef struct {
    Vec3 pos;
    Vec3 tint;
    float width;
    float phase;
    u32 color;
} Node;

typedef struct {
    char pad00[0xC];
    Node node[7];
    Spark spark[20];
} Trail;

extern const float D_002E6120[];
extern float D_001CDF48[];
extern struct { u32 views; } D_001A55C4;

extern float cosf(float);
extern float sqrtf(float);
extern void func_18B9E8(void *spark, int flag);
extern void func_103970(float *out, float *in, float *axis, float angle);
extern void *func_08A358(int view, int camera);
extern void func_08C048(void *camera, Vec3 *pos, int texture, float width, float height, u32 color, float c, float s, int flags);

static inline void ClampMin(float *value, float low)
{
    if (*value < low)
        *value = low;
}

static inline void Wrap(float *value, float low, float high)
{
    float v = *value;

    if (v < low)
        *value = high - (low - v);
    else if (v > high)
        *value = low + (v - high);
}

static inline float Curve(float t, float d, float a, float b, float c)
{
    return t * t * a * t + t * t * b + t * c + d;
}

static inline float GetWidth(const Trail *trail, int node)
{
    float width = trail->node[node].width;
    float phase = trail->node[node].phase;

    if (phase < 0.5f)
        phase = phase + phase;
    else
        phase = 1.0f - ((phase - 0.5f) + (phase - 0.5f));
    return width + width * Curve(phase, 0.0f, -2.0f, 3.0f, 0.0f) * 0.35f;
}

static inline float Lerp(float a, float b, float t)
{
    return (b - a) * t + a;
}

static inline void LerpVec(Vec3 *out, const Vec3 *a, const Vec3 *b, float t)
{
    out->x = Lerp(a->x, b->x, t);
    out->y = Lerp(a->y, b->y, t);
    out->z = Lerp(a->z, b->z, t);
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *add, float scale)
{
    out->x += add->x * scale;
    out->y += add->y * scale;
    out->z += add->z * scale;
}

static inline void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length < 2.384185791015625e-07f)
        return;
    length = sqrtf(length);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static inline const u32 *Min(const u32 *a, const u32 *b)
{
    return *a < *b ? a : b;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void DrawSprite(Vec3 *pos, int texture, float size, u32 color, float angle)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);
    u32 view;

    if (angle < 0.0f)
        s = -s;
    for (view = 0; view < 2; view++) {
        if (D_001A55C4.views & (1 << view))
            func_08C048(func_08A358(view, 0), pos, texture, size, size, color, c, s, 0);
    }
}

void func_18B210(Trail *trail, Vec3 *head)
{
    int i;

    for (i = 0; i < 20; i++) {
        Vec3 pos;
        Vec3 axis;
        Vec3 offset;
        float width;
        int node;

        trail->spark[i].angle += -0.36f;
        trail->spark[i].size -= 0.024f;
        ClampMin(&trail->spark[i].size, 0.1f);
        Wrap(&trail->spark[i].angle, -3.1415927f, 3.1415927f);
        if (trail->spark[i].step >= 1.0f) {
            if (trail->spark[i].node != 0) {
                trail->spark[i].step -= 1.0f;
                trail->spark[i].node--;
            } else {
                func_18B9E8(&trail->spark[i], 0);
            }
        }
        node = trail->spark[i].node;
        width = GetWidth(trail, node) * 1.2f;
        if (node != 0) {
            LerpVec(&pos, &trail->node[node].pos, &trail->node[node - 1].pos, trail->spark[i].step);
            Sub(&axis, &trail->node[node].pos, &trail->node[node - 1].pos);
            Normalize(&axis);
            width = Lerp(width, GetWidth(trail, node - 1), trail->spark[i].step);
            trail->spark[i].step += D_002E6120[node - 1] * (0.20000002f * STEP);
        } else {
            pos.x = (head->x - trail->node[0].pos.x) * trail->spark[i].step + trail->node[0].pos.x;
            pos.y = (head->y - trail->node[0].pos.y) * trail->spark[i].step + trail->node[0].pos.y;
            pos.z = (head->z - trail->node[0].pos.z) * trail->spark[i].step + trail->node[0].pos.z;
            Sub(&axis, &trail->node[0].pos, head);
            Normalize(&axis);
            width = Lerp(width, 0.06f, trail->spark[i].step);
            trail->spark[i].step += (3.333334f * STEP);
        }
        func_103970(&offset.x, D_001CDF48, &axis.x, trail->spark[i].angle);
        AddScaled(&pos, &offset, width);
        D_001A55C4.views = 0xFFFFFFFF;
        DrawSprite(&pos, trail->spark[i].texture, trail->spark[i].size, trail->spark[i].color, trail->spark[i].angle);
        {
            u32 color = trail->spark[i].color;

            if (color >> 24 < 0x55) {
                u32 alpha = (color >> 24) + 0x25;
                u32 full = 0xFF;

                trail->spark[i].color = (color & 0xFFFFFF) | (*Min(&alpha, &full) << 24);
            }
        }
    }
}
