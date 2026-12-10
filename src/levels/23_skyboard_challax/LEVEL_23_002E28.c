/* USA LEVEL_23.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_002A20.c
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

extern Glob *D_001C2654;
extern int D_001C2658;
extern float D_001C265C;

extern void func_003610(int a, int b, float x, float y);
extern void func_003848(float x, int a, float y, int b);
extern void func_003C20(void);
extern void func_003E40(void);
extern void func_0045F8(void);
extern void func_004B38(void);
extern void func_004CE8(void);
extern void func_0040A8(void);
extern void func_006170(void);
extern void func_005EF8(void);
extern int func_0071B8(float f);
extern void func_007BF0(void);
extern void func_009280(void);
extern void func_00A330(void);
extern void func_0095B8(void);
extern void func_00A6D0(void);
extern void func_00A708(void);
extern void func_00AE18(void);

Glob *func_002A20(void)
{
    int i = 0;
    float base = D_001C2654->base;
    float a;
    float t;

    for (;;) {
        t = D_001C2654->f0;
        func_003C20();
        func_003E40();
        func_0045F8();
        func_004B38();
        func_004CE8();
        func_0040A8();
        func_006170();
        func_005EF8();
        if (i >= D_001C2658) {
            D_001C2654->state = 5;
            break;
        }
        if (func_0071B8(t)) {
            break;
        }
        a = (base - 3.1415927f) + (1.0f - 2.0f * (float)(i & 1)) * D_001C265C * (float)(i >> 1);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        i++;
        func_003610(1000, 3, a, 0.0f);
        func_003848(D_001C2654->f1, 1000, 0.0f, 3);
    }
    func_007BF0();
    func_009280();
    func_00A330();
    func_0095B8();
    func_00A6D0();
    func_00A708();
    func_00AE18();
    return D_001C2654;
}
