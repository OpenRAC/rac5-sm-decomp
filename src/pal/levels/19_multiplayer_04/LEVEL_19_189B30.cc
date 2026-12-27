/* RAC5 role
 * Symbol: func_189B30
 * Name: UpdateAndDrawExhaustTrail
 * Kind: descriptive
 * Subsystem: Effects / Trails
 * Confidence: high
 * Behavior: Updates an exhaust trail and draws it. It moves the seven nodes
 *   and the twenty sparks, then builds a tube around the nodes: rings of
 *   thirteen points are joined into seven strips of 26 vertices whose radius
 *   pulses with the phase of each node and whose texture scrolls. On the first
 *   six nodes it also draws a turned sprite. The finished 182 vertices are
 *   reserved for the first view and copied to the second one when that view
 *   has room.
 * Evidence: func_18AC80 is the accepted chain update and func_18B210 the
 *   accepted spark update of the same record, which the function at 0x189958
 *   sets up. func_0899A0 opens a primitive in the vertex pool of a view. The
 *   pulse curve is the one func_18B210 uses for the sparks. Which object
 *   leaves the trail is not known.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x18AF40
 */

/* LEVEL_19.REL:0x18AF40 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef unsigned int u32;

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
    char pad00[0x10];
    Vec3 direction;
} Source;

typedef struct {
    Source *source;
} Work;

typedef struct {
    char pad00[0x58];
    Work *work;
} Owner;

typedef struct {
    Owner *owner;
    float scroll_u;
    float scroll_v;
    Node node[7];
    Spark spark[20];
} Trail;

extern "C" {
extern float D_001CDF48[];
extern struct { u32 views; } D_001A55C4;
extern u32 D_001BF89C;
extern u32 D_001BF8A0;
extern int D_001C68A8[];
extern int D_001C68D0[];
extern int D_002542D0[];
extern int D_002542D8[];
extern int D_002542F0[];
extern int D_002542F8[];
extern int D_00254300[];

extern float cosf(float x);
extern float sqrtf(float x);
extern void *memcpy(void *out, const void *in, unsigned int size);
extern int func_0899A0(int data, unsigned int count, int key, int blend, int texture, const void *material, unsigned int channel);
extern void func_08CD28(Vec3 *pos, Vec3 *direction, int texture, u32 color, float width, float height, float s, float c);
extern void func_18AC80(Trail *trail, const Vec3 *head, void *target);
extern void func_18B210(Trail *trail, Vec3 *head);
extern unsigned int func_197EE0(float x);

/* Reserves vertices in the pool of one view and opens a primitive for them. */
static __inline__ Vertex *Reserve(int count, int state, unsigned int view)
{
    int cursor = D_002542D0[view];
    int mask = D_001C68D0[(state >> 2) & 0xF] - 1;
    int start = (cursor + mask) & ~mask;
    int left = D_002542D8[view] - (start - cursor);
    int size = count * D_001C68A8[(state >> 2) & 0xF];

    if (left < size)
        return 0;
    D_002542F0[view] = 0;
    D_002542F8[view] = 0;
    D_00254300[view] = -1;
    D_002542D8[view] = left - size;
    D_002542D0[view] = start + size;
    if (!func_0899A0(start, count, state, 0, 0, 0, view))
        return 0;
    return (Vertex *)start;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, const Vec3 *add, float scale)
{
    out->x += add->x * scale;
    out->y += add->y * scale;
    out->z += add->z * scale;
}

