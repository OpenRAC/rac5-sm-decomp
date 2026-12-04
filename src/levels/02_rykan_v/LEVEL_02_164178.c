/* Update BuryBlossom's registered pose quaternion from its stored angle. */
typedef struct {
    float orientation[4];
    unsigned char reserved_10[0x34];
    float angle;
} BuryBlossomState;

typedef struct {
    unsigned char reserved_00[0x58];
    BuryBlossomState *state;
} BuryBlossomActor;

extern float D_0022CE18[4];
extern void func_129408(float *orientation, float *axis, float angle);

void func_164178(BuryBlossomActor *actor)
{
    BuryBlossomState *state = actor->state;

    func_129408(state->orientation, D_0022CE18, state->angle);
}
