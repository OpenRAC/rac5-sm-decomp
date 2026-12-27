/* RAC5 role
 * Symbol: func_059230
 * Name: UpdateSwingControls
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: medium
 * Behavior: Convert digital input into a heading when both stick axes are near zero.
 *   Update the swing and camera settings and advance the linked part's green pulse by
 *   1/50 per call.
 * Evidence: ComputeStickDirection uses the synthesized axes. RunPendingTransition
 *   precedes UpdateSwingState. func_0595F0 varies the green channel over a repeating
 *   phase.
 * Scope: SCES_550.19, LEVEL_22.REL + 0x059350
 */
typedef struct {
    char pad0[0xC0];
    float c0[4];
    float d0;
    unsigned int mode;
    char padD8[4];
    float dc;
    float e0;
} Actor;

extern int func_079670(unsigned int m);
extern int func_0796A8(unsigned int m);
extern void func_03DCC0(Actor *a, float x, float y, float *p);
extern void func_059CA8(Actor *a);
extern void func_059820(Actor *a);
extern void func_059688(Actor *a);
extern void func_003468(int a, float x, float y, int b);
extern void func_003498(int a, float x, float y, int b);
extern void func_003608(int a, float x, float y, int b);
extern void func_003800(float a, float b, float c, float d, float e, float f, float g, float h,
                        float i, float j, float k, float l, float m, float n, float o, float p,
                        float q, float r, float s);
extern void func_0595F0(void *p, void *q, float f);
extern char D_0018AD98[];

static inline int Near(float v)
{
    return __builtin_fabsf(v) <= 0.009999999776482582f;
}

void func_059230(Actor *a)
{
    float one;
    float k;

    if ((*(long long *)&a->d0 & 0x5000000000LL) || func_079670(a->mode) || func_0796A8(a->mode)) {
        if ((unsigned char)Near(a->dc) && (unsigned char)Near(a->e0)) {
            a->d0 = 1.0f;
            if (a->mode & 0x10)
                a->e0 = 1.0f;
            else if (a->mode & 0x40)
                a->e0 = -1.0f;
            if (func_079670(a->mode))
                a->dc = 1.0f;
            else if (func_0796A8(a->mode))
                a->dc = -1.0f;
            func_03DCC0(a, a->dc, a->e0, a->c0);
        }
    }
    one = 1.0f;
    func_059CA8(a);
    k = 0.30000001192092896f;
    func_059820(a);
    func_059688(a);
    *(float *)((char *)a + 0xFB0) = 0.4000000059604645f;
    func_003468(0, 3.0f, one, 2);
    func_003498(0, 0.699999988079071f, one, 2);
    func_003608(0, k, one, 2);
    func_003800(0.20000000298023224f, 0.5f, 0.20000000298023224f, 0.0f,
                -0.15000000596046448f, 0.20000000298023224f, 0.05000000074505806f, 0.49000000953674316f,
                one, 0.6000000238418579f, 0.48f, k,
                0.0f, 0.0f, 0.5f, 0.05000000074505806f,
                1.2000000476837158f, one, 0.10000000149011612f);
    if (*(char **)((char *)a + 0x59C))
        func_0595F0(*(char **)((char *)a + 0x59C) + 0x6C, D_0018AD98, (1.0f / 50.0f));
}
