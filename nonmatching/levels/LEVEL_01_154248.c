/* LEVEL_01:0x154248 -- allocate an effect record and initialize its
   orientation and position from a transform and two random values. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    short state, type;
    Vec3 up, left, forward, position;
    int word34;
    void *link;
} Effect;

typedef struct {
    int type;
    unsigned int bytes;
    char pad08[0x24];
} Definition;

extern char D_00391DBC[];
extern Definition D_0021D3A0[];
extern Effect *func_09FC18(int *out, char *name, int count);
extern long long func_028290(void);
extern void func_04D610(int bytes);
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float x);
extern float fabsf(float x);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *out, Mat4 *matrix, Vec3 *input)
    __asm__("func_125D40");
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(Vec3 *up, Vec3 *left, Vec3 *forward)
    __asm__("func_127598");
extern void func_121900(float *out, float first, float second);
extern void func_151C20(Effect *effect, void *forward, void *direction, float sine, float cosine);

static __inline__ float NextValue(float value)
{
    float quotient = (float)(int)(value * 7.826379260222893e-6f);
    return fabsf((value - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

void func_154248(int type, int transform_address)
{
    Mat4 *transform = (Mat4 *)transform_address;
    int allocated[4];
    Effect *effect = func_09FC18(allocated, D_00391DBC, 1);
    Vec3 aim __attribute__((aligned(16)));
    Vec3 forward __attribute__((aligned(16)));
    float direction[4];
    float seed, next, last, inverse, angle, cosine, sine;

    if (allocated[0] == 0) {
        Definition *entry = &D_0021D3A0[type];
        unsigned int bytes;

        if (func_028290() != 0)
            bytes = entry->bytes << 2;
        else
            bytes = entry->bytes;
        func_04D610(bytes);
        return;
    }

    effect->type = type;
    effect->word34 = 0;
    effect->link = 0;
    seed = (float)rand();
    aim.x = seed * 6.23986140535493e-11f - 0.06700000166893005f;
    next = NextValue(seed);
    aim.y = next * 2.3283062977608182e-11f + 0.10000000894069672f;
    last = NextValue(next);
    aim.z = last * 6.23986140535493e-11f - 0.06700000166893005f;
    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&forward, transform, &aim);
    inverse = 1.0f / sqrtf(forward.x * forward.x + forward.y * forward.y + forward.z * forward.z);
    effect->forward.x = inverse * forward.x;
    effect->forward.y = inverse * forward.y;
    effect->forward.z = inverse * forward.z;
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&effect->up, &effect->left, &effect->forward);
    effect->position.x = transform->m[12] + forward.x * 0.15f;
    effect->position.y = transform->m[13] + forward.y * 0.5f;
    effect->position.z = transform->m[14] + forward.z * 0.15f;

    seed = (float)rand();
    next = NextValue(seed);
    last = NextValue(next);
    func_121900(direction, seed, next);
    angle = last * 4.656612873077393e-10f * 0.07499999552965164f + 0.05000000447034836f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f)
        sine = -sine;
    func_151C20(effect, &forward, direction, sine, cosine);
}

/* Isolated link at LEVEL_01.REL 0x154248 with gnu-ee-trial-divpad / gnu-ee-trial:
 * 980 of 980 bytes, 223 differing words, first at +0x0.
 * Reconstruct the common vector and stack layout used by adjacent 154620 and
 * independently reconcile the 154E00 address-carrier contract before trying
 * another route.
 */
