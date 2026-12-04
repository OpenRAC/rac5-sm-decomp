/* Retained reconstruction for LEVEL_02.REL [0x013A90, 0x013D58).
 *
 * The gnu-ee-trial-divpad SN link emitted 636 of 712 bytes. 176 words differ. First
 * difference +0x0.
 *
 * Five GPR arguments. Existing callers can alias the two velocity pointers. The near-
 * opposite rotation path keeps Y.
 *
 * Trailing work is outside the bounded return.
 *
 * Recover the signed step-selection idiom and retest the distinct time-step reload. Local
 * delta-time and rotation bindings differ by module.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 sideways;
    unsigned char pad0c[0x14];
    Vec3 forward;
} Basis;

typedef struct {
    float stiffness;
    float damping;
    float cap;
} Spring;

extern float D_00203F1C;
extern void func_12A450(Vec3 *, const Vec3 *, float);
extern float sqrtf(float);

#define UPDATE_AXIS(axis, velocity, goal) \
    do { \
        int steps = (int)(D_00203F1C * 59.998802185f); \
        float cap = spring->cap; \
        float damping = spring->damping; \
        float stiffness = spring->stiffness; \
        if (steps > 2) \
            steps = 2; \
        while (steps > 0) { \
            *velocity = ((goal) - basis->forward.axis) * stiffness - *velocity * damping; \
            if (*velocity > cap) \
                *velocity = cap; \
            else if (*velocity < -cap) \
                *velocity = -cap; \
            basis->forward.axis += *velocity; \
            --steps; \
        } \
    } while (0)

void func_013A90(Basis *basis, float *velocity_x, float *velocity_z,
                 const Vec3 *target, const Spring *spring)
{
    float target_x = target->x;
    float dot = (basis->forward.x * target_x + basis->forward.y * target->y) +
                basis->forward.z * target->z;

    if (dot < -0.7f || __builtin_fabsf(dot - (-0.7f)) <= 0.01f) {
        func_12A450(&basis->forward, &basis->forward, 0.251327425f);
    } else {
        float target_z;
        float len_squared;

        UPDATE_AXIS(x, velocity_x, target_x);
        basis->forward.y = 0.0f;
        target_z = target->z;
        UPDATE_AXIS(z, velocity_z, target_z);

        len_squared = basis->forward.x * basis->forward.x +
                      basis->forward.z * basis->forward.z;
        if (!(len_squared < 2.384185791015625e-7f)) {
            float inv_length = 1.0f / sqrtf(len_squared);
            basis->forward.x = inv_length * basis->forward.x;
            basis->forward.z = inv_length * basis->forward.z;
        }
    }

    basis->sideways.x = basis->forward.z;
    basis->sideways.y = 0.0f;
    basis->sideways.z = -basis->forward.x;
}
