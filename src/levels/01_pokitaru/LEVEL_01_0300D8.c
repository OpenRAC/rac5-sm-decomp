/* RAC5 role
 * Symbol: func_0300D8
 * Name: StepAlongPathForward
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: high
 * Behavior: Updates the radius of a path follower with func_02FB28, scales
 *   the forward direction of the actor by the stored radius and moves the
 *   actor by that vector with func_030180. Returns the result code of the
 *   move.
 * Evidence: The direction is read at 0x20 of the actor and the scale at 0x1C
 *   of the path record. func_02FB28 moves that value with a damped spring and
 *   func_030180 moves the actor inside its corridor. Two callers test the
 *   result.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0300D8; 10 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0300D8 */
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

extern void func_02FB28(void *out, float *state, float *other,
                         unsigned int flags);
extern int func_030180(void *out, void *actor, Vec3 *offset, float *other, unsigned int flags, float amount);

int func_0300D8(float amount, char *out, char *actor, float *other,
                 unsigned int flags)
{
    Vec3 offset;
    float scale;

    func_02FB28(out, (float *)(actor + 0x30), other, flags);
    copy_vec3(&offset, (const Vec3 *)(actor + 0x20));
    scale = *(float *)(out + 0x1C);
    offset.x *= scale;
    offset.y *= scale;
    offset.z *= scale;
    return func_030180(out, actor, &offset, other, flags, amount);
}
