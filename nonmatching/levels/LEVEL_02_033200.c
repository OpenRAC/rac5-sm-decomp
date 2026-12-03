/* USA LEVEL_02.REL:0x033200, retained 260-byte C attempt (3 December 2026); no matching credit.
 * Pinned route: 272 bytes, 24/65 equal words. Retail enters its loop by
 * jumping to the second call: the first call's copied exit test is cross-
 * jumped with the loop tail, which needs nothing between them; here a hoisted
 * copy of the second argument's address sits in between.
 * Reopen with a source that keeps the stack-buffer address unhoisted while the
 * first argument stays in a saved register.
 */
struct L2Entry {
    float v[4];
};

struct L2Src {
    int a;
    float *vec;
    int b;
    int c;
    int d;
    unsigned short count;
};

struct L2Set {
    int a;
    struct L2Entry *base;
};

struct L2Ctx {
    int pad[6];
    struct L2Src *src;
    struct L2Set *set;
};

extern void func_1214B0(float *x, float *y, struct L2Entry *e);

void func_033200(float *out, struct L2Ctx *ctx)
{
    float a[4];
    float b[4];
    struct L2Src *src;
    struct L2Set *set;
    float *v;
    unsigned int i;

    src = ctx->src;
    set = ctx->set;

    v = src->vec;
    a[0] = v[0];
    a[1] = v[1];
    a[2] = v[2];
    v = src->vec;
    b[0] = v[0];
    b[1] = v[1];
    b[2] = v[2];
    func_1214B0(a, b, set->base);
    for (i = 1; i < src->count; i++) {
        func_1214B0(a, b, (struct L2Entry *)src->vec + i);
        func_1214B0(a, b, set->base + i);
    }
    out[0] = a[0];
    out[1] = a[2];
    out[2] = b[0];
    out[3] = b[2];
}
