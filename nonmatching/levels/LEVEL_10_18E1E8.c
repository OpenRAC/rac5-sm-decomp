/* USA LEVEL_10.REL [0x18E1E8, 0x18E47C).
 * Isolated link with gnu-ee-trial-divpad (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_10: 656/660 linked bytes, 159 differing words,
 * first differing word +0x10.
 *
 * Retry: Recover the transform and random-value lifetimes across the pointer selection and
 * compare the call sites.
 */

typedef struct {
    float transform[16];
    char pad40[0x14];
    unsigned int *links;
    struct LightState *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xE];
    unsigned char drawMode;
    unsigned char updateMode;
    unsigned int stateBits;
} LightObject;

typedef struct LightState {
    float transform[16];
    float reference[16];
    float position[3];
    float yawStep;
    float pitchStep;
    float f94;
    float f98;
    float f9C;
    float fA0;
} LightState;

extern unsigned char *D_0020F9F4;
extern float D_00220D40[16];
extern float D_0022C6E8[3];
extern int rand(void);

static __inline__ void copyTransform(float *dst, const float *src)
{
    dst[8] = src[8];
    dst[9] = src[9];
    dst[10] = src[10];
    dst[11] = src[11];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[12] = src[12];
    dst[13] = src[13];
    dst[14] = src[14];
    dst[15] = src[15];
}

int func_18E1E8(LightObject *obj)
{
    unsigned int *links;
    unsigned char *target;
    LightState *state;
    float randomScale = 4.6566129e-10f;
    float yaw = 0.17453294f;
    float pitch = 0.104719765f;

    obj->stateBits = (obj->stateBits & 0xFFF0FFFFu) | 0x10000u;
    links = obj->links;
    if (links[0] != 0) {
        target = D_0020F9F4 + links[0];
        if (*(void **)(target + 0x40) != 0)
            links[0] = (unsigned int)target;
        else
            links[0] = 0;
    }
    if (links[1] != 0)
        links[1] = (unsigned int)(D_0020F9F4 + links[1]);
    if (links[0] == 0 || links[1] == 0)
        obj->flags |= 0x10;

    state = obj->state;
    copyTransform(state->transform, obj->transform);
    copyTransform(state->reference, D_00220D40);
    state->position[0] = D_0022C6E8[0];
    state->position[1] = D_0022C6E8[1];
    state->position[2] = D_0022C6E8[2];
    state->yawStep = (float)rand() * randomScale * yaw + yaw;
    state->pitchStep = (float)rand() * randomScale * pitch + pitch;
    state->f94 = 0.0f;
    state->f98 = 1.0f;
    state->f9C = 0.0f;
    state->fA0 = 0.0f;
    obj->drawMode = 0x18;
    obj->updateMode = 0x60;
    obj->flags |= 0x800020u;
    return 1;
}
