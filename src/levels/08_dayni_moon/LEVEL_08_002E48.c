/* USA LEVEL_08.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_002A20.c
   (LEVEL_16.REL 0x002A20), placed at 0x002E48..+476. Calls and data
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

extern Glob *D_00237DD4;
extern int D_00237DD8;
extern float D_00237DDC;

extern void func_003630(int a, int b, float x, float y);
extern void func_003868(float x, int a, float y, int b);
extern void func_003C78(void);
extern void func_003E98(void);
extern void func_004650(void);
extern void func_004B90(void);
extern void func_004D40(void);
extern void func_004100(void);
extern void func_0061C8(void);
extern void func_005F50(void);
extern int func_007210(float f);
extern void func_007C48(void);
extern void func_0092D8(void);
extern void func_00A388(void);
extern void func_009610(void);
extern void func_00A728(void);
extern void func_00A760(void);
extern void func_00AE70(void);

Glob *func_002A20(void)
{
    int i = 0;
    float base = D_00237DD4->base;
    float a;
    float t;

    for (;;) {
        t = D_00237DD4->f0;
        func_003C78();
        func_003E98();
        func_004650();
        func_004B90();
        func_004D40();
        func_004100();
        func_0061C8();
        func_005F50();
        if (i >= D_00237DD8) {
            D_00237DD4->state = 5;
            break;
        }
        if (func_007210(t)) {
            break;
        }
        a = (base - 3.1415927f) + (1.0f - 2.0f * (float)(i & 1)) * D_00237DDC * (float)(i >> 1);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        i++;
        func_003630(1000, 3, a, 0.0f);
        func_003868(D_00237DD4->f1, 1000, 0.0f, 3);
    }
    func_007C48();
    func_0092D8();
    func_00A388();
    func_009610();
    func_00A728();
    func_00A760();
    func_00AE70();
    return D_00237DD4;
}
