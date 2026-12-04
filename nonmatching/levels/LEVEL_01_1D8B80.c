/* Retained reconstruction for LEVEL_01.REL [0x1D8B80, 0x1D8EC4).
 *
 * The gnu-ee-trial-divpad SN link emitted 836 of 836 bytes. 176 words differ. First
 * difference +0x0.
 *
 * Three GPR arguments. Seven segments are updated. Both normalizations keep the vector when
 * below the squared-length guard. Each bound ends before the following zero word.
 *
 * Divpad retains two named square-root calls, whose offsets still differ.
 *
 * The fixed-address source uses the Pokitaru helper and length-table bindings.
 *
 * Recover the original chain loop liveness and link the four moved helper roles and the per-
 * segment distance table at each placement.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x288];
    Vec3 velocity;
} Source;

typedef struct {
    Source *source;
} Work;

typedef struct {
    char pad00[0x58];
    Work *work;
} Owner;

struct Mover_1D8EC8 {
    float pos[3];
    float vel[3];
};

typedef struct {
    struct Mover_1D8EC8 mover;
    char pad18[0xc];
} Segment;

typedef struct {
    Owner *owner;
    char pad04[8];
    Segment segments[7];
} Chain;

extern char *func_03B410(char *object);
extern void func_0807B0(void *object, Vec3 *position, int a2, int a3);
extern void func_1D8EC8(struct Mover_1D8EC8 *mover, float *target, float *push);
extern void func_1D8FD8(Vec3 *position, Vec3 *origin, float length);
extern const float D_0022AD68[7];
extern float sqrtf(float);

static inline void normalize(Vec3 *vector)
{
    float length_sq = vector->x * vector->x + vector->y * vector->y +
                      vector->z * vector->z;

    if (!(length_sq < 2.384185791015625e-7f)) {
        float scale = 1.0f / sqrtf(length_sq);
        vector->x *= scale;
        vector->y *= scale;
        vector->z *= scale;
    }
}

void func_1D8B80(Chain *chain, const Vec3 *origin, void *target)
{
    Source *source = chain->owner->work->source;
    Vec3 axis, position, direction;
    float push[3], movement[3];
    float axial_speed;
    int i;

    if (source == 0)
        return;

    axis = *(Vec3 *)(func_03B410((char *)source) + 0x20);
    position = *origin;
    axial_speed = source->velocity.x * axis.x + source->velocity.y * axis.y +
                  source->velocity.z * axis.z;
    push[0] = axial_speed * axis.x;
    push[1] = axial_speed * axis.y;
    push[2] = axial_speed * axis.z;

    for (i = 0; i < 7; i++) {
        struct Mover_1D8EC8 *mover = &chain->segments[i].mover;

        if (target != 0) {
            func_0807B0(target, &direction, 0, 0);
            direction.x -= position.x;
            direction.y -= position.y;
            direction.z -= position.z;
            normalize(&direction);
            direction.x += axis.x;
            direction.y += axis.y;
            direction.z += axis.z;
            normalize(&direction);
        } else {
            direction = axis;
        }

        movement[0] = position.x + direction.x * D_0022AD68[i];
        movement[1] = position.y + direction.y * D_0022AD68[i];
        movement[2] = position.z + direction.z * D_0022AD68[i];
        func_1D8EC8(mover, movement, push);
        func_1D8FD8((Vec3 *)mover->pos, &position, D_0022AD68[i]);
        position.x = mover->pos[0];
        position.y = mover->pos[1];
        position.z = mover->pos[2];
    }
}
