/* LEVEL_03.REL 0x093B88. Isolated pinned link gives 296/320 bytes and 76
 * differing words from +0x4. Material scrolling registration checks the two
 * rates at 0x9c and 0xa0 for each 0x3c entry and appends at most 64
 * records. The adjacent accepted scrolling update corroborates the counter
 * and table. Recover the original iteration cursor and the double constant
 * expansion.
 */
struct MaterialAnimation {
    char prefix[0x2c];
    float u;
    float v;
    char suffix[8];
};

struct Material {
    char prefix[0x6c];
    unsigned int count;
    struct MaterialAnimation animation[2];
};

extern unsigned int D_0020EA4C;
extern void *D_002B2FC0[];
extern double func_2039D0(float);
extern int func_203500(double, double);
extern double func_202F70(double, double);

static __inline__ double magnitude(double value)
{
    if (func_203500(value, 0.0) < 0)
        value = func_202F70(0.0, value);
    return value;
}

void func_093B88(struct Material *material)
{
    unsigned int i;
    int animated = 0;
    struct MaterialAnimation *animation = material->animation;
    unsigned int count = material->count;

    i = 0;
    if (count != 0) {
        do {
            if (func_203500(magnitude(func_2039D0(animation->u)), (double)0.00001f) > 0 ||
                func_203500(magnitude(func_2039D0(animation->v)), (double)0.00001f) > 0)
                animated = 1;
            ++i;
            ++animation;
        } while (i < count);
    }

    if (animated && D_0020EA4C < 64) {
        unsigned int index = D_0020EA4C;
        D_0020EA4C = index + 1;
        D_002B2FC0[index] = material;
    }
}
