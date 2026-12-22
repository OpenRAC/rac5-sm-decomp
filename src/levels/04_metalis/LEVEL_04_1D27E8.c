/* RAC5 role
 * Symbol: func_1D27E8
 * Name: TorsoAShot::activate
 * Kind: recovered
 * Subsystem: Enemies / Torso A shot
 * Confidence: high
 * Behavior: Clears the effect record of the shot and creates a short white
 *   beam centred on the shot, then five flares spaced 0.2 of the direction
 *   vector apart with a random rotation stored as sine and cosine, and last a
 *   second beam that reaches 0.7 of the direction back from the front point.
 *   If any effect cannot be created it calls func_1D2C68 and returns 0. On
 *   success it clears the timers and returns 1.
 * Evidence: The class method table names this body TorsoAShot::activate.
 *   func_096CC0 and func_096A80 return effect records that are filled with
 *   colors, positions and sizes, the textures come from D_002B25C0, and
 *   func_1D2C68 is called on every failure path. The meaning of the cleared
 *   words of the shot record is unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1D27E8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1D27E8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned char pad_00[0x1C];
    unsigned short beam;
    unsigned char pad_1E[0x1A];
    unsigned short flare;
} Textures;

typedef struct {
    unsigned int color;
    Vec3 position;
    float width;
} BeamPoint;

typedef struct {
    int flags;
    int field_04;
    BeamPoint points[2];
} Beam;

typedef struct {
    int flags;
    int field_04;
    unsigned int color;
    Vec3 position;
    float size;
    float sine;
    float cosine;
} Flare;

typedef struct {
    Beam *core;
    Beam *trail;
    Flare *flares[5];
} Effects;

typedef struct {
    int field_00;
    int field_04;
    int pad_08[2];
    int field_10;
} Shot;

typedef struct {
    unsigned char pad_00[0x20];
    Vec3 direction;
    int pad_2C;
    Vec3 position;
    unsigned char pad_3C[0x18];
    Shot *shot;
    Effects *effects;
    unsigned char pad_5C[0x14];
    int timer;
} Actor;

extern Textures D_002B25C0;

extern float cosf(float x);
extern float sqrtf(float x);
extern void *memset(void *p, int value, unsigned int size);
extern int rand(void);
extern Beam *func_096CC0(int kind, int layer, int texture, int count, int flags);
extern Flare *func_096A80(int kind, int layer, int texture, int count, int flags);
extern void func_1D2C68(Actor *actor);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Copy(Vec3 *out, const Vec3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static inline void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static inline void Accumulate(Vec3 *out, const Vec3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static inline void Scale(Vec3 *out, const Vec3 *a, float s)
{
    out->x = a->x * s;
    out->y = a->y * s;
    out->z = a->z * s;
}

static inline void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static inline float RandomTo(float size)
{
    return (float)rand() * 4.656613e-10f * size;
}

static inline float RandomRange(float low, float high)
{
    return RandomTo(high - low) + low;
}

static inline float SineOf(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    return angle < 0.0f ? -sine : sine;
}

static inline void InitBeam(Beam *beam, unsigned int color, float width)
{
    beam->flags = 0;
    beam->points[1].color = color;
    beam->points[0].color = color;
    beam->points[0].width = width;
    beam->points[1].width = width;
}

int func_1D27E8(Actor *actor)
{
    Effects *effects = actor->effects;
    Shot *shot = actor->shot;
    Beam *beam;
    Vec3 position;
    Vec3 step;
    Vec3 half;
    unsigned int i;

    memset(effects, 0, sizeof(Effects));
    beam = effects->core = func_096CC0(3, 1, D_002B25C0.beam, 1, 0);
    if (beam == 0)
        goto fail;
    InitBeam(beam, 0xFFFFFFFF, 0.05f);
    Scale(&position, &actor->direction, 0.5f);
    Add(&beam->points[0].position, &actor->position, &position);
    AddScaled(&beam->points[1].position, &actor->position, &position, -1.0f);
    Scale(&position, &actor->direction, -0.5f);
    Add(&position, &actor->position, &position);
    Scale(&step, &actor->direction, 0.2f);
    for (i = 0; i < 5; i++) {
        Flare *flare = func_096A80(0, 1, D_002B25C0.flare, 1, 0);
        float angle;
        float cosine;

        effects->flares[i] = flare;
        if (flare != 0) {
            flare->flags = 0;
            flare->size = 0.4f;
            flare->color = 0x55FF0000;
            angle = RandomRange(-3.1415927f, 3.1415927f);
            cosine = cosf(angle);
            flare->sine = SineOf(angle, cosine);
            flare->cosine = cosine;
            Copy(&flare->position, &position);
            Accumulate(&position, &step);
        } else {
            func_1D2C68(actor);
            return 0;
        }
    }
    effects->trail = func_096CC0(3, 1, D_002B25C0.beam, 1, 0);
    beam = effects->trail;
    if (beam == 0) {
    fail:
        func_1D2C68(actor);
        return 0;
    }
    InitBeam(beam, 0xFFFFFFFF, 0.2f);
    Scale(&half, &actor->direction, 0.5f);
    Add(&beam->points[0].position, &actor->position, &half);
    AddScaled(&beam->points[1].position, &beam->points[0].position, &actor->direction, -0.7f);
    shot->field_10 = 0;
    actor->timer = 0;
    shot->field_04 = 0;
    return 1;
}
