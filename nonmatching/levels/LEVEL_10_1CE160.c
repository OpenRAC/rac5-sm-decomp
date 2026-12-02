/* Provisional C reconstruction.
 * LEVEL_10.REL 0x1CE160 448/456 bytes, first differing word +0xC, 103 differing words.
 * Profile gnu-ee-trial-divpad, assembler gnu-ee-trial, -quiet -O2 -G0.
 * Recover the target-array count domain and revisit the frame. The division-padding route improves body size, and sqrtf still lands four bytes early.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Moby Moby;
typedef int (*Notify)(Moby *, int, int, const Vec3 *, const Vec4 *, Moby *, float);

typedef struct {
    char pad[0x20];
    Notify notify;
    unsigned int id;
} MobyType;

typedef struct {
    Moby *targets[0xC6 / 4];
    char padC4[2];
    unsigned char count;
    char padC7[5];
    Moby *origin;
} LocalState;

struct Moby {
    char pad00[0x30];
    Vec3 position;
    char pad3C[4];
    MobyType *type;
    unsigned char typeIndex;
    unsigned char state;
    char pad46[0x58 - 0x46];
    LocalState *data;
};

extern char D_00222D90[];
extern int D_00223780;
extern int func_027B98(void);
extern float sqrtf(float);

int func_1CE160(Moby *owner, Moby *target, const Vec3 *point)
{
    LocalState *state = owner->data;
    Vec4 direction;
    Vec3 position;
    float power, lengthSquared;
    int result;
    int mode;
    int variant;
    unsigned int id;

    if (owner->state == 2) {
        id = target->type->id;
        if (id == 0xC036BEB8U || id == 0x6513E0EDU) {
            return -1;
        }
    }
    variant = func_027B98();
    direction.x = target->position.x - state->origin->position.x;
    direction.y = 0.0f;
    direction.z = target->position.z - state->origin->position.z;
    direction.w = 0.0f;
    power = *(float *)(D_00222D90 + (D_00223780 - 1) * 64 + variant * 16 + 0x28);
    lengthSquared = direction.x * direction.x + direction.z * direction.z;
    if (!(lengthSquared < 2.384185791015625e-7f)) {
        float inverse = 1.0f / sqrtf(lengthSquared);
        direction.x *= inverse;
        direction.z *= inverse;
    }
    position.x = point->x;
    position.y = point->y;
    position.z = point->z;
    mode = owner->state == 1 ? 1 : 2;
    result = target->type->notify(target, mode, 1, &position, &direction, state->origin, power);
    state->targets[state->count] = target;
    state->count++;
    return result;
}
