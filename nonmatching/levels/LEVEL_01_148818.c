/*
 * USA LEVEL_01.REL 0x148818 through 0x148A84 (exclusive).
 * Pinned -O2 -G0 isolated link: 600 of 620 bytes by size,
 * 141 differing words, first differing word at +0x0.
 * Compare initialization of the transform and variant key before the spawn,
 * including the preserved f13 scale slot.
 */
/* Spawns a direction-aligned actor and initializes its motion. */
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

typedef struct Actor Actor;
typedef struct {
    unsigned char unused[4];
    int variant;
    float speed;
    Actor *owner;
    Vec3 velocity;
    unsigned int selector;
    float scale;
    unsigned char enabled;
    unsigned char gap_25[0x73];
    float phase;
    float initial_speed;
} State;

struct Actor {
    unsigned char unused[0x30];
    float position[4];
    unsigned char gap_40[5];
    unsigned char mode;
    unsigned char gap_46[0x12];
    State *state;
    unsigned char gap_5c[0x14];
    unsigned int field_70;
};

extern Actor *func_07C558(Template *, unsigned int, Basis *, int);
extern float D_0020720C;
extern int rand(void);

Actor *func_148818(Actor *owner, const float *position, const Vec3 *direction, int variant,
                   float unused, float scale, unsigned short selector, unsigned char enabled)
{
    Basis basis;
    Template *entry;
    Actor *actor;
    float speed;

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
    speed = (D_0020720C * scale) / 5.0000996589660645f;
    entry = find_template(0x056f654e);
    actor = entry ? func_07C558(entry, 0, &basis, 0xff) : 0;
    if (actor) {
        State *state = actor->state;
        float random;

        state->velocity.x = speed * direction->x;
        state->velocity.y = speed * direction->y;
        state->velocity.z = speed * direction->z;
        actor->mode = 1;
        actor->field_70 = 0;
        state->variant = variant;
        state->enabled = enabled;
        state->owner = owner;
        state->selector = selector;
        state->scale = scale;
        state->speed = speed;
        random = (float)rand();
        state->initial_speed = speed;
        state->phase = (random * 4.656612873077393e-10f) * 6.2831854820251465f;
        copy_position(actor->position, position);
    }
    return actor;
}
