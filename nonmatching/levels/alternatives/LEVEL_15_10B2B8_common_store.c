/* LEVEL_15:0x10B2B8. Forms an orthogonal basis around a direction. */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 axis[3]; } Basis;

extern Basis D_002F3D68;
extern float sqrtf(float);
extern float fabsf(float);
extern void func_0EB788(float *out, float *matrix, float *v, int flag);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward,
                       Vec3 *reference_up, Vec3 *alternate);

static __inline__ void negate(Vec3 *out, const Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

void func_10B2B8(Basis *out, Vec3 *forward)
{
    Basis *reference = &D_002F3D68;
    Vec3 local;
    Vec3 *side;
    float inv, z;

    func_0EB788(&local.x, &reference->axis[0].x, &forward->x, 0);
    if (fabsf(local.z) > 0.9f) {
        Vec3 *third = &out->axis[2];
        func_0EB9C8(&out->axis[0], &out->axis[1], forward,
                    &reference->axis[1], &reference->axis[0]);
        third->x = forward->x;
        third->y = forward->y;
        z = forward->z;
    } else {
        if (fabsf(local.x) < fabsf(local.y)) {
            side = &out->axis[1];
            if (local.y < 0.0f)
                negate(side, forward);
            else
                *side = *forward;

            cross(&out->axis[0], &reference->axis[2], side);
            inv = 1.0f / sqrtf(out->axis[0].x * out->axis[0].x +
                               out->axis[0].y * out->axis[0].y +
                               out->axis[0].z * out->axis[0].z);
            out->axis[0].x = inv * out->axis[0].x;
            out->axis[0].z = inv * out->axis[0].z;
            out->axis[0].y = inv * out->axis[0].y;
        } else {
            if (0.0f < local.x)
                negate(&out->axis[0], forward);
            else
                out->axis[0] = *forward;

            side = &out->axis[1];
            cross(side, &out->axis[0], &reference->axis[2]);
            inv = 1.0f / sqrtf(side->x * side->x + side->y * side->y + side->z * side->z);
            side->x = inv * side->x;
            side->y = inv * side->y;
            side->z = inv * side->z;
        }
        out->axis[2].x = out->axis[0].y * side->z - out->axis[0].z * side->y;
        out->axis[2].y = out->axis[0].z * side->x - out->axis[0].x * side->z;
        z = out->axis[0].x * side->y - out->axis[0].y * side->x;
    }
    out->axis[2].z = z;
}

/* gnu-ee-trial-divpad, 2 linked USA placements. 904/920 bytes, 202 differing words, first difference +0x8.
 * Reopen when the following evidence is available.
 * Recover the retail prologue and branch-local vectors while keeping the shared z store.
 */
