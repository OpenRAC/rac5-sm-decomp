/* RAC5 role
 * Symbol: func_166AA0
 * Name: EmitConvergingSparks
 * Kind: descriptive
 * Subsystem: Dreamtime / Enemy effects
 * Confidence: medium
 * Behavior: Creates up to three particles in random directions around an
 *   object. Each one gets a start point 1.8 to 2.25 units away, a random delay
 *   below 0.3, two colors and a pointer to the center point in the state of
 *   the object. It stops when no particle is free.
 * Evidence: func_095938 returns a new particle and func_1665C0 becomes its
 *   update function; that function waits for the delay and then moves the
 *   particle with the stored rate. The point that func_1668E0 computes is not
 *   used here. What the effect looks like in the game is not established.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x167DD0
 */

/* LEVEL_07.REL:0x167DD0 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0xCC];
    Vec3 aim_CC;
} State;

typedef struct {
    char pad_00[0x58];
    State *state_58;
} Object;

typedef struct {
    Vec3 start_00;
    float progress_0C;
    Vec3 end_10;
    unsigned int from_1C;
    unsigned int to_20;
    float delay_24;
    float rate_28;
    Vec3 *anchor_2C;
    unsigned char glows_30;
    unsigned char start_follows_31;
} Path;

typedef struct Particle {
    void (*update_00)(struct Particle *particle);
    unsigned char field_04;
    unsigned char waiting_05;
    unsigned int color_08;
    Vec3 position_0C;
    float size_18;
    unsigned int color_1C;
    Vec3 tail_20;
    float size_2C;
    Path path_30;
} Particle;

typedef struct {
    unsigned short id;
    unsigned short field_02;
} Texture;

typedef struct {
    unsigned int value;
} Color;

extern Color D_0021B9E0;
extern Color D_0021B9E4;
extern Vec3 D_0022CB78;
extern Texture D_002AD6C0[];

extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);
extern void func_1665C0(Particle *particle);
extern void func_1668E0(Object *object, Vec3 *out);
extern void *func_095938(int priority, int blend, unsigned int texture, int kind, int unused);

static inline float Sqrt(float value)
{
    return sqrtf(value);
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return rand() * 4.656612873077392578125e-10f * range + low;
}

static inline void RandomDirection(Vec3 *out)
{
    float angle;
    float cosine;
    float sine;
    float radial;

    out->z = rand() * 9.31322574615478515625e-10f - 1.0f;
    angle = rand() * 2.925836239953128e-9f - 3.1415927f;
    cosine = cosf(angle);
    sine = Sqrt(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    radial = Sqrt(1.0f - out->z * out->z);
    out->x = cosine * radial;
    out->y = sine * radial;
}

static inline void Scale(Vec3 *out, const Vec3 *in, float amount)
{
    out->x = in->x * amount;
    out->y = in->y * amount;
    out->z = in->z * amount;
}

static inline void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Add(Vec3 *out, const Vec3 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

void func_166AA0(Object *object)
{
    State *state = object->state_58;
    Vec3 aim;
    Particle *particle;
    unsigned int i;
    float rate;

    rate = (0.04444444552063942f * STEP);
    func_1668E0(object, &aim);
    for (i = 0; i < 3; i++) {
        Path *path;
        float speed;
        unsigned int end_color;

        particle = func_095938(0, 1, D_002AD6C0[7].id, 0, 1);
        if (particle == 0)
            break;
        speed = RandomRange(2.0f, 2.5f);
        particle->waiting_05 = 1;
        particle->color_08 = D_0021B9E0.value;
        end_color = D_0021B9E0.value;
        particle->update_00 = func_1665C0;
        particle->size_18 = 0.1f;
        particle->color_1C = end_color;
        particle->size_2C = 0.1f;
        RandomDirection(&particle->tail_20);
        Scale(&particle->tail_20, &particle->tail_20, speed);
        Scale(&particle->position_0C, &particle->tail_20, 0.9f);
        path = &particle->path_30;
        path->progress_0C = 0.0f;
        path->rate_28 = rate;
        path->delay_24 = RandomRange(0.0f, 0.3f);
        Copy(&path->end_10, &particle->position_0C);
        Add(&path->start_00, &D_0022CB78);
        path->from_1C = D_0021B9E0.value;
        path->to_20 = D_0021B9E4.value;
        path->start_follows_31 = 1;
        path->anchor_2C = &state->aim_CC;
        path->glows_30 = 0;
    }
}
