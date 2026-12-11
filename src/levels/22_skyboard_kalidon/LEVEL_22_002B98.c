/* USA LEVEL_22.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_002A20.c
   (LEVEL_16.REL 0x002A20), placed at 0x002B98..+476. Calls and data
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

extern Glob *D_0014E5D4;
extern int D_0014E5D8;
extern float D_0014E5DC;

extern void func_003380(int a, int b, float x, float y);
extern void func_0035B8(float x, int a, float y, int b);
extern void func_003990(void);
extern void func_003BB0(void);
extern void func_004368(void);
extern void func_0048A8(void);
extern void func_004A58(void);
extern void func_003E18(void);
extern void func_005EE0(void);
extern void func_005C68(void);
extern int func_006F28(float f);
extern void func_007960(void);
extern void func_008FF0(void);
extern void func_00A0A0(void);
extern void func_009328(void);
extern void func_00A440(void);
extern void func_00A478(void);
extern void func_00AB88(void);

Glob *func_002A20(void)
{
    int i = 0;
    float base = D_0014E5D4->base;
    float a;
    float t;

    for (;;) {
        t = D_0014E5D4->f0;
        func_003990();
        func_003BB0();
        func_004368();
        func_0048A8();
        func_004A58();
        func_003E18();
        func_005EE0();
        func_005C68();
        if (i >= D_0014E5D8) {
            D_0014E5D4->state = 5;
            break;
        }
        if (func_006F28(t)) {
            break;
        }
        a = (base - 3.1415927f) + (1.0f - 2.0f * (float)(i & 1)) * D_0014E5DC * (float)(i >> 1);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        i++;
        func_003380(1000, 3, a, 0.0f);
        func_0035B8(D_0014E5D4->f1, 1000, 0.0f, 3);
    }
    func_007960();
    func_008FF0();
    func_00A0A0();
    func_009328();
    func_00A440();
    func_00A478();
    func_00AB88();
    return D_0014E5D4;
}
