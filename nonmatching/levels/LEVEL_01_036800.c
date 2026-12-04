/* USA LEVEL_01.REL:0x036800, 760-byte body.
 * gnu-ee-trial-divpad / r5900-mfc1 links 760 bytes.
 * 99 differing words, first at +0xB8.
 * The adjacent projectile allocator exercises this route. Reopen on the
 * original transform/aggregate copy, allocator result and random-component
 * lifetimes.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float values[9];
} Basis;

typedef struct {
    char pad00[0x14];
    float angle_lo;
    float angle_hi;
    char pad1c[0x0c];
    unsigned char config[1];
} Settings;

typedef struct {
    char pad00[0xcc];
    Vec3 offset;
    char pad_d8[0x0c];
} Variant;

typedef struct {
    char pad00[0x1c];
    Settings *settings;
    Variant *variants;
} Owner;

typedef struct {
    Basis basis;
    Vec3 position;
    unsigned char motion[0x38];
    int state;
    float scale;
    float lifetime;
    float range;
    char pad78[4];
    unsigned int color;
    unsigned int variant;
} Projectile;

extern unsigned int *D_00206D90;
extern unsigned char D_00234BC0[];
extern Projectile *func_09FC18(int *count, Owner *owner, int requested);
extern void func_125FE0(float *out, float *matrix, float *in);
extern void func_121900(float *out, float first, float second);
extern void func_02E5D8(void *motion, void *global, void *config, Vec3 *size,
                        Vec3 *random, float vertical, float phase);
extern int rand(void);
extern float fabsf(float);
extern float cosf(float);
extern float sqrtf(float);

/* The two-step reduction is also used by the adjacent projectile allocator. */
static __inline__ float RandStep(float x)
{
    float q = (float)(int)(x * 7.826379260222893e-06f);
    return fabsf((x - q * 127773.0f) * 16807.0f - q * 2836.0f);
}

Vec3 *func_036800(Owner *owner, int variant, float *matrix, float *size,
                  unsigned int color, float scale)
{
    int allocated;
    Projectile *record = func_09FC18(&allocated, owner, 1);
    Settings *settings;
    Vec3 scaled;
    Vec3 dimensions;
    Vec3 direction;
    float angle_lo;
    float angle_hi;
    float seed;
    float next;
    float phase;
    float angle;
    float cosine;
    float sine;

    if (allocated == 0)
        return 0;

    settings = owner->settings;
    record->variant = (unsigned char)variant;
    record->lifetime = 180.0f;
    record->range = 1.0e30f;
    record->state = 0;
    record->scale = scale;
    scaled.x = scale * owner->variants[variant].offset.x;
    scaled.y = scale * owner->variants[variant].offset.y;
    scaled.z = scale * owner->variants[variant].offset.z;
    func_125FE0(&record->position.x, matrix, &scaled.x);
    record->basis = *(Basis *)matrix;

    if (color == 0)
        color = *D_00206D90 | 0xff000000;
    dimensions.x = size[3] * size[0];
    dimensions.y = size[3] * size[1];
    dimensions.z = size[3] * size[2];

    angle_lo = settings->angle_lo;
    angle_hi = settings->angle_hi;
    seed = (float)rand();
    next = RandStep(seed);
    phase = RandStep(next);
    func_121900(&direction.x, seed, next);
    phase *= 4.656612873077393e-10f;
    angle = angle_lo + (angle_hi - angle_lo) * phase;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;

    func_02E5D8(record->motion, D_00234BC0, settings->config, &dimensions,
                 &direction, sine, phase);
    record->color = color;
    return &record->position;
}
