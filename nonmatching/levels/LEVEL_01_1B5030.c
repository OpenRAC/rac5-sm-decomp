/* USA LEVEL_01.REL:1B5030. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 956 of 984 bytes, 233 differing words. First byte at +0x8.
 * Reopen when the two callback context words can be typed from their producer
 * and the 0x2C record's consumers confirm the original slot calculation.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct Class Class;
typedef struct Object Object;

typedef struct {
    char reserved[0x20];
    unsigned int variant;
    char tail[0x10];
} Variant;

struct Class {
    char reserved00[4];
    Variant *variants;
    char reserved08[0x18];
    int (*update)(Object *, unsigned int, unsigned int, int, int, int, float);
};

struct Object {
    char reserved00[0x20];
    Vec3 velocity;
    char reserved2C[4];
    Vec3 position;
    char reserved3C[4];
    Class *class_data;
    unsigned char variant;
    char reserved45[3];
    void *attachment;
    char reserved4C[0x18];
    unsigned int flags;
};

typedef struct {
    Object *spawned;
    float speed;
    Vec3 position;
    int phase;
    Vec3 direction;
    float duration;
    int quantity;
} SpawnRecord;

typedef struct {
    char reserved[4];
    int count;
    SpawnRecord records[1];
} SpawnState;

typedef struct {
    char reserved[0x58];
    SpawnState *state;
} Controller;

typedef struct {
    char reserved00[0x24];
    unsigned int id;
    char reserved28[0x1C];
} Template;

typedef struct {
    char reserved00[0x34];
    Template *templates;
    unsigned int count;
} TemplateTable;

typedef struct {
    int mode;
    float step;
    unsigned int arg1;
    unsigned int arg2;
} UpdateContext;

extern TemplateTable *D_00206D90;
extern UpdateContext D_00219A38;
extern int D_002356DC;
extern int func_1555B8(Object *);
extern Object *func_07C558(Template *, unsigned int, Object *, int);
extern int rand(void);
extern float sqrtf(float);
extern float cosf(float);

int func_1B5030(Controller *controller, Object *object)
{
    SpawnState *state;
    SpawnRecord *record;
    Template *entry;
    Object *spawned;
    unsigned int template_id, variant, i;
    int quantity, result;
    float step, angle, cos_angle, sin_angle, radius;

    if (object == 0)
        return 0;
    template_id = object->attachment ? 0x7CC3E9BD : 0xF3AEA8BD;
    state = controller->state;
    variant = object->class_data->variants[object->variant].variant;
    quantity = func_1555B8(object);
    result = -1;
    if (object->class_data->update != 0) {
        step = D_00219A38.step;
        if (D_00219A38.mode == 2)
            step *= 0.5f;
        result = object->class_data->update(object, D_00219A38.arg1, D_00219A38.arg2,
                                           0, 0, D_002356DC, step);
    }
    if ((unsigned int)result < 2)
        return 0;

    entry = 0;
    for (i = 0; i < D_00206D90->count; ++i) {
        if (D_00206D90->templates[i].id == template_id) {
            entry = &D_00206D90->templates[i];
            break;
        }
    }
    if (entry == 0)
        return 0;
    spawned = func_07C558(entry, variant, object, 0xFF);
    if (spawned == 0)
        return 0;

    object->flags |= 0x20000;
    spawned->flags |= 0x20010;
    state->records[state->count].spawned = spawned;
    state->records[state->count].phase = 0;
    state->records[state->count].quantity = quantity;
    step = (float)rand() * 0x1p-31f * 0x1.333332p-2f + 0x1.99999cp-3f;
    state->records[state->count].duration = step;
    state->records[state->count].speed =
        sqrtf(object->velocity.x * object->velocity.x +
              object->velocity.y * object->velocity.y +
              object->velocity.z * object->velocity.z);
    state->records[state->count].position = object->position;

    record = &state->records[state->count];
    record->direction.z = (float)rand() * 0x1p-30f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    cos_angle = cosf(angle);
    sin_angle = sqrtf(1.0f - cos_angle * cos_angle);
    if (angle < 0.0f)
        sin_angle = -sin_angle;
    radius = sqrtf(1.0f - record->direction.z * record->direction.z);
    record->direction.y = sin_angle * radius;
    record->direction.x = cos_angle * radius;
    ++state->count;
    return 1;
}
