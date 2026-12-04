/* USA LEVEL_01.REL at 0x1481A0. Retained C candidate.
 * Pinned link: 376 of 392 bytes, 96 differing words, first at +0x0.
 * Reopen when this check is possible. Verify the transform argument types and the component-wise record copies.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0xF8];
    int selector;
} Owner;

typedef struct {
    Owner *owner;
    char pad_04[8];
    const void *matrix;
} State;

typedef struct {
    char pad_00[0x58];
    State *data;
} Obj;

extern const Vec4 D_0021CB10;
extern int func_024C98(int category, int item, int selector);
extern void func_126100(Vec4 *out, const void *matrix, const Vec4 *vector);

void func_1481A0(Obj *object, Vec4 *out, unsigned int *out_count, signed char mode)
{
    State *state = object->data;
    Vec4 input[2];
    unsigned int i;
    unsigned int count;

    if (func_024C98(2, 1, state->owner->selector)) {
        input[0] = D_0021CB10;
        input[1] = D_0021CB10;
        input[0].z += 0.2f;
        input[1].z -= 0.2f;
        count = 2;
    } else {
        input[0] = D_0021CB10;
        count = 1;
    }
    for (i = 0; i < count; ++i) {
        const void *matrix = mode == 1 && state->matrix ? state->matrix : object;
        func_126100(&out[i], matrix, &input[i]);
    }
    if (out_count)
        *out_count = count;
}
