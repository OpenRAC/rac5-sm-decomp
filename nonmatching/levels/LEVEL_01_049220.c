/* USA LEVEL_01.REL 0x049220, 676-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 640 bytes with 166 differing words,
 * first difference +0x0 in LEVEL_01.
 * Trace the vector temporaries and inspect the two conditional normalization
 * sites against the accepted 003040/003598 interfaces.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad0[0x30];
    Vec3 position;
    float position_w;
    char pad40[0x238];
    float previous_x, previous_y, previous_z;
    char pad284[0x6dc];
    long flags;
} Actor;

extern void func_03BE20(void *);
extern unsigned long long func_003598(void);
extern int func_003040(float, Vec3 *, const Vec3 *);
extern float sqrtf(float);
extern float fabsf(float);

void func_049220(Actor *actor, float unused, float probe)
{
    Vec3 point, offset, movement;
    float length_squared, inverse, along, limit, scale;
    const float epsilon = 2.384185791015625e-7f;
    const float max_length_squared = 0.040000003f;

    func_03BE20(actor);
    if (actor->flags >= 0 || func_003598() == 0 ||
        func_003040(probe, &point, &actor->position) == 0)
        return;

    offset.x = point.x - actor->position.x;
    offset.y = point.y - actor->position.y;
    offset.z = point.z - actor->position.z;
    movement.x = actor->position.x - actor->previous_x;
    movement.y = actor->position.y - actor->previous_y;
    movement.z = actor->position.z - actor->previous_z;
    length_squared = (offset.x * offset.x + offset.y * offset.y) + offset.z * offset.z;
    if (epsilon < length_squared) {
        inverse = 1.0f / sqrtf(length_squared);
        along = ((movement.x * inverse) * offset.x + (movement.y * inverse) * offset.y)
                + (movement.z * inverse) * offset.z;
        if (0.0f < along) {
            offset.x -= (inverse * offset.x) * along;
            offset.y -= (inverse * offset.y) * along;
            offset.z -= (inverse * offset.z) * along;
            length_squared = (offset.x * offset.x + offset.y * offset.y) + offset.z * offset.z;
        }
        limit = (movement.x * movement.x + movement.y * movement.y) + movement.z * movement.z;
        limit = ((limit + max_length_squared) - fabsf(max_length_squared - limit)) * 0.5f;
        if (limit < length_squared && epsilon < length_squared) {
            scale = sqrtf(limit / length_squared);
            offset.x *= scale;
            offset.y *= scale;
            offset.z *= scale;
        }
    }
    actor->position.x += offset.x;
    actor->position.y += offset.y;
    actor->position.z += offset.z;
}
