/*
 * USA LEVEL_01.REL 0x1418E8 through 0x141B7C (exclusive).
 * Pinned -O2 -G0 isolated link: 596 of 660 bytes by size,
 * 162 differing words, first differing word at +0x4.
 * Recover template-search and conditional-spawn shape from the adjacent
 * variants without merging their identities.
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


typedef struct {
    unsigned char unused[8];
    unsigned int field_08;
    float field_0c;
} State;

typedef struct {
    unsigned char unused[0x58];
    State *state;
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
extern Effect *D_003917C4;

Actor *func_1418E8(const Vec3 *direction, const Vec3 *position, unsigned int argument)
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
    entry = find_template(0x2d8fdb11);
    actor = entry ? func_07C558(entry, 0, &basis, 0xff) : 0;
    if (actor == 0)
        return 0;
    if (D_003917C4)
        func_0809D0(actor, D_003917C4, 0, 0, 0, 0, 0, 1,
                     D_003917C4->a, D_003917C4->b, D_003917C4->c, D_003917C4->d);
    actor->state->field_08 = argument;
    actor->state->field_0c = 20.0f;
    return actor;
}
