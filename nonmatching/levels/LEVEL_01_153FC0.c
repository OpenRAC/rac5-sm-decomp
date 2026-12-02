/*
 * USA LEVEL_01.REL 0x153FC0 through 0x154248 (exclusive).
 * Pinned -O2 -G0 isolated link: 676 of 648 bytes by size,
 * 153 differing words, first differing word at +0x0.
 * Use accepted sibling 154620 to isolate the initial vector-copy and
 * conditional-normalization lowering.
 */
/* Allocates an effect record, or dispatches a fallback using its type. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned short field_00;
    unsigned short type;
    Vec3 point_a;
    Vec3 point_b;
    Vec3 point_c;
    Vec3 point_d;
    unsigned int field_34;
    unsigned int field_38;
} Effect;

typedef struct {
    unsigned int unused;
    unsigned int fallback;
    unsigned char rest[0x24];
} Definition;

extern Definition D_0021D3A0[];
extern char D_00391DBC[];
extern Effect *func_09FC18(int *, char *, int);
extern long long func_028290(void);
extern void func_04D610(unsigned int);
extern void func_121900(Vec3 *, float, float);
extern void func_151C20(Effect *, void *, Vec3 *, float, float);
extern int rand(void);
extern float fabsf(float);
extern float cosf(float);
extern float sqrtf(float);

static __inline__ float next_seed(float seed)
{
    float quotient = (float)(int)(seed * 7.826379260222893e-6f);

    return fabsf((seed - quotient * 127773.0f) * 16807.0f - quotient * 2836.0f);
}

void func_153FC0(int type, const Vec3 *d, void *context, const Vec3 *a,
                 const Vec3 *b, const Vec3 *c)
{
    int status[4];
    Effect *effect = func_09FC18(status, D_00391DBC, 1);

    if (status[0] == 0) {
        Definition *def = &D_0021D3A0[type];
        unsigned int fallback;
        if (func_028290() != 0)
            fallback = def->fallback << 2;
        else
            fallback = def->fallback;
        func_04D610(fallback);
    } else {
        Vec3 direction;
        float seed, next, angle, cosine, sine;

        effect->type = type;
        effect->field_34 = 0;
        effect->field_38 = 0;
        effect->point_a = *a;
        effect->point_b = *b;
        effect->point_c = *c;
        effect->point_d = *d;
        seed = (float)rand();
        next = next_seed(seed);
        func_121900(&direction, seed, next);
        angle = (next_seed(next) * 4.656612873077393e-10f) * 0.07499999552965164f + 0.05000000447034836f;
        cosine = cosf(angle);
        sine = sqrtf(1.0f - cosine * cosine);
        if (angle < 0.0f)
            sine = -sine;
        func_151C20(effect, context, &direction, sine, cosine);
    }
}
