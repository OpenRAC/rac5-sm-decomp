/* USA LEVEL_21.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_002A20.c
   (LEVEL_16.REL 0x002A20), placed at 0x002980..+476. Calls and data
   use this module's local addresses; the comments below describe the original. */
/* LEVEL_16:0x002A20 -- runs the per-frame update sequence, sweeping a heading offset until a stop condition. */
typedef struct {
    char pad0[0xA0];
    float f0;
    char pad1[0x4];
    float base;
    char pad2[0x1C];
    float f1;
    char pad3[0x1FC];
    int state;
} Glob;

extern Glob *D_00143EBC;
extern int D_00143EC0;
extern float D_00143EC4;

extern void func_003158(int a, int b, float x, float y);
extern void func_003390(float x, int a, float y, int b);
extern void func_003768(void);
extern void func_003988(void);
extern void func_004140(void);
extern void func_004680(void);
extern void func_004830(void);
extern void func_003BF0(void);
extern void func_005CB8(void);
extern void func_005A40(void);
extern int func_006D00(float f);
extern void func_007738(void);
extern void func_008DC8(void);
extern void func_009E78(void);
extern void func_009100(void);
extern void func_00A218(void);
extern void func_00A250(void);
extern void func_00A960(void);

Glob *func_002A20(void)
{
    int i = 0;
    float base = D_00143EBC->base;
    float a;
    float t;

    for (;;) {
        t = D_00143EBC->f0;
        func_003768();
        func_003988();
        func_004140();
        func_004680();
        func_004830();
        func_003BF0();
        func_005CB8();
        func_005A40();
        if (i >= D_00143EC0) {
            D_00143EBC->state = 5;
            break;
        }
        if (func_006D00(t)) {
            break;
        }
        a = (base - 3.1415927f) + (1.0f - 2.0f * (float)(i & 1)) * D_00143EC4 * (float)(i >> 1);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        i++;
        func_003158(1000, 3, a, 0.0f);
        func_003390(D_00143EBC->f1, 1000, 0.0f, 3);
    }
    func_007738();
    func_008DC8();
    func_009E78();
    func_009100();
    func_00A218();
    func_00A250();
    func_00A960();
    return D_00143EBC;
}
