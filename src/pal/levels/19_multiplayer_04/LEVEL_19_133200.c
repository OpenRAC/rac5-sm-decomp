/* RAC5 role
 * Symbol: func_133200
 * Name: ShowHitEffect
 * Kind: inferred
 * Subsystem: Effects / Particles
 * Confidence: medium
 * Behavior: Shows an effect between two objects. It takes the direction from
 *   the object to a point 0.5 above the target and emits ten sparks and four
 *   smoke particles from the object's position in the half space around that
 *   direction, with size and color from the preset chosen by the object's
 *   state. When the preset asks for it, one glowing flash is added at the same
 *   position with a random rotation, its own size, growth and color, and a
 *   fade rate made from its alpha.
 * Evidence: D_001D2780 is a table of 0x48-byte presets indexed by a word of
 *   the state. func_0D57C0 emits particles from a cone with a settings record
 *   and func_088678 returns free particle records of the emitter D_001BE704.
 *   rand, cosf and sqrtf give the random rotation. Which game event calls this
 *   is unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x134480
 */

/* LEVEL_19.REL:0x134480 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float size_min;
    float size_max;
    char pad_08[0x1C];
    unsigned int color;
} Settings;

typedef struct {
    Vec3 position;
    float distance_min;
    float distance_max;
    Vec3 axis;
    float cosine_min;
    Settings *settings;
} Cone;

typedef struct {
    char pad_00[0x28];
    float spark_size;
    unsigned int spark_color;
    float smoke_size;
    unsigned int smoke_color;
    unsigned int flash_color;
    float flash_size;
    float flash_growth;
    int has_flash;
} Preset;

typedef struct {
    char pad_00[0x1C];
    int preset;
} State;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x1C];
    State *state;
} Object;

typedef struct {
    Vec3 position;
    Vec3 velocity;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    unsigned int color;
    float field_44;
    float field_48;
    int field_4C;
} Flash;

extern int D_001BE700;
extern int D_001BE704;
extern Settings D_001BE738;
extern Settings D_001BE760;
extern Vec3 D_001CDF38;
extern const Preset D_001D2780[];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void func_0D57C0(int emitter, Cone *cone, int count, float age, float step);
extern Flash *func_088678(int *granted, int emitter, int count);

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

static __inline__ void Scale(Vec3 *out, const Vec3 *in, float k)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ float Length2(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void SetLength(Vec3 *out, const Vec3 *in, float length)
{
    Scale(out, in, length / Sqrt(Length2(in)));
}

static __inline__ void Normalize(Vec3 *out, const Vec3 *in)
{
    float length = Sqrt(Length2(in));

    Scale(out, in, 1.0f / length);
}

static __inline__ void StartFlash(Flash *flash, const Vec3 *position, const Vec3 *velocity, float size, float growth, unsigned int color)
{
    Copy(&flash->position, position);
    Copy(&flash->velocity, velocity);
    flash->field_18 = size;
    flash->field_20 = (5.0000997f / STEP);
    flash->field_24 = (2.5000498f / STEP);
    flash->field_3C = growth;
    flash->field_1C = 0.0f;
    flash->color = color;
    flash->field_44 = 0.0f;
    flash->field_48 = 0.0f;
    flash->field_4C = 0;
    flash->field_28 = (float)(flash->color >> 24) / flash->field_24;
}

static __inline__ float RandomRange(float low, float range)
{
    return (float)rand() * 4.656613e-10f * range + low;
}

static __inline__ void CosSin(float angle, float *c, float *s)
{
    float cosine = cosf(angle);
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f)
        sine = -sine;
    *s = sine;
    *c = cosine;
}

void func_133200(Object *object, Object *target)
{
    Cone cone;
    Vec3 delta;
    Vec3 velocity;
    Vec3 origin;
    int granted;
    State *state = object->state;
    Flash *flash;

    Sub(&delta, &target->position, &object->position);
    SetLength(&velocity, &delta, 0.1f);
    Copy(&origin, &object->position);
    delta.y += 0.5f;
    Normalize(&cone.axis, &delta);
    Copy(&cone.position, &origin);
    cone.distance_min = 0.2f;
    cone.distance_max = 1.0f;
    cone.cosine_min = 0.0f;
    D_001BE738.size_max = D_001D2780[state->preset].spark_size;
    D_001BE738.color = D_001D2780[state->preset].spark_color;
    cone.settings = &D_001BE738;
    func_0D57C0(D_001BE700, &cone, 10, 0.0f, 0.0f);
    cone.distance_min = 0.1f;
    cone.distance_max = 0.4f;
    cone.cosine_min = 0.0f;
    D_001BE760.size_max = D_001D2780[state->preset].smoke_size;
    D_001BE760.color = D_001D2780[state->preset].smoke_color;
    cone.settings = &D_001BE760;
    func_0D57C0(D_001BE700, &cone, 4, 0.0f, 0.0f);
    if (D_001D2780[state->preset].has_flash) {
        flash = func_088678(&granted, D_001BE704, 1);
        if (flash) {
            int preset = state->preset;
            float size = D_001D2780[preset].flash_size;
            float growth = D_001D2780[preset].flash_growth;

            StartFlash(flash, &origin, &D_001CDF38, size, growth, D_001D2780[preset].flash_color);
            CosSin(RandomRange(-3.1415927f, 6.2831855f), &flash->field_2C, &flash->field_30);
            CosSin((0.10000001f * STEP), &flash->field_38, &flash->field_34);
        }
    }
}
