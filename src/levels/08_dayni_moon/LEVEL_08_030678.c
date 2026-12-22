/* RAC5 role
 * Symbol: func_030678
 * Name: StepAlongPathByMode
 * Kind: descriptive
 * Subsystem: Movement / Path following
 * Confidence: high
 * Behavior: Updates the radius of a path follower with func_030338, scales
 *   the forward direction of the actor by the stored radius and moves the
 *   actor by that vector with func_030720. Returns the result code of the
 *   move.
 * Evidence: func_030720 selects the kind of step from the mode byte of the
 *   path record. The direction is read at 0x20 of the actor and the scale at
 *   0x1C of the record, the value that func_030338 moves with a damped spring.
 *   Several callers test the result.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x030678; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x030678 */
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

extern void func_030338(void *out, float *state, float *other,
                         unsigned int flags);
extern int func_030720(void *out, void *actor, Vec3 *offset,
                        float *other, unsigned int flags, float amount);

int func_030678(float amount, char *out, char *actor, float *other,
                 unsigned int flags)
{
    Vec3 offset;
    float scale;

    func_030338(out, (float *)(actor + 0x30), other, flags);
    copy_vec3(&offset, (const Vec3 *)(actor + 0x20));
    scale = *(float *)(out + 0x1C);
    offset.x *= scale;
    offset.y *= scale;
    offset.z *= scale;
    return func_030720(out, actor, &offset, other, flags, amount);
}
