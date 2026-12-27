/* RAC5 role
 * Symbol: func_18D248
 * Name: InitGadgetEffect
 * Kind: inferred
 * Subsystem: Effects / Spawning
 * Confidence: medium
 * Behavior: Fills the data of a newly made effect from the owner of its
 *   source: origin, source, owner, speed, a size of 0.3 and the upgrade level
 *   of gadget 12. It chooses a random unit direction and a random value
 *   between about 0.6 and 0.84, sets flag 0x800 and scales the three basis vectors of
 *   the effect to the size. It returns the effect, or 0 when no effect was
 *   given.
 * Evidence: func_021D08 returns the gadget record whose level is stored,
 *   func_0222A0 tests one property of the same gadget, and rand, cosf and
 *   sqrtf build the direction. func_065260 is called when the level is not
 *   zero and func_065200 accepts the effect. The visible effect is unknown.
 * Scope: SCES_550.19, LEVEL_19.REL + 0x18E668
 */

/* LEVEL_19.REL:0x18E668 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Owner {
    char pad0[0xF8];
    int player_F8;
} Owner;

typedef struct Gadget {
    char pad0[0x3C];
    int level_3C;
} Gadget;

typedef struct Source {
    char pad0[0x58];
    Owner **owner_58;
} Source;

typedef struct EffectData {
    Owner *owner_00;
    Source *source_04;
    float scale_08;
    float speed_0C;
    Vec3 origin_10;
    float f_1C;
    Vec3 dir_20;
    float f_2C;
    int slots_30[3];
    int level_3C;
    unsigned char b_40;
    unsigned char b_41;
    unsigned char b_42;
    unsigned char b_43;
} EffectData;

typedef struct Effect {
    Vec3 right_00;
    float pad_0C;
    Vec3 up_10;
    float pad_1C;
    Vec3 at_20;
    char pad_2C[0x58 - 0x2C];
    EffectData *data_58;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags_64;
    char pad_68[0x70 - 0x68];
    float f_70;
} Effect;

extern float sqrtf(float x);
extern float cosf(float x);
extern int rand(void);
extern Gadget *func_021D08(int slot, int player);
extern int func_0222A0(int slot, int column, int player);
extern long func_065200(Effect *effect);
extern void func_065260(Effect *effect, int cause, int extra, int hit_class, float damage, float duration);

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656613e-10f * range + low;
}

static inline void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (square < 2.3841858e-07f)
        return;
    scale = length / Sqrt(square);
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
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

Effect *func_18D248(float speed, Source *source, Effect *effect)
{
    Owner *owner;
    EffectData *data;
    int level;
    int i;

    if (effect == 0)
        return 0;
    owner = *source->owner_58;
    level = func_021D08(0xC, owner->player_F8)->level_3C;
    data = effect->data_58;
    Copy(&data->origin_10, &effect->at_20);
    data->level_3C = level;
    data->f_1C = 1.8f;
    data->source_04 = source;
    data->speed_0C = speed;
    data->scale_08 = 0.3f;
    data->owner_00 = owner;
    data->b_41 = 0;
    data->b_42 = func_0222A0(0xC, 0x1F, owner->player_F8);
    data->b_43 = 0;
    data->b_40 = 0;
    for (i = 0; (unsigned int)i < 3; i++)
        data->slots_30[i] = 0;
    if (data->level_3C != 0 && func_065200(effect) != 0)
        func_065260(effect, 0, 0, 0, 0.0f, 0.0f);
    data->f_2C = RandomRange((0.5f * STEP), 0.84f);
    RandomDirection(&data->dir_20);
    effect->f_70 = 0.0f;
    effect->flags_64 |= 0x800;
    SetLength(&effect->at_20, data->scale_08);
    SetLength(&effect->up_10, data->scale_08);
    SetLength(&effect->right_00, data->scale_08);
    return effect;
}
