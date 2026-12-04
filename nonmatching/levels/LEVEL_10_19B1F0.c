/* USA LEVEL_10.REL [0x19B1F0, 0x19B420).
 * Isolated link with pinned (-quiet -O2 -G0), gnu-ee-trial and SN ld.
 * LEVEL_10: 560/560 linked bytes, 30 differing words,
 * first differing word +0x164.
 *
 * Retry: Recover the second matrix copy's alternating float allocation. The first differing word
 * is in the second copy.
 */

typedef struct Object Object;

typedef struct {
    char pad00[0x40];
    float transform[16];
    char pad80[0x40];
    Object *linkC0;
    Object *linkC4;
    Object *linkC8;
    Object *linkCC;
} State;

struct Object {
    float transform[16];
    char pad40[0x18];
    State *state;
    char pad5C[8];
    unsigned int flags;
};

extern int D_00238C90;
extern void func_07CCA0(Object *obj, int notify);
extern void func_19B898(Object *obj);
extern void func_19B9A0(Object *obj);
extern void func_124488(float *a, float *b, float *c, float x, float y, float z);
extern void func_123238(float *dst, float *left, float *right);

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

void func_19B1F0(Object *obj)
{
    State *state = obj->state;
    union {
        float values[16];
        float rows[4][4];
    } scale;
    float *translation;

    if (D_00238C90 >= 4) {
        func_07CCA0(obj, 1);
        return;
    }
    if (state->linkC4 != 0 && (state->linkC4->flags & 6))
        state->linkC4 = 0;
    if (state->linkC0 != 0 && (state->linkC0->flags & 6))
        state->linkC0 = 0;
    if (state->linkC8 != 0 && (state->linkC8->flags & 6))
        state->linkC8 = 0;
    if (state->linkCC != 0 && (state->linkCC->flags & 6))
        state->linkCC = 0;

    copyTransform(obj->transform, state->transform);
    func_19B898(obj);
    func_19B9A0(obj);
    copyTransform(state->transform, obj->transform);
    func_124488(scale.rows[0], scale.rows[1], scale.rows[2], 3.0f, 3.0f, 3.0f);
    scale.rows[2][3] = 0.0f;
    scale.rows[1][3] = 0.0f;
    scale.rows[0][3] = 0.0f;
    scale.rows[3][0] = 0.0f;
    translation = scale.rows[3];
    translation[3] = 1.0f;
    translation[2] = 0.0f;
    translation[1] = 0.0f;
    func_123238(obj->transform, scale.values, obj->transform);
}
