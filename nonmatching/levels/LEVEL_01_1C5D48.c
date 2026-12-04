/* USA LEVEL_01.REL [0x1C5D48, 0x1C5FAC), TripleWaveBeacon update.
 * Pinned GNU EE -O2 -G0 links 608 of 612 bytes in Pokitaru, with
 * 113 differing words from +0x10. Reopen when the lifetime of the target
 * and the three wave-state exits can be recovered. */
typedef struct Object Object;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[4][4];
} Matrix;

typedef struct {
    float m[4][3];
} CompactMatrix;

typedef struct {
    char pad_00[0x3C];
    unsigned int flags;
} ClassFlags;

typedef struct {
    char pad_00[0x10];
    ClassFlags *class_flags;
} Model;

typedef struct {
    char pad_00[0x1C];
    float wave_delay;
    float fade;
    Object *target;
    CompactMatrix target_matrix;
    CompactMatrix local_matrix;
} BeaconState;

struct Object {
    Matrix transform;
    Model *model;
    unsigned char field_44, state;
    char pad_46[0x12];
    BeaconState *beacon;
    char pad_5C[8];
    unsigned int flags;
    unsigned int color;
    char pad_6C[4];
    float active_ticks;
};

extern unsigned int func_1EB278(float);
extern void func_07C670(Object *, int);
extern void func_128570(Matrix *, CompactMatrix *, Matrix *);
extern void func_123BA8(CompactMatrix *, Matrix *);
extern Object *func_16B8D0(Vec3 *, const float *, int, unsigned int);

static __inline__ void start_fade(Object *object)
{
    object->state = 3;
    object->color = 0xFFFFFFFFU;
    object->flags |= 0x40;
}

void func_1C5D48(Object *object)
{
    BeaconState *state = object->beacon;
    Object *target;
    Vec3 spawn_position;

    if (object->state != 3) {
        object->active_ticks -= 1.0f;
        if (object->active_ticks <= 0.0f)
            start_fade(object);
    } else {
        if (state->fade == 0.0f) {
            func_07C670(object, 1);
            return;
        }
        state->fade -= 17.0f;
        if (state->fade < 0.0f)
            state->fade = 0.0f;
        object->color = (object->color & 0xFFFFFFU)
                      | (func_1EB278(state->fade) << 24);
    }

    target = state->target;
    if (target != 0) {
        if ((target->flags & 0xF) != 1) {
            object->state = 3;
            object->flags |= 0x40;
            object->color = 0xFFFFFFFFU;
            return;
        }
        if (target->model->class_flags->flags & 8) {
            func_128570(&object->transform, &state->local_matrix,
                        &target->transform);
            func_123BA8(&state->target_matrix, &state->target->transform);
        }
    }

    state->wave_delay -= 1.0f;
    if (state->wave_delay <= 0.0f) {
        state->wave_delay = 45.0f;
        spawn_position.x = object->transform.m[3][0] + object->transform.m[1][0] * 0.2f;
        spawn_position.y = object->transform.m[3][1] + object->transform.m[1][1] * 0.2f;
        spawn_position.z = object->transform.m[3][2] + object->transform.m[1][2] * 0.2f;
        switch (object->state) {
        case 0:
            func_16B8D0(&spawn_position, object->transform.m[2], 1, 0);
            object->state = 1;
            return;
        case 1:
            func_16B8D0(&spawn_position, object->transform.m[2], 2, 0);
            object->state = 2;
            return;
        case 2:
            func_16B8D0(&spawn_position, object->transform.m[2], 3, 0);
            object->state = 0;
            return;
        }
    }
}
