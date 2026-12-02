/* USA LEVEL_01.REL:0x0146C0, retained C.
 * Representative link under gnu-ee-trial-divpad/gnu-ee-trial -O2 -G0, 336/336 bytes, 16 differing words, first difference +0x34.
 * Isolated links reproduced the complete body at 0/8 placements.
 * Reopen: Recover the distinct square-root result and reciprocal lifetimes and the X/Z store order under divpad, keeping the exact prefix and existing sqrtf call site.
 * No matching credit.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad00[0x20];
    Vec3 forward;
    unsigned char pad2c[4];
    Vec3 position;
} Object;

static __inline__ void subtract(Vec3 *out, const Vec3 *left, const Vec3 *right)
{
    out->x = left->x - right->x;
    out->y = left->y - right->y;
    out->z = left->z - right->z;
}

void func_0146C0(Vec3 *out, const Object *object, const Vec3 *position,
                 const Vec3 *direction, const Object *target)
{
    if (direction != 0) {
        out->x = -direction->x;
        out->y = -direction->y;
        out->z = -direction->z;
    } else if (position != 0) {
        subtract(out, position, &object->position);
    } else if (target != 0) {
        float lengthSquared;
        subtract(out, &target->position, &object->position);
        lengthSquared = out->x * out->x + out->z * out->z;
        if (!(lengthSquared < 0x1p-22f)) {
            float scale = 1.0f / __builtin_sqrtf(lengthSquared);
            out->x = scale * out->x;
            out->z = scale * out->z;
        }
    } else {
        out->x = object->forward.x;
        out->z = object->forward.z;
        out->y = 0.0f;
    }
}
