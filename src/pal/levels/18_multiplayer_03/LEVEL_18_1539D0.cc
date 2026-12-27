/* RAC5 role
 * Symbol: func_1539D0
 * Name: DrawTorchFlame
 * Kind: descriptive
 * Subsystem: Effects / Flames
 * Confidence: medium
 * Behavior: Draws one flame as two four-row strips that face the camera: a
 *   dim wide strip slightly behind the flame and a coloured strip in front
 *   whose texture scrolls with the strength value. While the strength is below
 *   0.8 it also starts a small drifting spark and a rising smoke puff at
 *   random.
 * Evidence: The camera matrix of the current view (D_0019C320) gives the
 *   strip width direction, each strip takes eight vertices from the per-view
 *   arena (D_002544D0, D_002544D8) and is queued with func_088E38, the colours
 *   come from func_0FFBB0, and func_0D3268 receives the start point, velocity,
 *   size and life of both particles. Flame and particle meaning are inferred
 *   from this use.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x154CD0
 */

/* LEVEL_18.REL:0x154CD0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0xC];
    float strength;
    float height;
} Flame;

typedef struct {
    Matrix matrix;
    char pad_40[0x18];
    Flame *flame;
} Object;

typedef struct {
    float u;
    float v;
    float q;
    int pad_0C;
    float red;
    float green;
    float blue;
    float alpha;
    float x;
    float y;
    float z;
    float w;
} Vertex;

extern "C" {
extern int D_0019C320;
extern int D_001C6C28[];
extern int D_001C6C50[];
extern int D_002544D0[2];
extern int D_002544D8[2];
extern int D_002544F0[2];
extern int D_002544F8[2];
extern int D_00254500[2];

extern int rand(void);
extern int func_0897F0(int view, int second);
extern int func_088E38(int data, unsigned int count, int key, int blend, int texture, const void *material, unsigned int channel);
extern int func_106CB8(unsigned int kind, int count);
extern unsigned int func_0FFBB0(unsigned int a, unsigned int b, float t);
extern void func_0D3268(int blend, void *start, void *end, float size, float growth, float frames_a, float frames_b,
                        float turn, float spin, unsigned int color, float alpha, int mode, int texture, float rate,
                        int unread, int alternate, int kind, int tint);
void func_1539D0(Object *object);
}

static inline void Copy(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Add3(Vec4 *out, const Vec4 *a, const Vec4 *b, const Vec4 *c)
{
    out->x = a->x + b->x + c->x;
    out->y = a->y + b->y + c->y;
    out->z = a->z + b->z + c->z;
}

static inline void Offset(Vec4 *out, float x, float y, float z, const Vec4 *base)
{
    out->x = x + base->x;
    out->y = y + base->y;
    out->z = z + base->z;
}

static inline void Set(Vec4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline void Subtract(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Scale(Vec4 *out, const Vec4 *in, float k)
{
    out->x = in->x * k;
    out->y = in->y * k;
    out->z = in->z * k;
}

static inline void Emit(Vec4 *position, Vec4 *velocity, float size, float growth, float frames, float rate, float turn,
                        float spin, float alpha, int texture)
{
    func_0D3268(0, position, velocity, size, growth, frames, rate, turn, spin, 0xFFFFFFFF, alpha, 1, texture, 0.0f, 0, 1, 0,
                1 << D_0019C320);
}

static inline void Launch(Vec4 *out, float speed, const Vec4 *direction)
{
    out->x = speed * direction->x;
    out->y = speed * direction->y;
    out->z = speed * direction->z;
}

static inline int RandomInt(int low, int span)
{
    return rand() % span + low;
}

static inline float RandomScaled(float span)
{
    return (float)rand() * 4.656612873077393e-10f * span;
}

static inline float StepOf(float total, float count)
{
    return total / count;
}

static inline float RandomRange(float low, float high)
{
    float span = high - low;

    return (float)rand() * 4.656612873077393e-10f * span + low;
}

static inline float Blend(float low, float high, float t)
{
    float span = high - low;

    span *= t;
    return span + low;
}

static inline float Positive(float value)
{
    if (value < 0.0f)
        value = 0.0f;
    return value;
}

static inline bool Chance(float limit)
{
    return (float)rand() * 4.6566123179658803e-10f <= limit;
}

static inline Vertex *Allocate(int count, int key)
{
    int format = key >> 2 & 0xF;
    int mask = D_001C6C50[format] - 1;
    int channel = D_0019C320;
    int old = D_002544D0[channel];
    int start = (old + mask) & ~mask;
    int space = D_002544D8[channel] - (start - old);
    int size = count * D_001C6C28[format];

    if (space < size)
        return 0;
    D_002544F0[channel] = 0;
    D_002544F8[channel] = 0;
    D_00254500[channel] = -1;
    D_002544D8[channel] = space - size;
    D_002544D0[channel] = start + size;
    if (!func_088E38(start, count, key, 0, 0, 0, channel))
        return 0;
    return (Vertex *)start;
}

static inline float ChannelLevel(unsigned int channel)
{
    return (float)channel * 0.5f;
}

static inline void SetColor(Vertex *vertex, unsigned int color)
{
    vertex->red = ChannelLevel(color & 0xFF);
    vertex->green = ChannelLevel((color & 0xFF00) >> 8);
    vertex->blue = ChannelLevel((color & 0xFF0000) >> 16);
    vertex->alpha = ChannelLevel((color & 0xFF000000) >> 24);
}

static inline void SetVertex(Vertex *vertex, float u, float v, unsigned int color, const Vec4 *position)
{
    vertex->u = u;
    vertex->v = v;
    vertex->q = 1.0f;
    SetColor(vertex, color);
    vertex->x = position->x;
    vertex->y = position->y;
    vertex->z = position->z;
    vertex->w = 1.0f;
}

#define WRITE_VERTEX(vertex, u, v, color, position) \
    do { /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 16 bytes shorter */ \
        SetVertex(vertex, u, v, color, position); \
    } while (0)

