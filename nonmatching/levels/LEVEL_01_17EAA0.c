/*
 * USA LEVEL_01:0x17EAA0. Sends the existing effect request and optionally
 * appends a second request with a randomized direction in the input basis.
 *
 * The LEVEL_01 trial links 712 of 724 bytes. The first difference is +0x10.
 * Recover the three-vector basis construction and saved float lifetimes across the helper call.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad00[0x74];
    Vec3 alternate;
    Vec3 up;
} BasisSource;

typedef struct {
    unsigned char pad00[0xD8];
    int effectIndex;
} EffectState;

typedef struct {
    Vec3 first;
    Vec3 second;
    Vec3 forward;
} Basis;

extern char D_00396B10[];
extern int rand(void);
extern float sqrtf(float value);
extern float fabsf(float value);
extern void func_0F0178(unsigned int index, void *position);
extern void func_1270A0(Vec3 *first, Vec3 *second, Vec3 *forward, Vec3 *up,
                        Vec3 *alternate);
extern void func_1D3CB0(char *owner, const Vec3 *position, const Vec3 *direction);

static __inline__ float randomStep(float value)
{
    int quotient = (int)(value * 7.826379260222893e-6f);
    return fabsf((value - (float)quotient * 127773.0f) * 16807.0f
                 - (float)quotient * 2836.0f);
}

void func_17EAA0(BasisSource *object, Vec3 *position, Vec3 *forward,
                const EffectState *state, int allowRandom)
{
    if (state->effectIndex != -1) {
        func_0F0178(state->effectIndex, position);
    }
    if (allowRandom) {
        float seed = (float)rand();
        if (seed * 4.6566128730773926e-10f < 0.5f) {
            Basis basis;
            Vec3 direction;
            float x, y, z, inverse;

            func_1270A0(&basis.first, &basis.second, forward, &object->up,
                        &object->alternate);
            basis.forward.x = forward->x;
            basis.forward.y = forward->y;
            basis.forward.z = forward->z;

            seed = randomStep(seed);
            x = seed * 9.3132257461547852e-10f - 1.0f;
            seed = randomStep(seed);
            y = seed * 4.6566129424663316e-11f - 0.05f;
            seed = randomStep(seed);
            z = seed * 3.2596290107105308e-10f + 0.3f;
            inverse = 1.0f / sqrtf(x * x + y * y + z * z);
            direction.x = (x * basis.first.x + y * basis.second.x + z * basis.forward.x) * inverse;
            direction.y = (x * basis.first.y + y * basis.second.y + z * basis.forward.y) * inverse;
            direction.z = (x * basis.first.z + y * basis.second.z + z * basis.forward.z) * inverse;
            func_1D3CB0(D_00396B10, position, &direction);
        }
    }
}
