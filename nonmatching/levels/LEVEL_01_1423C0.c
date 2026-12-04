/*
 * USA LEVEL_01.REL 0x1423C0 through 0x14267C (exclusive).
 * Pinned -O2 -G0 isolated link: 624 of 700 bytes by size,
 * 174 differing words, first differing word at +0x4.
 * Check the basis normalization's early floating-point branch and qualify
 * each module's effect configuration binding.
 */
/* Creates an oriented actor and initializes the associated effect. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    float right_w;
    Vec3 up;
    float up_w;
    Vec3 forward;
    float forward_w;
    float position[4];
} Basis;

typedef struct {
    unsigned char unused[0x24];
    unsigned int key;
    unsigned char rest[0x1c];
} Template;

typedef struct {
    unsigned char unused[0x34];
    Template *templates;
    unsigned int count;
} TemplateTable;

extern TemplateTable *D_00206D90;
extern Vec3 D_00217E88;

static __inline__ void cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ Template *find_template(unsigned int key)
{
    TemplateTable *table = D_00206D90;
    unsigned int i;

    for (i = 0; i < table->count; ++i)
        if (table->templates[i].key == key)
            return &table->templates[i];
    return 0;
}


typedef struct Obj0E88A8 EffectObject;
typedef struct Cfg0E88A8 EffectConfig;
typedef struct Src0E88A8 EffectSource;

typedef struct {
    struct Owner *owner;
    EffectObject *effect_state[4];
} State;

typedef struct {
    unsigned char unused[0x58];
    State *state;
    unsigned char gap_5c[0x14];
    unsigned int field_70;
} Actor;

extern Actor *func_07C558(Template *, unsigned int, Basis *, int);
typedef struct {
    unsigned char unused[0x14];
    float a, b, c, d;
} Effect;

extern float sqrtf(float);
extern void func_0809D0(Actor *, Effect *, int, int, int, int, int, int,
                       float, float, float, float);

static __inline__ void normalize(Vec3 *v)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared >= 2.384185791015625e-7f) {
        float inv = 1.0f / sqrtf(squared);
        v->x *= inv;
        v->z *= inv;
        v->y *= inv;
    }
}
extern Effect *D_003917CC;
extern EffectConfig D_0021BD38;
extern int func_0E88A8(EffectObject **, EffectConfig *, EffectSource *, int, int, int);

Actor *func_1423C0(const Vec3 *direction, const Vec3 *position, struct Owner *argument)
{
    Basis basis;
    Actor *actor;
    Template *entry;

    basis.forward.x = direction->x;
    basis.forward.z = direction->z;
    basis.position[2] = position->z;
    basis.forward.y = direction->y;
    basis.position[0] = position->x;
    basis.position[1] = position->y;
    cross(&basis.right, &D_00217E88, &basis.forward);
    normalize(&basis.right);
    cross(&basis.up, &basis.forward, &basis.right);
    basis.position[3] = 1.0f;
    basis.right_w = 0.0f;
    basis.up_w = 0.0f;
    basis.forward_w = 0.0f;
    entry = find_template(0x0d71f6c0);
    actor = entry ? func_07C558(entry, 0x0d71f6c0, &basis, 0xff) : 0;
    if (actor == 0)
        return 0;
    if (D_003917CC)
        func_0809D0(actor, D_003917CC, 0, 0, 0, 0, 0, 1,
                     D_003917CC->a, D_003917CC->b, D_003917CC->c, D_003917CC->d);
    func_0E88A8(actor->state->effect_state, &D_0021BD38, (EffectSource *)actor, 1, 1, 1);
    actor->state->owner = argument;
    actor->field_70 = 0;
    return actor;
}
