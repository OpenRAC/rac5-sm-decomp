/* USA LEVEL_10.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_002A20.c
   (LEVEL_16.REL 0x002A20), placed at 0x002BD8..+476. Calls and data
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

extern Glob *D_001F8254;
extern int D_001F8258;
extern float D_001F825C;

extern void func_0033B0(int a, int b, float x, float y);
extern void func_0035E8(float x, int a, float y, int b);
extern void func_0039D0(void);
extern void func_003BF0(void);
extern void func_0043A8(void);
extern void func_0048E8(void);
extern void func_004A98(void);
extern void func_003E58(void);
extern void func_005F20(void);
extern void func_005CA8(void);
extern int func_006F68(float f);
extern void func_0079A0(void);
extern void func_009030(void);
extern void func_00A0E0(void);
extern void func_009368(void);
extern void func_00A480(void);
extern void func_00A4B8(void);
extern void func_00ABC8(void);

Glob *func_002A20(void)
{
    int i = 0;
    float base = D_001F8254->base;
    float a;
    float t;

    for (;;) {
        t = D_001F8254->f0;
        func_0039D0();
        func_003BF0();
        func_0043A8();
        func_0048E8();
        func_004A98();
        func_003E58();
        func_005F20();
        func_005CA8();
        if (i >= D_001F8258) {
            D_001F8254->state = 5;
            break;
        }
        if (func_006F68(t)) {
            break;
        }
        a = (base - 3.1415927f) + (1.0f - 2.0f * (float)(i & 1)) * D_001F825C * (float)(i >> 1);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        i++;
        func_0033B0(1000, 3, a, 0.0f);
        func_0035E8(D_001F8254->f1, 1000, 0.0f, 3);
    }
    func_0079A0();
    func_009030();
    func_00A0E0();
    func_009368();
    func_00A480();
    func_00A4B8();
    func_00ABC8();
    return D_001F8254;
}