static __inline__ void MulAdd(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    float x = a->y * b->z - a->z * b->y;
    float y = a->z * b->x - a->x * b->z;
    float z = a->x * b->y - a->y * b->x;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (length < 2.384185791015625e-07f)
        return;
    scale = 1.0f / Sqrt(length);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ float Wrap(float *value, const float &low, const float &high)
{
    float v = *value;

    if (v < low) {
        *value = high - (low - v);
        v = *value;
    } else if (v > high) {
        *value = v - high + low;
        v = *value;
    }
    return v;
}

static __inline__ float Curve(float t, float d, float a, float b, float c)
{
    return t * t * a * t + t * t * b + t * c + d;
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

static __inline__ void SetColor(Vertex *v, unsigned int color)
{
    v->r = (float)(color & 0xFF) * 0.5f;
    v->g = (float)((color & 0xFF00) >> 8) * 0.5f;
    v->b = (float)((color & 0xFF0000) >> 16) * 0.5f;
    v->a = (float)((color & 0xFF000000) >> 24) * 0.5f;
}

#define SET_VERTEX(vertex, uv, color, position) \
    do { \
        Vertex *v = (vertex); \
\
        v->s = (float)((uv) & 0xFFFF) * 3.0517578125e-05f; \
        v->t = (float)(((uv) >> 16) & 0xFFFF) * 3.0517578125e-05f; \
        v->q = 1.0f; \
        SetColor(v, color); \
        v->x = (position).x; \
        v->y = (position).y; \
        v->z = (position).z; \
        v->w = 1.0f; \
    } while (0)

static __inline__ void DrawNode(Vec3 *pos, Vec3 *direction, int texture, u32 color, float width, float angle)
{
    float s;
    float c;

    SinCos(angle, &s, &c);
    func_08CD28(pos, direction, texture, color, width, width, s, c);
}

void func_189B30(Trail *trail, Vec3 *head, void *target)
{
    Source *source = trail->owner->work->source;
    int count = 182; /* seven rows of 26 */
    int row = 26;
    Vertex *first;
    Vertex *cursor;

    func_18AC80(trail, head, target);
    func_18B210(trail, head);
    cursor = Reserve(count, D_001BF89C, 0);
    first = cursor;
    if (cursor != 0) {
        Vec3 ring[13];
        float cosines[13];
        float sines[13];
        Vec3 along;
        Vec3 up;
        Vec3 side;
        Vec3 across;
        Vec3 previous;
        float step = 0.5235988f;
        float angle = -3.1415927f;

        Sub(&along, &trail->node[0].pos, head);
        Normalize(&along);
        Copy(&up, &source->direction);
        Cross(&side, &up, &along);
        Normalize(&side);
        Cross(&across, &along, &side);
        Copy(&previous, head);

        u32 i;

        for (i = 0; i < 13; i++) {
            SinCos(angle, &sines[i], &cosines[i]);
            angle += step;
            MulAdd(&ring[i], &previous, &side, cosines[i] * 0.06f);
            AddScaled(&ring[i], &across, sines[i] * 0.06f);
        }
        for (i = 0; i < 7; i++) {
            Vec3 centre;
            float width = trail->node[i].width;
            float phase = trail->node[i].phase;

            if (phase < 0.5f)
                phase = phase + phase;
            else
                phase = 1.0f - ((phase - 0.5f) + (phase - 0.5f));
            width += width * Curve(phase, 0.0f, -2.0f, 3.0f, 0.0f) * 0.35f;

            trail->node[i].phase += (0.050000004f * STEP);
            Wrap(&trail->node[i].phase, 0.0f, 1.0f);
            Copy(&centre, &trail->node[i].pos);
            for (u32 j = 0; j < 13; j++) {
                Vec3 point;
                u32 u;
                float v;
                u32 near_texture;
                u32 far_texture;
                u32 near_color;
                u32 far_color;

                MulAdd(&point, &centre, &side, cosines[j] * width);
                AddScaled(&point, &across, sines[j] * width);
                u = (int)((float)(j << 15) / 12.0f + trail->scroll_u * 32768.0f);
                v = trail->scroll_v * 32768.0f;
                near_texture = u | (func_197EE0(v + 32768.0f) << 16);
                far_texture = u | (func_197EE0(v + 0.0f) << 16);
                far_color = trail->node[i].color;
                near_color = far_color;
                if (i >= 3)
                    far_color = trail->node[i - 1].color;
                SET_VERTEX(&cursor[j * 2], near_texture, near_color, ring[j]);
                SET_VERTEX(&cursor[j * 2 + 1], far_texture, far_color, point);
                Copy(&ring[j], &point);
            }
            trail->scroll_u += (0.10000001f * STEP);
            Wrap(&trail->scroll_u, 0.0f, 1.0f);
            Copy(&previous, &centre);
            if (i < 6) {
                float turn;
                u32 alpha;

                width *= 1.3f;
                turn = -trail->scroll_u * 6.2831855f + (float)i * 0.7853982f;
                Wrap(&turn, -3.1415927f, 3.1415927f);
                alpha = (int)((float)((trail->node[i].color >> 24) & 0xFF) * 0.4f);
                D_001A55C4.views = 0xFFFFFFFF;
                DrawNode(&trail->node[i].pos, &along, D_001BF8A0, 0xFFFFFF | (alpha << 24), width, turn);
                Sub(&along, &trail->node[i + 1].pos, &trail->node[i].pos);
                Normalize(&along);
                Cross(&side, (Vec3 *)D_001CDF48, &along);
                Normalize(&side);
                Cross(&across, &along, &side);
            }
            cursor += row;
        }
        trail->scroll_u += -0.048f;
        Wrap(&trail->scroll_u, 0.0f, 1.0f);
        trail->scroll_v += -(0.20000002f * STEP);
        Wrap(&trail->scroll_v, 0.0f, 1.0f);
    }
    if (first != 0) {
        cursor = Reserve(count, D_001BF89C, 1);
        if (cursor != 0)
            memcpy(cursor, first, count * sizeof(Vertex));
    }
}
}
