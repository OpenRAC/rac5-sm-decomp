/* RAC5 role
 * Symbol: func_1DC258
 * Name: SpawnFollowingSparks
 * Kind: descriptive
 * Subsystem: Particles / Sparks
 * Confidence: high
 * Behavior: Draws one flash sprite at the given point in the enabled view
 *   and creates up to three spark lines. Each line gets a random grey end
 *   color, starts at a small random offset from the point, ends 0.7 to 2.0
 *   units away in a random direction, lives for 10 updates and remembers the
 *   point and the owner, so that it follows them. Stops early when no particle
 *   is free.
 * Evidence: func_095938 is the accepted particle allocator and func_1DC7B8
 *   is stored as the update function; it moves the line with the stored point
 *   until the timer ends. func_09C7A0 draws the sprite in the context returned
 *   by func_09B308. The object that passes itself as owner is not identified.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1DC258; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1DC258 */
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

typedef struct RenderContext RenderContext;

typedef struct {
    char pad_00[0x90];
    unsigned int texture_90;
    char pad_94[0x30];
    unsigned short texture_C4;
} Textures;

typedef struct {
    int timer;
    Vec3 line;
    Vec3 *center;
    Vec3 offset;
    void *owner;
    unsigned char spin;
} SparkState;

typedef struct Spark {
    void (*update)(struct Spark *spark);
    char pad_04[4];
    unsigned int start_color;
    Vec3 start;
    float start_width;
    unsigned int end_color;
    Vec3 end;
    float end_width;
    SparkState state;
} Spark;

extern Textures D_002AD6C0;
extern unsigned int D_0020A774;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern RenderContext *func_09B308(unsigned int slot, int alternate);
extern void func_09C7A0(RenderContext *context, const float *position, unsigned int texture, float width, float height, unsigned int color, int depth_offset);
extern void *func_095938(int priority, int blend, unsigned int texture, int kind, int unused);
extern void func_1DC7B8(Spark *spark);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float Random(void)
{
    return (float)rand() * 4.656613e-10f;
}

static inline float RandomRange(float low, float range)
{
    return Random() * range + low;
}

static inline int RandomInt(int low, int count)
{
    return rand() % count + low;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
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

static inline void RandomDirection(Vec3 *v)
{
    float angle;
    float c;
    float s;
    float r;

    v->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = Sqrt(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    r = Sqrt(1.0f - v->z * v->z);
    v->x = c * r;
    v->y = s * r;
}

static inline void DrawSprite(const Vec4 *position, unsigned int texture, float width, float height, unsigned int color)
{
    unsigned int i;

    for (i = 0; i < 1; i++) {
        if (D_0020A774 & (1 << i))
            func_09C7A0(func_09B308(i, 0), &position->x, texture, width, height, color, 0);
    }
}

void func_1DC258(void *owner, Vec3 *center)
{
    Vec4 position = { 0.0f, 0.0f, 0.0f, 1.0f };
    Vec4 end = { 0.0f, 0.0f, 0.0f, 1.0f };
    unsigned int texture;
    unsigned int i;

    Copy((Vec3 *)&position, center);
    texture = (D_002AD6C0.texture_90 << 16) | 0x580074C4;
    D_0020A774 = 0xFFFFFFFF;
    DrawSprite(&position, texture, 1.0f, 1.0f, 0xFFFF5500);
    for (i = 0; i < 3; i++) {
        Spark *spark;
        SparkState *state;
        unsigned char gray;

        RandomDirection((Vec3 *)&end);
        AddScaled((Vec3 *)&end, (Vec3 *)&position, (Vec3 *)&end, RandomRange(0.7f, 1.3f));
        spark = func_095938(0, 1, D_002AD6C0.texture_C4, 0, 1);
        if (spark == 0)
            return;
        state = &spark->state;
        spark->start_color = 0xFF000000;
        gray = RandomInt(0, 255);
        spark->end_color = gray + (gray << 8) + (gray << 16);
        spark->start_width = 0.1f;
        spark->end_width = 0.1f;
        spark->update = func_1DC7B8;
        Copy(&spark->start, (Vec3 *)&position);
        Copy(&spark->end, (Vec3 *)&end);
        state->timer = 10;
        state->owner = owner;
        state->center = center;
        RandomDirection(&state->offset);
        Scale(&state->offset, RandomRange(0.0f, 0.4f));
        Add(&spark->start, &spark->start, &state->offset);
        Sub(&state->line, (Vec3 *)&end, (Vec3 *)&position);
        state->spin = RandomInt(0xEA, 14);
    }
}