void func_1539D0(Object *object)
{
    Matrix *camera = (Matrix *)(func_0897F0(D_0019C320, 0) + 0x40);
    Vec4 position;
    Vec4 near[4];
    Vec4 right;
    Vec4 view;
    Vec4 far[4];
    Vec4 shift;
    Vec4 left;
    Vec4 other;
    Vec4 inner;
    Flame *flame;
    Vertex *vertex;
    float strength;
    float bottom;
    float near_step;
    float far_step;
    float flicker;
    int key;
    float base_x;
    float base_y;
    float base_z;
    float top_x;
    float top_y;
    float top_z;
    float fade;

    if (camera == 0)
        return;

    Copy(&position, &object->matrix.position);
    flame = object->flame;
    position.y += 0.2f;
    strength = flame->strength;
    fade = strength > 0.5f ? 1.0f - strength : strength; /* the comparison is made, but fade gets another value before it is read */
    near_step = StepOf(flame->height * 4.0f, 3.0f);
    bottom = object->matrix.position.y + 0.2f;
    flicker = 1.0f - RandomScaled(0.1f);
    Copy(&right, &camera->right);
    right.y = 0.0f;
    base_x = right.x * 0.4f;
    base_y = right.y * 0.4f;
    base_z = right.z * 0.4f;
    top_x = right.x * 0.0f;
    top_y = right.y * 0.0f;
    top_z = right.z * 0.0f;
    Offset(&near[0], base_x, base_y, base_z, &position);
    Offset(&near[1], -base_x, -base_y, -base_z, &position);
    Offset(&near[2], top_x, top_y, top_z, &position);
    Offset(&near[3], -top_x, -top_y, -top_z, &position);
    near[2].y += 4.0f;
    near[3].y += 4.0f;
    Set(&far[0], base_x, base_y, base_z);
    Set(&far[2], top_x, top_y, top_z);
    Set(&far[1], -base_x, -base_y, -base_z);
    Set(&far[3], -top_x, -top_y, -top_z);
    Subtract(&view, &position, &camera->position);
    view.y = 0.0f;
    Scale(&shift, &view, 0.02f);
    Add3(&far[0], &far[0], &shift, &position);
    Add3(&far[1], &far[1], &shift, &position);
    Add3(&far[2], &far[2], &shift, &position);
    Add3(&far[3], &far[3], &shift, &position);
    far_step = StepOf(flame->height * 4.0f * flicker, 3.0f);
    near_step *= flicker;
    key = func_106CB8(0x2CF1ECD1, 9) << 16 | 0x50006161;
    vertex = Allocate(8, key);
    if (vertex != 0) {
        float t = 0.0f;
        float t_step = 1.0f / 3.0f;
        float v_step = t_step;
        float v;
        float y;
        float i;

        if (flame->height != 0.0f && flicker != 0.0f)
            v_step = t_step / (flame->height * flicker);
        v = 0.0f;
        y = bottom;
        for (i = 0.0f; i <= 3.0f; i += 1.0f, v += v_step, y += far_step, t += t_step) {
            float blend = t * t;
            float rest = 1.0f - blend;
            unsigned int color;

            left.x = far[0].x * rest + far[2].x * blend;
            left.y = y;
            left.z = far[0].z * rest + far[2].z * blend;
            other.x = far[1].x * rest + far[3].x * blend;
            other.y = y;
            other.z = far[1].z * rest + far[3].z * blend;
            color = 0x20FFFFFF;
            if (i == 3.0f)
                color = 0x00FFFFFF;
            WRITE_VERTEX(vertex, 0.0f, v, color, &left);
            vertex++;
            WRITE_VERTEX(vertex, 1.0f, v, color, &other);
            vertex++;
        }
    }
    key = func_106CB8(0xE41BC876, 9) << 16 | 0x50006461;
    vertex = Allocate(8, key);
    if (vertex != 0) {
        float y = bottom;
        float t = 0.0f;
        float v = strength * -8.0f;
        float t_step = 1.0f / 3.0f;
        float v_step = 2.0f / 3.0f;
        float i;

        for (i = 0.0f; i <= 3.0f; i += 1.0f, v += v_step, y += near_step, t += t_step) {
            float blend = t * t;
            float rest = 1.0f - blend;
            unsigned int color;

            left.x = near[0].x * rest + near[2].x * blend;
            left.y = y;
            left.z = near[0].z * rest + near[2].z * blend;
            inner.x = near[1].x * rest + near[3].x * blend;
            inner.y = y;
            inner.z = near[1].z * rest + near[3].z * blend;
            color = func_0FFBB0(0xFFFFFFFF, 0xFF, t);
            WRITE_VERTEX(vertex, 0.0f, v, color, &left);
            vertex++;
            WRITE_VERTEX(vertex, 1.0f, v, color, &inner);
            vertex++;
        }
    }
    if (strength < 0.8f) {
        if (Chance(0.5f)) {
            float size;
            unsigned int life;

            Launch(&left, Blend(0.08f, 0.28f, 1.0f - Positive(strength - 0.03f)), &object->matrix.up);
            left.x += RandomRange(-(0.0133333346f * STEP), (0.0133333346f * STEP));
            left.z += RandomRange(-(0.0133333346f * STEP), (0.0133333346f * STEP));
            size = RandomRange(0.04f, 0.06f);
            life = RandomInt(25, 4);
            Copy(&other, &object->matrix.position);
            other.x += RandomRange(-0.2f, 0.2f);
            other.y += RandomRange(-0.2f, 0.2f);
            Emit(&other, &left, size, (0.010000000707805157f * STEP * STEP), (float)life, 20.0f, -0.1f, 0.0f, 1.0f, 0x53);
        }
    }
    if (strength < 0.8f) {
        if (Chance(1.0f)) {
            float size;
            unsigned int life;

            fade = strength - 0.3f;
            if (fade < 0.0f)
                fade = 0.0f;
            fade = 1.0f - fade;
            Launch(&left, (fade * 0.0800000131f + (0.3f * STEP)) * fade, &object->matrix.up);
            size = RandomRange(0.2f, 0.25f) * fade;
            life = RandomInt(8, 2);
            Copy(&other, &object->matrix.position);
            Emit(&other, &left, size, 0.0f, (float)life, 8.0f, 0.0f, 0.002f, 0.9f, 0x17);
        }
    }
}
