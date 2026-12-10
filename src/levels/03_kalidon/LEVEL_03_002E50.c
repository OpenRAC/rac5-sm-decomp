/* USA LEVEL_03.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_002A20.c
   (LEVEL_16.REL 0x002A20), placed at 0x002E50..+476. Calls and data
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

extern Glob *D_002078D4;
extern int D_002078D8;
extern float D_002078DC;

extern void func_003638(int a, int b, float x, float y);
extern void func_003870(float x, int a, float y, int b);
extern void func_003C48(void);
extern void func_003E68(void);
extern void func_004620(void);
extern void func_004B60(void);
extern void func_004D10(void);
extern void func_0040D0(void);
extern void func_006198(void);
extern void func_005F20(void);
extern int func_0071E0(float f);
extern void func_007C18(void);
extern void func_0092A8(void);
extern void func_00A358(void);
extern void func_0095E0(void);
extern void func_00A6F8(void);
extern void func_00A730(void);
extern void func_00AE40(void);

Glob *func_002A20(void)
{
    int i = 0;
    float base = D_002078D4->base;
    float a;
    float t;

    for (;;) {
        t = D_002078D4->f0;
        func_003C48();
        func_003E68();
        func_004620();
        func_004B60();
        func_004D10();
        func_0040D0();
        func_006198();
        func_005F20();
        if (i >= D_002078D8) {
            D_002078D4->state = 5;
            break;
        }
        if (func_0071E0(t)) {
            break;
        }
        a = (base - 3.1415927f) + (1.0f - 2.0f * (float)(i & 1)) * D_002078DC * (float)(i >> 1);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        i++;
        func_003638(1000, 3, a, 0.0f);
        func_003870(D_002078D4->f1, 1000, 0.0f, 3);
    }
    func_007C18();
    func_0092A8();
    func_00A358();
    func_0095E0();
    func_00A6F8();
    func_00A730();
    func_00AE40();
    return D_002078D4;
}
