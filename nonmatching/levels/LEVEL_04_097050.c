/* LEVEL_04.REL 0x097050. Isolated pinned link gives 296/320 bytes and 76
 * differing words from +0x4. Material scrolling registration uses the
 * Metalis double helpers and the counter and table used by the adjacent
 * accepted update. Recover the original iteration cursor and the double
 * constant expansion.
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

extern unsigned int D_0020F88C;
extern void *D_002B2940[];
extern double func_204500(float);
extern int func_204030(double, double);
extern double func_203AA0(double, double);

static __inline__ double magnitude(double value)
{
    if (func_204030(value, 0.0) < 0)
        value = func_203AA0(0.0, value);
    return value;
}

void func_097050(struct Material *material)
{
    unsigned int i;
    int animated = 0;
    struct MaterialAnimation *animation = material->animation;
    unsigned int count = material->count;

    i = 0;
    if (count != 0) {
        do {
            if (func_204030(magnitude(func_204500(animation->u)), (double)0.00001f) > 0 ||
                func_204030(magnitude(func_204500(animation->v)), (double)0.00001f) > 0)
                animated = 1;
            ++i;
            ++animation;
        } while (i < count);
    }

    if (animated && D_0020F88C < 64) {
        unsigned int index = D_0020F88C;
        D_0020F88C = index + 1;
        D_002B2940[index] = material;
    }
}
