/* RAC5 role
 * Symbol: func_030820
 * Name: StepAlongPathForward
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: high
 * Behavior: Updates the radius of a path follower with func_030380, scales
 *   the forward direction of the actor by the stored radius and moves the
 *   actor by that vector with func_0308C8. Returns the result code of the
 *   move.
 * Evidence: The direction is read at 0x20 of the actor and the scale at 0x1C
 *   of the path record. func_030380 moves that value with a damped spring and
 *   func_0308C8 moves the actor inside its corridor. Two callers test the
 *   result.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x030820; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x030820 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

static inline void copy_vec3(Vec3 *dst, const Vec3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

extern void func_030380(void *out, float *state, float *other,
                         unsigned int flags);
extern int func_0308C8(void *out, void *actor, Vec3 *offset, float *other, unsigned int flags, float amount);

int func_030820(float amount, char *out, char *actor, float *other,
                 unsigned int flags)
{
    Vec3 offset;
    float scale;

    func_030380(out, (float *)(actor + 0x30), other, flags);
    copy_vec3(&offset, (const Vec3 *)(actor + 0x20));
    scale = *(float *)(out + 0x1C);
    offset.x *= scale;
    offset.y *= scale;
    offset.z *= scale;
    return func_0308C8(out, actor, &offset, other, flags, amount);
}
