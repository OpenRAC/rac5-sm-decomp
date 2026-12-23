/* RAC5 role
 * Symbol: func_188E70
 * Name: ThrowSparkLines
 * Kind: descriptive
 * Subsystem: Effects / Sparks
 * Confidence: medium
 * Behavior: Draws a small glow at a point in both render views and then
 *   creates three line segments that start at the point and end 0.7 to 2 units
 *   away in random directions. Every segment gets a grey end color of random
 *   brightness, a life of 10 steps, a small random velocity and the owner
 *   object. It stops early when no segment can be created.
 * Evidence: func_084650 returns the zeroed segment record, func_0897F0 gives
 *   the render context of a view and func_08AC48 draws at the position with
 *   the first texture of D_0024E5C0. The callback func_1893D0 counts the life
 *   down and moves the start by the velocity relative to the point. Which
 *   weapon or enemy uses the effect is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x188E70; one complete USA placement
 */

/* LEVEL_18.REL:0x188E70 */
typedef struct Object Object;
typedef struct Segment Segment;

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x90];
    int glow;
    char pad_94[0x30];
    unsigned short line;
} Textures;

typedef struct {
    int life;
    Vec3 delta;
    const Vec3 *origin;
    Vec3 velocity;
    Object *owner;
    unsigned char step;
} SegmentData;

struct Segment {
    void (*update)(Segment *segment);
    int pad_04;
    unsigned int start_color;
    Vec3 start;
    float start_width;
    unsigned int end_color;
    Vec3 end;
    float end_width;
    SegmentData data;
};

extern unsigned int D_001A58C4;
extern Textures D_0024E5C0;

extern void *memset(void *p, int value, unsigned int size);
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void *func_084650(int a, int b, unsigned int c, int kind, int unused);
extern int func_0897F0(int view, int layer);
extern void func_08AC48(int context, const Vec4 *position, unsigned int texture, float width, float height, unsigned int color, int flags);
extern void func_1893D0(Segment *segment);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656613e-10f * range + low;
}

static inline int RandomIndex(int count)
{
    return rand() % count;
}

static inline int RandomInt(int low, int high)
{
    return RandomIndex(high - low) + low;
}

static inline void RandomDirection(Vec3 *v)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    v->z = rand() * 9.313226e-10f - 1.0f;
    angle = rand() * 2.9258362e-09f - 3.1415927f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radius = Sqrt(1.0f - v->z * v->z);
    v->x = cosine * radius;
    v->y = sine * radius;
}

static inline void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static inline void Scale(Vec3 *v, float k)
{
    v->x *= k;
    v->y *= k;
    v->z *= k;
}

static inline void Clear(Vec4 *v)
{
    memset(v, 0, sizeof(*v));
}

static inline void DrawGlow(const Vec4 *position, unsigned int texture, unsigned int color)
{
    unsigned int i;

    D_001A58C4 = 0xFFFFFFFF;
    for (i = 0; i < 2; i++) {
        if (D_001A58C4 & (1 << i))
            func_08AC48(func_0897F0(i, 0), position, texture, 1.0f, 1.0f, color, 0);
    }
}

void func_188E70(Object *object, const Vec3 *origin)
{
    Vec4 start;
    Vec4 end;
    unsigned int i;

    Clear(&start);
    start.w = 1.0f;
    Clear(&end);
    end.w = 1.0f;
    Copy((Vec3 *)&start, origin);
    DrawGlow(&start, (D_0024E5C0.glow << 16) | 0x580074C4, 0xFFFF5500);
    for (i = 0; i < 3; i++) {
        Segment *segment;
        SegmentData *data;
        unsigned char shade;

        RandomDirection((Vec3 *)&end);
        AddScaled((Vec3 *)&end, (Vec3 *)&start, (Vec3 *)&end, RandomRange(0.7f, 2.0f));
        segment = func_084650(0, 1, D_0024E5C0.line, 0, 1);
        if (segment == 0)
            return;
        data = &segment->data;
        segment->start_color = 0xFF000000;
        shade = RandomInt(0, 255);
        segment->end_color = shade + (shade << 8) + (shade << 16);
        segment->update = func_1893D0;
        segment->start_width = 0.1f;
        segment->end_width = 0.1f;
        Copy(&segment->start, (Vec3 *)&start);
        Copy(&segment->end, (Vec3 *)&end);
        data->life = 10;
        data->owner = object;
        data->origin = origin;
        RandomDirection(&data->velocity);
        Scale(&data->velocity, RandomRange(0.0f, 0.4f));
        Add(&segment->start, &segment->start, &data->velocity);
        Subtract(&data->delta, (Vec3 *)&end, (Vec3 *)&start);
        data->step = RandomInt(234, 248);
    }
}
