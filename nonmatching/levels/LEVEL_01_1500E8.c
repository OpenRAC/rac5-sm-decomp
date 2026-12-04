/*
 * USA LEVEL_01.REL 0x1500E8 through 0x15029C (exclusive).
 * Pinned -O2 -G0 isolated link: 432 of 436 bytes by size,
 * 99 differing words, first differing word at +0x8.
 * Establish ownership of the unreachable post-body epilogue in the affected
 * modules, then test the ordering of bound preparation and the spawn.
 */
/* Spawns a template with a direction-aligned basis. */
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

static __inline__ void copy_position(float *dst, const float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

typedef struct {
    Vec3 direction;
    float strength;
    unsigned char unused[0x10];
    int argument;
} State;

typedef struct {
    unsigned char unused[0x30];
    float position[4];
    unsigned char gap_40[5];
    unsigned char mode;
    unsigned char gap_46[0x12];
    State *state;
    unsigned char gap_5c[0x14];
    unsigned int field_70;
} Actor;

extern Actor *func_07C558(Template *, unsigned int, Basis *, int);

Actor *func_1500E8(void *unused, const float *position, const Vec3 *direction, int argument,
                   float strength)
{
    Basis basis;
    Actor *actor;
    Template *entry;
    unsigned int key = 0x74d239be;

    basis.forward.x = direction->x;
    basis.forward.y = direction->y;
    basis.forward.z = direction->z;
    copy_position(basis.position, position);
    cross(&basis.right, &D_00217E88, &basis.forward);
    basis.up.x = D_00217E88.x;
    basis.up.y = D_00217E88.y;
    basis.up.z = D_00217E88.z;
    basis.right_w = 0.0f;
    basis.up_w = 0.0f;
    basis.forward_w = 0.0f;
    entry = find_template(key);
    actor = entry ? func_07C558(entry, key, &basis, 0xff) : 0;
    if (actor) {
        State *state = actor->state;
        actor->field_70 = 0;
        state->strength = strength;
        state->argument = argument;
        state->direction.x = direction->x;
        state->direction.y = direction->y;
        state->direction.z = direction->z;
        copy_position(actor->position, position);
        actor->mode = 0;
    }
    return actor;
}
