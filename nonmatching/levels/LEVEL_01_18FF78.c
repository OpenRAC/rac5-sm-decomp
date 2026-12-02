/* USA LEVEL_01.REL:0x18FF78.
 *
 * Advance the airborne state, refresh collision registration and release
 * the effect slots when the countdown expires. The pinned route links
 * 776 bytes for the 788-byte body, with 172 differing words from +0x8.
 * Revisit the effect-slot cursors and the collision-registration inputs.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Object Object;
typedef struct Registration Registration;

struct Registration {
    Registration *next;
    char pad04[0xB];
    unsigned char far;
    Object *owner;
    Registration **previous_link;
};

typedef struct {
    char pad00[0xC];
    void *first;
    void *second;
    int third;
    char pad18[0x1C];
} ModelEntry;

typedef struct {
    char pad00[4];
    ModelEntry *entries;
    char pad08[0x37];
    unsigned char mode;
} Model;

typedef struct {
    char pad00[0x10];
    float x_angular_speed;
    float z_angular_speed;
} Settings;

typedef struct {
    char pad00[0x450];
    Registration registration;
    int *effects[8];
    float x_speed;
    float z_speed;
    float y_speed;
    char pad494[4];
    float acceleration;
    char pad49C[4];
    int remaining;
    char pad4A4[0x56];
    unsigned char effect_active;
} State;

struct Object {
    char pad00[0x30];
    Vec4 position;
    Model *model;
    unsigned char model_index;
    unsigned char kind;
    char pad46[0xE];
    Settings *settings;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x68];
} Pool;

extern float D_00223E3C[];
extern Pool D_0022F6F8[];
extern int *D_001F6398;

extern int func_07CE40(char *object);
extern int func_07CAB8(char *object, int mode);
extern void func_07CD28(Object *object, unsigned int index, float blend,
                       int arg3, int arg4, float arg5);
extern void func_013878(Object *object, float *x_speed, float *z_speed,
                        float *target, float *coefficients);
extern int func_081D90(void *lo, void *hi, void *object);
extern void func_095570(Pool *pool, Registration *node, Vec4 *lo, Vec4 *hi,
                        unsigned int flags);
extern void func_097840(int *effect);
extern void func_032800(Settings *settings, int position);
extern void func_18EBB0(char *object, int kind, int state);

static __inline__ void unlink(Registration *node)
{
    if (node->previous_link != 0) {
        *node->previous_link = node->next;
        if (node->next != 0)
            node->next->previous_link = node->previous_link;
        node->previous_link = 0;
    }
}

void func_18FF78(Object *object)
{
    State *state = object->state;
    Settings *settings = object->settings;
    Registration *node = &state->registration;
    ModelEntry *model;
    Vec4 target, lo, hi;
    float old_y_speed;
    unsigned int flags;
    unsigned int base;
    int far;
    int i;

    --state->remaining;
    if (func_07CE40((char *)object) == 10 &&
        func_07CAB8((char *)object, 0) != 0)
        func_07CD28(object, 11, 0.15f, 0, 1, 0.0f);

    object->position.x += state->x_speed * 0.2666666805744171f;
    object->position.z += state->z_speed * 0.2666666805744171f;
    old_y_speed = state->y_speed;
    state->y_speed = old_y_speed + state->acceleration;
    object->position.y += (state->y_speed + old_y_speed) * 0.5f;
    target.x = state->x_speed;
    target.z = state->z_speed;
    target.y = 0.0f;
    target.w = 0.0f;
    func_013878(object, &settings->x_angular_speed, &settings->z_angular_speed,
                &target.x, D_00223E3C);

    model = &object->model->entries[object->model_index];
    base = object->flags & 0x1420;
    flags = base | 0x81;
    if (model->first == 0)
        flags = base | 1;
    if (model->second != 0)
        flags |= 0x100;
    if (model->third != 0)
        flags |= 0x200;
    if (object->model->mode == 1)
        flags |= 0x800;
    if (object->flags & 8)
        flags |= 0x400;
    flags |= 0x10;

    if (func_081D90(&lo, &hi, node->owner)) {
        far = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        unlink(node);
        node->far = far;
        func_095570(&D_0022F6F8[far], node, &lo, &hi, flags);
    } else {
        unlink(node);
    }

    if (state->remaining == 0) {
        for (i = 0; i < 8; ++i) {
            if (state->effects[i] != 0) {
                if (state->effects[i] == D_001F6398)
                    D_001F6398 = 0;
                else
                    func_097840(state->effects[i]);
            }
            state->effects[i] = 0;
        }
        state->effect_active = 0;
        func_032800(settings, (int)&object->position);
        func_18EBB0((char *)object, object->kind, 0x10);
    }
}
