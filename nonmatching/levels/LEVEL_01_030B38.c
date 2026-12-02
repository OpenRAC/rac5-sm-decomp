/* USA LEVEL_01.REL:0x030B38, retained C.
 * Representative link under pinned/gnu-ee-trial -O2 -G0, 368/420 bytes, 105 differing words, first difference +0x0.
 * Isolated links reproduced the complete body at 0/4 placements.
 * Reopen: Recover the original saved position representation and the sqrtf fallback site, then establish the tail ownership and accepted caller's flag contract.
 * No matching credit.
 */
typedef struct {
    unsigned char b0, b1, b2, b3;
} Bytes;

typedef struct {
    float direction[3];
    unsigned char pad0c[0x14];
    float damped[3];
    unsigned char pad2c[4];
    float position[4];
} Actor;

typedef struct {
    unsigned char pad00[8];
    float velocityX;
    float velocityZ;
    unsigned char pad10[0xc];
    float field1c;
    int field20;
    int field24;
} Steering;

typedef struct {
    unsigned char pad00[0xc];
    float values[7];
} Constants;

extern int func_02FFC0(Steering *, void *, float *, Bytes, unsigned long);
extern char *func_01A2D0(void);
extern void func_013878(Actor *, float *, float *, float *, float *);

int func_030B38(Steering *steering, Actor *actor, Constants *context,
                 Bytes color, unsigned long flags)
{
    float oldX;
    float oldZ;
    float direction[3];
    int state;

    oldX = actor->position[0];
    oldZ = actor->position[2];
    state = func_02FFC0(steering, actor, (float *)context, color, flags);
    if (state == 0) {
        float *target = (float *)func_01A2D0();
        float lengthSquared;

        direction[0] = target[0] - actor->position[0];
        direction[1] = 0.0f;
        direction[2] = target[2] - actor->position[2];
        lengthSquared = direction[0] * direction[0] + direction[2] * direction[2];
        if (!(lengthSquared < 2.384185791015625e-7f)) {
            float scale = 1.0f / __builtin_sqrtf(lengthSquared);
            direction[0] *= scale;
            direction[2] *= scale;
        }
        func_013878(actor, &steering->velocityX, &steering->velocityZ, direction,
                    context->values);
        return 0;
    }
    if (state == 2) {
        float dx = oldX - actor->position[0];
        float dz = oldZ - actor->position[2];
        return dx * dx + dz * dz <= 0.09f;
    }
    return 0;
}
