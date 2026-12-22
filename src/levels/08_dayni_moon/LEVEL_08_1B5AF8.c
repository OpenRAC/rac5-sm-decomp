/* RAC5 role
 * Symbol: func_1B5AF8
 * Name: Obstruction_HandleHit
 * Kind: inferred
 * Subsystem: Level objects / Breakable obstruction
 * Confidence: medium
 * Behavior: Event handler of an obstruction that only one class of object
 *   can break. It returns 0 unless the sender's class tag is 0x131380AC.
 *   Otherwise it starts an effect with 40 particles at the center of its
 *   bounds, throws between five and nine pieces from random points inside the
 *   bounds, plays the break sound of its class when there is one, removes the
 *   object and returns 3.
 * Evidence: The bounds come from the collision record of the object's model,
 *   func_137108 is the accepted transform of a point by a matrix, and
 *   func_0845F8 is the accepted removal call. The names of the class and of
 *   func_1B6028 are not known; it receives one world position per piece.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B5AF8; one complete USA placement
 */

/* LEVEL_08.REL:0x1B5AF8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Matrix;

typedef struct {
    char pad_00[4];
    Vec3 center_04;
    char pad_10[4];
    Vec3 extent_14;
} Bounds;

typedef struct {
    char pad_00[4];
    Bounds *bounds_04;
} Collision;

typedef struct {
    char pad_00[0x10];
    Collision *collision_10;
    char pad_14[0x20];
} Model;

typedef struct {
    char pad_00[4];
    Model *models_04;
    char pad_08[0x1C];
    unsigned int tag_24;
} Class;

typedef struct {
    Matrix matrix_00;
    Class *class_40;
    unsigned char model_44;
} Actor;

typedef struct {
    Vec3 position_00;
    float value_0C;
    float value_10;
    float value_14;
    float value_18;
    void *table_1C;
} EffectInfo;

typedef struct {
    char pad_00[0x14];
    float value_14;
    float value_18;
    float value_1C;
    float value_20;
} Sound;

typedef struct {
    char pad_00[8];
    Sound *break_08;
} Sounds;

extern void *D_00251DBC;
extern char D_003E7C90[];
extern Sounds D_003E7BA0;

extern void func_137108(Vec3 *out, Matrix *m, Vec3 *v);
extern void func_110EE0(void *system, EffectInfo *info, int count, float a, float b);
extern void func_1B6028(Vec3 *position);
extern void func_088940(Actor *o, Sound *sound, int a, int b, int c, int d, unsigned char e, int f, float g, float h, float i, float j);
extern void func_0845F8(Actor *o, int mode);
extern void *memset(void *p, int c, unsigned int n);
extern int rand(void);

static __inline__ float RandomFloat(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ int RandomInt(int low, int high)
{
    int range = high - low;

    return low + rand() % range;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ Vec3 RandomPoint(const Vec3 *low, const Vec3 *high)
{
    Vec3 point;
    Vec3 *result = &point;

    memset(result, 0, sizeof(*result));
    point.x = RandomFloat(low->x, high->x);
    point.y = RandomFloat(low->y, high->y);
    point.z = RandomFloat(low->z, high->z);
    return *result;
}

static __inline__ void PlaySound(Actor *o, Sound *sound)
{
    if (sound != 0) {
        func_088940(o, sound, 0, 0, 0, 0, 0, 1, sound->value_14, sound->value_18, sound->value_1C, sound->value_20);
    }
}

int func_1B5AF8(Actor *o, int event, int variant, const float *origin, const float *direction, Actor *other, float step)
{
    Bounds *bounds;
    EffectInfo effect;
    Vec3 low;
    Vec3 high;
    unsigned int count;
    unsigned int i;

    if (other == 0 || other->class_40 == 0 || other->class_40->tag_24 != 0x131380AC) {
        return 0;
    }
    bounds = o->class_40->models_04[o->model_44].collision_10->bounds_04;
    func_137108(&effect.position_00, &o->matrix_00, &bounds->center_04);
    effect.value_0C = 0.0f;
    effect.table_1C = D_003E7C90;
    effect.value_10 = 0.3f;
    effect.value_14 = 0.0f;
    effect.value_18 = 1.0f;
    func_110EE0(D_00251DBC, &effect, 40, effect.value_0C, effect.value_0C);
    Sub(&low, &bounds->center_04, &bounds->extent_14);
    Add(&high, &bounds->center_04, &bounds->extent_14);
    count = RandomInt(5, 10);
    for (i = 0; i < count; i++) {
        Vec3 local;
        Vec3 point;

        point = RandomPoint(&low, &high);
        local = point;
        {
            Vec3 world;

            func_137108(&world, &o->matrix_00, &local);
            func_1B6028(&world);
        }
    }
    PlaySound(o, D_003E7BA0.break_08);
    func_0845F8(o, 1);
    return 3;
}
