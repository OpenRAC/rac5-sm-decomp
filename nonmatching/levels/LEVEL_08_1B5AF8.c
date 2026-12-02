/* USA LEVEL_08.REL 0x1B5AF8.
 * Profile pinned linked 696/724 bytes.
 * 167 differing words, starting at +0x0.
 * Next trial. Recover the bounds structure's local vector copy lifetime and
 * compare the two retail 12-byte copies to the single transform input copy in the
 * candidate.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    char pad0[4];
    Vec3 center;
    char pad10[4];
    Vec3 extent;
} Bounds;

typedef struct {
    char pad0[4];
    Bounds *bounds;
} Collision;

typedef struct {
    char pad0[0x10];
    Collision *collision;
    char pad14[0x20];
} Model;

typedef struct {
    char pad0[4];
    Model *models;
    char pad8[0x1C];
    unsigned int id;
} Class;

typedef struct {
    Mat4 transform;
    Class *class;
    unsigned char model;
} Obstruction;

typedef struct {
    Vec3 position;
    float f0C, f10, f14, f18;
    void *effect;
} EffectInfo;

typedef struct {
    char pad0[0x14];
    float f14, f18, f1C, f20;
} Sound;

typedef struct {
    char pad0[8];
    Sound *break_sound;
} Sounds;

typedef struct O07C670 O07C670;
typedef struct Obj Obj;
typedef struct Voice Voice;
extern void *D_00251DBC;
extern char D_003E7C90[];
extern Sounds D_003E7BA0;
extern void func_137108(Vec3 *, Mat4 *, Vec3 *);
extern void func_110EE0(void *, EffectInfo *, int, float, float);
extern void func_1B6028(Vec3 *);
extern void func_088940(Obj *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);
extern void func_0845F8(O07C670 *, int);
extern void *memset(void *, int, unsigned int);
extern int rand(void);

static inline float random_between(float low, float high)
{
    return low + (high - low) * ((float)rand() * 4.656612873077393e-10f);
}

int func_1B5AF8(Obstruction *actor, int code, int flag, Vec3 *position,
                const float *direction, Obstruction *source, float strength)
{
    Bounds *bounds;
    EffectInfo effect;
    Vec3 low, high;
    unsigned int i, count;
    Sound *sound;

    if (source == 0 || source->class == 0 || source->class->id != 0x131380AC) {
        return 0;
    }
    bounds = actor->class->models[actor->model].collision->bounds;
    func_137108(&effect.position, &actor->transform, &bounds->center);
    effect.f0C = 0.0f;
    effect.effect = D_003E7C90;
    effect.f10 = 0.3f;
    effect.f18 = 1.0f;
    effect.f14 = 0.0f;
    func_110EE0(D_00251DBC, &effect, 40, effect.f0C, effect.f0C);

    low.x = bounds->center.x - bounds->extent.x;
    low.y = bounds->center.y - bounds->extent.y;
    low.z = bounds->center.z - bounds->extent.z;
    high.x = bounds->center.x + bounds->extent.x;
    high.y = bounds->center.y + bounds->extent.y;
    high.z = bounds->center.z + bounds->extent.z;
    count = rand() % 5 + 5;
    for (i = 0; i < count; ++i) {
        Vec3 effect_position, local_position;

        memset(&effect_position, 0, sizeof(effect_position));
        effect_position.x = random_between(low.x, high.x);
        effect_position.y = random_between(low.y, high.y);
        effect_position.z = random_between(low.z, high.z);
        local_position = effect_position;
        func_137108(&effect_position, &actor->transform, &local_position);
        func_1B6028(&effect_position);
    }

    sound = D_003E7BA0.break_sound;
    if (sound) {
        func_088940((Obj *)actor, (int)sound, 0, 0, 0, 0, 0, 1,
                    sound->f14, sound->f18, sound->f1C, sound->f20);
    }
    func_0845F8((O07C670 *)actor, 1);
    return 3;
}
