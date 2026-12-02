/* USA LEVEL_18.REL:0x15F2A8, spawn and initialize a ray-based effect. */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Object Object;

typedef struct Definition {
    char pad00[0x24];
    unsigned int tag;
    char pad28[0x1C];
} Definition;

typedef struct Table {
    char pad00[0x34];
    Definition *definitions;
    unsigned int count;
} Table;

typedef struct Emitter {
    char pad00[0x5C];
} Emitter;

typedef struct Config {
    char pad00[0x58];
} Config;

typedef struct State {
    char *controller;
    Object *owner, *target;
    Emitter emitters[3];
    unsigned char active;
    char pad121[3];
    Vec3 origin;
    int word_130;
    char pad134[8];
    int word_13C, word_140;
    float range;
    Vec3 impact;
    char pad154[4];
    unsigned char hit, variant;
} State;

struct Object {
    Vec3 direction;
    float w0C;
    Vec3 side;
    float w1C;
    Vec3 up;
    float w2C;
    Vec3 pos;
    char pad3C[4];
    Definition *definition;
    char pad44;
    unsigned char mode;
    char pad46[0xE];
    Object **linked_owner;
    State *state;
    char pad5C[0x14];
    float timer;
};

typedef struct Hit {
    char pad00[0x10];
    Object *object;
    int type;
    char pad18[8];
} Hit;

extern Table *D_001B5D20;
extern float D_001BF2D4;
extern Config D_001BF278[];
extern Config D_001BF2D0;
extern int D_001BF380[4];
extern Object *func_06EEF8(Definition *, unsigned int, void *, int);
extern void func_1163F0(char *);
extern int func_01F1E8(float, float *, Hit *, Vec3 *, Vec3 *, int, int, int);
extern int func_159F28(char *);
extern void func_06F008(Object *);
extern void func_160A38(float, Emitter *, int, Vec3 *, Vec3 *, Config *, Object *);

static __inline__ void advance(Vec3 *out, const Vec3 *start, const Vec3 *dir, float distance)
{
    out->x = start->x + dir->x * distance;
    out->y = start->y + dir->y * distance;
    out->z = start->z + dir->z * distance;
}

static __inline__ void difference(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

Object *func_15F2A8(Object *owner, char *controller, void *spawn_context)
{
    Table *table = D_001B5D20;
    Definition *def = 0;
    Object *object;
    State *state;
    Vec3 front, end, lower, upper, left, right;
    Vec3 lower_dir, upper_dir, left_dir, right_dir;
    Hit hit;
    float width;
    unsigned int i;

    for (i = 0; i < table->count; ++i) {
        if (table->definitions[i].tag == 0xE53BD51B) {
            def = &table->definitions[i];
            break;
        }
    }
    if (!def)
        return 0;
    object = func_06EEF8(def, 0xE53BD51B, spawn_context, 0xFF);
    if (!object)
        return 0;
    state = object->state;
    object->mode = 0;
    state->target = 0;
    if (controller)
        func_1163F0(controller);
    object->timer = 30.0f;
    state->controller = controller;
    state->owner = owner;
    state->word_130 = 0;
    state->word_13C = 0;
    state->word_140 = 0;
    state->variant = controller ? (unsigned char)controller[0xFC] : 1;
    advance(&front, &object->pos, &owner->direction, 3.0f);
    width = D_001BF2D4 * 147.0f / 450.0f;
    advance(&upper, &front, &owner->up, width);
    advance(&lower, &front, &owner->up, -width);
    advance(&end, &object->pos, &state->owner->direction, 147.0f);
    difference(&upper_dir, &end, &upper);
    difference(&lower_dir, &end, &lower);
    advance(&right, &front, &owner->side, width);
    advance(&left, &front, &owner->side, -width);
    difference(&right_dir, &end, &right);
    difference(&left_dir, &end, &left);
    state->range = 150.0f;
    state->origin.x = object->pos.x + state->owner->direction.x;
    state->origin.y = object->pos.y + state->owner->direction.y;
    state->origin.z = object->pos.z + state->owner->direction.z;
    if (func_01F1E8(150.0f, &state->range, &hit, &front,
                    &state->owner->direction, 0x29, 1, (int)state->owner) ||
        func_01F1E8(150.0f, &state->range, &hit, &left, &left_dir,
                    0x29, 1, (int)state->owner) ||
        func_01F1E8(150.0f, &state->range, &hit, &upper, &upper_dir,
                    0x29, 1, (int)state->owner) ||
        func_01F1E8(150.0f, &state->range, &hit, &lower, &lower_dir,
                    0x29, 1, (int)state->owner) ||
        func_01F1E8(150.0f, &state->range, &hit, &right, &right_dir,
                    0x29, 1, (int)state->owner)) {
        advance(&state->impact, &front, &state->owner->direction, state->range);
        if (hit.type == 2 && hit.object != owner && hit.object->definition) {
            unsigned int tag = hit.object->definition->tag;

            if (tag == 0xD6FAAEB5)
                state->target = hit.object;
            else if (tag == 0x72453199)
                state->target = *hit.object->linked_owner;
            if (state->target && func_159F28((char *)state->target)) {
                func_06F008(object);
                return 0;
            }
        }
        state->hit = 1;
    }
    for (i = 0; i < 3; ++i) {
        float size = state->range * 0.25f;

        if (i == 1 && state->variant) {
            func_160A38(size, &state->emitters[1], D_001BF380[3], &object->pos,
                        &state->origin, &D_001BF2D0, object);
        } else {
            func_160A38(size, &state->emitters[i], D_001BF380[i], &object->pos,
                        &state->origin, &D_001BF278[i], object);
        }
    }
    state->active = 1;
    return object;
}

/* USA linked trial with pinned and gnu-ee-trial (-quiet -O2 -G0).
 * 1456/1468 bytes and 357 differing words. First difference at +0x8.
 * Verify the effect emitter and ray-hit record fields against independent readers.
 */
