/* 452 bytes in USA LEVEL_02 with divpad, 56 differing words from +0x44.
 * Revisit the early exit and particle configuration lifetimes.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x24];
    unsigned int class_id;
} Model;

typedef struct Object Object;

struct Object {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[4];
    Model *model;
    char pad_44;
    unsigned char state;
    char pad_46[0xE];
    Object **children;
};

typedef struct {
    Vec3 axis[3];
    Vec3 position;
    float spread, offset, scale;
    const void *preset;
    Vec3 acceleration;
} Effect;

typedef struct GDE_Sound GDE_Sound;
typedef struct SND_Positional SND_Positional;

extern GDE_Sound *D_0021D630;
extern unsigned int D_00208C38;
extern int D_0021D62C;
extern const Vec3 D_0022CDF8, D_0022CE08, D_0022CE18, D_0022CE28;
extern const char D_003AECA8[];
extern int SND_PlayPositionalSound(GDE_Sound *, const Vec3 *, float, SND_Positional **, unsigned int)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern void func_108898(int id, const Effect *effect, int count, float start, float end);
extern void func_1A5448(Object *object, const Vec3 *origin);

static __inline__ void copy_vector(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int func_1A5280(Object *object, int event, int value, const Vec3 *origin,
                int flags, Object *other)
{
    Object **children = object->children;
    Effect effect;
    unsigned int i;

    if (other == 0 || other->model->class_id != 0xF44DD93F || object->state != 2)
        return 0;

    SND_PlayPositionalSound(D_0021D630, &object->position, 0.0f, 0, D_00208C38);
    effect.axis[2].x = -D_0022CE18.x;
    effect.axis[2].y = -D_0022CE18.y;
    effect.axis[2].z = -D_0022CE18.z;
    copy_vector(&effect.axis[1], &D_0022CE08);
    copy_vector(&effect.axis[0], &D_0022CE28);
    copy_vector(&effect.position, &object->position);
    effect.spread = 0.7f;
    effect.offset = 0.0f;
    effect.scale = 2.5f;
    effect.preset = D_003AECA8;
    copy_vector(&effect.acceleration, &D_0022CDF8);
    func_108898(D_0021D62C, &effect, 50, 0.0f, 0.0f);

    func_1A5448(object, origin);
    for (i = 0; i < 3; i++)
        func_1A5448(children[i], origin);
    return 0;
}
