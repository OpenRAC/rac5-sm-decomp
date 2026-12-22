/* RAC5 role
 * Symbol: func_165BC8
 * Name: UpdateGravityCrystal
 * Kind: descriptive
 * Subsystem: Weapons / GravityCrystal
 * Confidence: high
 * Behavior: Update callback of the gravity crystal. It counts the lifetime
 *   down, follows its owner when the owner's class carries flag 8, and extends
 *   its length by 0.5 up to a maximum, moving the tip along the second axis.
 *   It tears itself down when the lifetime ends, the owner is no longer
 *   active, an object is found within 0.25 of the tip, or its own shapes touch
 *   a reference point. Otherwise it triggers nearby elements, updates or
 *   releases its three effects and draws one cone at its matrix.
 * Evidence: The function is the update slot of the GravityCrystal class.
 *   func_01ABE8 searches objects around the tip, func_01DBB0 tests the class
 *   shapes against the point at D_00221EC0, func_076268 tears an object down
 *   and func_0DCC18 draws the effect with the definition D_00382AF8. The
 *   meaning of flag 8 in the class record is not known.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x165BC8; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x165BC8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float f[16];
} Matrix;

typedef struct {
    Matrix *matrix;
    float angle;
    float radius;
    char *definition;
} ConeEffect;

typedef struct Object Object;

typedef struct {
    unsigned char count;
    char pad_01[3];
    int items;
} Shapes;

typedef struct {
    char pad_00[0x0C];
    Shapes *shapes;
    char pad_10[0x24];
} ModelEntry;

typedef struct {
    char pad_00[0x3C];
    unsigned int flags;
} ClassInfo;

typedef struct {
    char pad_00[4];
    ModelEntry *entries;
    char pad_08[8];
    ClassInfo *info;
} Model;

typedef struct {
    char pad_00[0x30];
    signed char state;
} Effect;

typedef struct {
    char pad_00[0x1C];
    float length;
    float max_length;
    Object *owner;
    Vec3 offset;
    char pad_34[0x24];
    float pose[12];
    Vec3 tip;
    char pad_94[0x24];
    Effect *effects[3];
    unsigned char active[3];
} State;

struct Object {
    float axis[2][4];
    float w20[4];
    Vec3 position;
    float w3C;
    Model *model;
    unsigned char index;
    char pad_45[0x13];
    State *state;
    char pad_5C[8];
    unsigned int flags;
    char pad_68[8];
    float life;
};

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Reference;

extern Reference D_00221EC0;
extern float D_001FCCCC;
extern char D_00382AF8[];
extern float D_001F65AC;
extern void func_11E9C0(Object *object, float *pose, Object *owner);
extern void func_11A210(Vec3 *out, Object *owner);
extern void func_165F40(Object *object);
extern int func_01ABE8(void **out, int max, Vec3 *position, int a3, int a4, int a5, int a6, float range);
extern int func_01DBB0(float radius, Vec3 *position, int items, int count, Object *object);
extern void func_166420(Object *object);
extern void func_06B1C0(Effect *effect);
extern void func_06AC88(Effect *effect);
extern void func_06AD48(Effect *effect);
extern void func_0DCC18(unsigned int *key, ConeEffect *effect, int count, float a, float b);
extern void func_076268(Object *object, int notify);

static __inline__ void AddScaled(Vec3 *out, const Vec3 *a, const Vec3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ int IsFinished(Effect *effect)
{
    return effect->state == 3;
}

static __inline__ void CopyMatrix(float *out, const float *in)
{
    out[8] = in[8];
    out[9] = in[9];
    out[10] = in[10];
    out[11] = in[11];
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
    out[4] = in[4];
    out[5] = in[5];
    out[6] = in[6];
    out[7] = in[7];
    out[12] = in[12];
    out[13] = in[13];
    out[14] = in[14];
    out[15] = in[15];
}

static __inline__ void DrawCone(unsigned int *key, ConeEffect *effect, int count)
{
    func_0DCC18(key, effect, count, 0.0f, 0.0f);
}

void func_165BC8(Object *object)
{
    State *state = object->state;
    Vec3 position;
    Matrix matrix;
    ConeEffect effect;
    unsigned int key[2];
    void *hits[1];
    ModelEntry *entry;
    Shapes *shapes;
    unsigned int i;
    int moved;

    object->life -= 1.0f;
    if (object->life < 0.0f) {
        func_076268(object, 1);
        return;
    }
    moved = 0;
    if (state->owner != 0) {
        if ((state->owner->flags & 0xF) != 1) {
            func_076268(object, 1);
            return;
        }
        if (state->owner->model->info->flags & 8) {
            func_11E9C0(object, state->pose, state->owner);
            func_11A210(&state->offset, state->owner);
            moved = 1;
        }
    }
    if (state->length < state->max_length) {
        state->length += 0.5f;
        if (state->length > state->max_length) {
            state->length = state->max_length;
        }
        AddScaled(&state->tip, &object->position, (Vec3 *)object->axis[1], 0.5f);
        moved = 1;
    }
    if (moved) {
        func_165F40(object);
    }
    if (func_01ABE8(hits, 1, &state->tip, 0xA9, 0x81, 2, 0, 0.25f) != 0) {
        func_076268(object, 1);
        return;
    }
    position = D_00221EC0.position;
    position.y += D_001FCCCC;
    entry = &object->model->entries[object->index];
    shapes = entry->shapes;
    if (shapes != 0 && func_01DBB0(0.7f, &position, shapes->items, shapes->count, object) != 0) {
        func_076268(object, 1);
        return;
    }
    func_166420(object);
    for (i = 0; i < 3; i++) {
        if (state->active[i]) {
            if (IsFinished(state->effects[i])) {
                func_06B1C0(state->effects[i]);
                func_06AC88(state->effects[i]);
                state->active[i] = 0;
            } else {
                func_06AD48(state->effects[i]);
            }
        }
    }
    CopyMatrix(matrix.f, object->axis[0]);
    matrix.f[12] += matrix.f[4] * 0.075f;
    matrix.f[13] += matrix.f[5] * 0.075f;
    matrix.f[14] += matrix.f[6] * 0.075f;
    effect.angle = 0.0872664675116539f;
    effect.definition = D_00382AF8;
    effect.matrix = &matrix;
    effect.radius = 0.25f;
    key[1] = 0;
    key[0] = (int)D_001F65AC;
    DrawCone(key, &effect, 4);
}
