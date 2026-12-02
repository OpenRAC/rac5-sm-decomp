/* USA LEVEL_01.REL:1BF288. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 852 of 848 bytes, 200 differing words. First byte at +0x0.
 * Reopen when the 0DC120 descriptor and its pointer inputs are recovered, so
 * the outgoing stack and live ranges can be checked.
 */

typedef struct { float x, y, z; } Vec3;
typedef struct { float x, y, z, w; } Vec4;
typedef struct { Vec4 axis[3], position; } Matrix;
typedef struct Spawn Spawn;
typedef struct {
    char pad_00[0x54];
    int *state;
} Object;
typedef struct {
    char pad_00[0x24];
    unsigned int tag;
    char pad_28[0x1c];
} Class;
typedef struct {
    char pad_00[0x34];
    Class *classes;
    unsigned int count;
} ClassRegistry;

extern const Vec3 D_00217E88;
extern ClassRegistry *D_00206D90;
extern Spawn *func_07C558(Class *entry, unsigned int key, const Matrix *matrix, int flags);
extern void func_1C0420(float scale, Spawn *spawn, Object *owner, int type);
extern void func_0DC120(float radius, float falloff, float duration, int player,
                       const Vec3 *origin, int target, int mode, int effect,
                       int flags, int attachment);
extern float sqrtf(float value);

static __inline__ void normalize_axis(Vec4 *axis)
{
    float squared = axis->x * axis->x + axis->y * axis->y + axis->z * axis->z;

    if (!(squared < 2.3841858e-7f)) {
        float inverse = 1.0f / sqrtf(squared);
        axis->x *= inverse;
        axis->z *= inverse;
        axis->y *= inverse;
    }
}

void func_1BF288(Object *owner, const Vec3 *origin, const Vec3 *target)
{
    Matrix matrix;
    Vec4 *side = &matrix.axis[0];
    Vec4 *up = &matrix.axis[1];
    Vec4 *forward = &matrix.axis[2];
    ClassRegistry *registry;
    Class *entry = 0;
    Spawn *spawn;
    int *state = owner->state;
    unsigned int i;

    forward->x = target->x - origin->x;
    forward->y = target->y - origin->y;
    forward->z = target->z - origin->z;
    normalize_axis(forward);

    side->x = D_00217E88.y * forward->z - D_00217E88.z * forward->y;
    side->y = D_00217E88.z * forward->x - D_00217E88.x * forward->z;
    side->z = D_00217E88.x * forward->y - D_00217E88.y * forward->x;
    normalize_axis(side);

    matrix.position.x = origin->x;
    matrix.position.y = origin->y;
    matrix.position.z = origin->z;
    up->x = forward->y * side->z - forward->z * side->y;
    up->y = forward->z * side->x - forward->x * side->z;
    up->z = forward->x * side->y - forward->y * side->x;
    matrix.position.w = 1.0f;
    side->w = 0.0f;
    up->w = 0.0f;
    forward->w = 0.0f;

    registry = D_00206D90;
    for (i = 0; i < registry->count; ++i) {
        if (registry->classes[i].tag == 0x702bf650u) {
            entry = &registry->classes[i];
            break;
        }
    }
    if (entry == 0)
        return;
    spawn = func_07C558(entry, 0, &matrix, 0xff);
    if (spawn != 0) {
        func_1C0420(7.5f, spawn, owner, *state);
        func_0DC120(2.0f, 0.0f, 0.083333336f, 0, origin, -1, 0, 7, 0, -1);
    }
}
