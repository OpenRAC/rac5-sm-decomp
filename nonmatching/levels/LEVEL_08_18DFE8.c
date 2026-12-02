/* USA LEVEL_08_18DFE8, 2 December 2026.
 * gnu-ee-trial-divpad links 732/740 bytes with 181 differing words from +0x00.
 * Reopen with a measured planar-delta helper and its square-root call
 * boundary. The second square root intentionally consumes the distance.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 point;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Target;

typedef struct {
    char pad_00[0x18];
    float decay[11];
    unsigned char animation;
} State;

typedef struct Object Object;
struct Object {
    char pad_00[0x20];
    Vec3 forward;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[9];
    unsigned char mode;
    unsigned char emitted;
    char pad_47[0xD];
    void **context;
    State *state;
};

typedef struct {
    float scale[4];
} Movement;

typedef struct {
    float weights[4];
    unsigned char animations[3];
} AnimationTable;

extern Movement D_0026C6F8;
extern AnimationTable D_0026C728;

extern float sqrtf(float x);
extern void func_21FF38(void *p);
extern void func_034FD0(void *state, Object *object, void *table, float x, float y);
extern float func_084A18(void *object);
extern void func_1FA180(void *context, Object *object, Vec4 *position,
                        Object *owner, Vec3 *forward, float a, float b, float c);
extern int func_084A40(Object *object, int index);
extern void func_035958(float *motion, Object *object, unsigned char *animation,
                        float *scale, int table);
extern int func_18E4B8(Object *object);
extern void func_1FA760(void *context, Object *object, Vec4 *result, Vec3 *target);
extern void func_182F10(void *state, void *object, Vec4 *movement, int table, int flags);
extern void func_084C98(Object *object, unsigned int index, float blend,
                        int a, int b, float start);

void func_18DFE8(Object *object)
{
    State *state = object->state;
    void **context = object->context;
    Vec4 computed;
    Target *target;
    float dx, dz, distance, dot;

    func_21FF38(&state->decay);
    if (object->mode == 1) {
        return;
    }
    if (state->animation == 10) {
        func_034FD0(state, object, &D_0026C6F8, 0.0f, 0.0f);
        if (!object->emitted && func_084A18(object) >= 0.53333336f) {
            computed.w = 1.0f;
            computed.point.x = object->position.x + object->forward.x * 0.7f;
            computed.point.y = object->position.y + object->forward.y * 0.7f;
            computed.point.z = object->position.z + object->forward.z * 0.7f;
            func_1FA180(*context, object, &computed, object, &object->forward,
                        0.5f, 2.5f, 0.33333334f);
            object->emitted = 1;
        }
        if (func_084A40(object, 0)) {
            func_035958((float *)state, object, &state->animation,
                        D_0026C6F8.scale, (int)&D_0026C728);
        }
        return;
    }

    target = (Target *)func_18E4B8(object);
    if (object->mode == 1) {
        return;
    }
    func_1FA760(*context, object, &computed, &target->position);
    func_182F10(state, object, &computed, (int)&D_0026C6F8, 0);
    func_035958((float *)state, object, &state->animation,
                D_0026C6F8.scale, (int)&D_0026C728);
    dx = target->position.x - object->position.x;
    dz = target->position.z - object->position.z;
    distance = sqrtf(dx * dx + dz * dz);
    if (distance < 1.5625f) {
        dot = dx * object->forward.x + dz * object->forward.z;
        if (sqrtf(distance) * 0.8660254f <= dot) {
            state->animation = 10;
            func_084C98(object, 10, D_0026C728.weights[3], 0, 1, 0.0f);
            object->emitted = 0;
        }
    }
}
