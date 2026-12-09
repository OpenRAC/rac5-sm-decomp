/* USA LEVEL_07.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_002A20.c
   (LEVEL_16.REL 0x002A20), placed at 0x002E28..+476. Calls and data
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

extern Glob *D_00203554;
extern int D_00203558;
extern float D_0020355C;

extern void func_003600(int a, int b, float x, float y);
extern void func_003838(float x, int a, float y, int b);
extern void func_003C10(void);
extern void func_003E30(void);
extern void func_0045E8(void);
extern void func_004B28(void);
extern void func_004CD8(void);
extern void func_004098(void);
extern void func_006160(void);
extern void func_005EE8(void);
extern int func_0071A8(float f);
extern void func_007BE0(void);
extern void func_009270(void);
extern void func_00A320(void);
extern void func_0095A8(void);
extern void func_00A6C0(void);
extern void func_00A6F8(void);
extern void func_00AE08(void);

Glob *func_002A20(void)
{
    int i = 0;
    float base = D_00203554->base;
    float a;
    float t;

    for (;;) {
        t = D_00203554->f0;
        func_003C10();
        func_003E30();
        func_0045E8();
        func_004B28();
        func_004CD8();
        func_004098();
        func_006160();
        func_005EE8();
        if (i >= D_00203558) {
            D_00203554->state = 5;
            break;
        }
        if (func_0071A8(t)) {
            break;
        }
        a = (base - 3.1415927f) + (1.0f - 2.0f * (float)(i & 1)) * D_0020355C * (float)(i >> 1);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        i++;
        func_003600(1000, 3, a, 0.0f);
        func_003838(D_00203554->f1, 1000, 0.0f, 3);
    }
    func_007BE0();
    func_009270();
    func_00A320();
    func_0095A8();
    func_00A6C0();
    func_00A6F8();
    func_00AE08();
    return D_00203554;
}
