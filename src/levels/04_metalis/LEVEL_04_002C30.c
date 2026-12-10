/* USA LEVEL_04.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_002A20.c
   (LEVEL_16.REL 0x002A20), placed at 0x002C30..+476. Calls and data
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

extern Glob *D_002083D4;
extern int D_002083D8;
extern float D_002083DC;

extern void func_003408(int a, int b, float x, float y);
extern void func_003640(float x, int a, float y, int b);
extern void func_003A40(void);
extern void func_003C60(void);
extern void func_004418(void);
extern void func_004958(void);
extern void func_004B08(void);
extern void func_003EC8(void);
extern void func_005F90(void);
extern void func_005D18(void);
extern int func_006FD8(float f);
extern void func_007A10(void);
extern void func_0090A0(void);
extern void func_00A150(void);
extern void func_0093D8(void);
extern void func_00A4F0(void);
extern void func_00A528(void);
extern void func_00AC38(void);

Glob *func_002A20(void)
{
    int i = 0;
    float base = D_002083D4->base;
    float a;
    float t;

    for (;;) {
        t = D_002083D4->f0;
        func_003A40();
        func_003C60();
        func_004418();
        func_004958();
        func_004B08();
        func_003EC8();
        func_005F90();
        func_005D18();
        if (i >= D_002083D8) {
            D_002083D4->state = 5;
            break;
        }
        if (func_006FD8(t)) {
            break;
        }
        a = (base - 3.1415927f) + (1.0f - 2.0f * (float)(i & 1)) * D_002083DC * (float)(i >> 1);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        i++;
        func_003408(1000, 3, a, 0.0f);
        func_003640(D_002083D4->f1, 1000, 0.0f, 3);
    }
    func_007A10();
    func_0090A0();
    func_00A150();
    func_0093D8();
    func_00A4F0();
    func_00A528();
    func_00AC38();
    return D_002083D4;
}
