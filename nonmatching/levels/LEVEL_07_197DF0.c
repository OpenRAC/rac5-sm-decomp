/* USA LEVEL_07_197DF0, 2 December 2026.
 * pinned links 936/976 bytes with 240 differing words from +0x00.
 * Reopen with an accepted grid update that corroborates the saved world
 * position and the aligned bounds lifetime across collision queries.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Transform;

typedef struct Link Link;
struct Link {
    Link *next;
    char pad_04[0x10];
    Link **owner_slot;
};

typedef struct {
    Link *next;
    char pad_04[0xB];
    unsigned char grid;
    void *collision;
    Link **owner_slot;
    float angular_step;
    float accumulated_angle;
    Vec3 axis;
} State;

typedef struct {
    Transform *primary;
    Transform *base;
} References;

typedef struct {
    Transform transform;
    char pad_40[5];
    unsigned char mode;
    char pad_46[0xE];
    References *references;
    State *state;
} Object;

typedef struct {
    char fields[0x68];
} Grid;

extern Grid D_00244FF8[];
typedef struct {
    char pad_00[0xAA4];
    Vec3 movement;
} GameState;

extern GameState D_0024AA40;
extern long long func_1983A8(Object *object);
extern void func_1983F0(Object *object);
extern void func_127410(void *rotation, float *axis, float step);
extern void func_1289F8(float *out, float *matrix, float *rotation);
extern int func_083F28(void *lo, void *hi, void *collision);
extern void func_0973F8(Grid *grid, State *state, Vec3 *lo, Vec3 *hi, unsigned int flags);

static __inline__ void RestoreLink(State *state)
{
    if (state->owner_slot != 0) {
        *state->owner_slot = state->next;
        if (state->next != 0) {
            state->next->owner_slot = state->owner_slot;
        }
        state->owner_slot = 0;
    }
}

static __inline__ void CopyTransform(Transform *out, Transform *in)
{
    out->m[8] = in->m[8];
    out->m[9] = in->m[9];
    out->m[10] = in->m[10];
    out->m[11] = in->m[11];
    out->m[0] = in->m[0];
    out->m[1] = in->m[1];
    out->m[2] = in->m[2];
    out->m[3] = in->m[3];
    out->m[4] = in->m[4];
    out->m[5] = in->m[5];
    out->m[6] = in->m[6];
    out->m[7] = in->m[7];
    out->m[12] = in->m[12];
    out->m[13] = in->m[13];
    out->m[14] = in->m[14];
    out->m[15] = in->m[15];
}

void func_197DF0(Object *object)
{
    References *references = object->references;
    State *state = object->state;
    Transform *primary = references->primary;
    Transform *base;
    float rotation[9];
    Vec3 previous;
    Vec3 lo, hi;
    long long active;
    int grid;

    if (object->mode == 0) {
        if (func_1983A8(object)) {
            func_1983F0(object);
        }
    } else if (object->mode == 2 && !func_1983A8(object)) {
        func_1983F0(object);
    }
    active = func_1983A8(object);
    previous.x = primary->m[12];
    previous.y = primary->m[13];
    previous.z = primary->m[14];
    state->angular_step += 0.003f;
    if (state->angular_step > 0.030000001f) {
        state->angular_step = 0.030000001f;
    }
    state->accumulated_angle += state->angular_step;
    if (state->accumulated_angle > 0.0f) {
        object->mode = active ? 2 : 0;
        state->axis.x = -state->axis.x;
        state->angular_step = -(state->angular_step - state->accumulated_angle);
        state->axis.y = -state->axis.y;
        state->axis.z = -state->axis.z;
        state->accumulated_angle = 0.0f;
    }
    func_127410(rotation, &state->axis.x, state->angular_step);
    func_1289F8(primary->m, primary->m, rotation);
    base = references->base;
    func_127410(rotation, &state->axis.x, state->angular_step * 0.1f);
    func_1289F8(base->m, base->m, rotation);
    primary->m[12] = base->m[12] + base->m[4] * 16.5f;
    primary->m[13] = base->m[13] + base->m[5] * 16.5f;
    primary->m[14] = base->m[14] + base->m[6] * 16.5f;
    if (active) {
        D_0024AA40.movement.x = primary->m[12] - previous.x;
        D_0024AA40.movement.y = primary->m[13] - previous.y;
        D_0024AA40.movement.z = primary->m[14] - previous.z;
    }
    CopyTransform(&object->transform, primary);
    if (func_083F28(&lo, &hi, state->collision)) {
        grid = hi.x - lo.x > 8.0f || hi.z - lo.z > 8.0f;
        RestoreLink(state);
        state->grid = grid;
        func_0973F8(&D_00244FF8[grid], state, &lo, &hi, 0x681);
    } else {
        RestoreLink(state);
    }
}
