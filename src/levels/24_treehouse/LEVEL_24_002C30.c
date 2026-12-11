/* USA LEVEL_24.REL copy of the accepted LEVEL_16.REL source src/levels/16_multiplayer_01/LEVEL_16_002A20.c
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

extern Glob *D_001BFED4;
extern int D_001BFED8;
extern float D_001BFEDC;

extern void func_003408(int a, int b, float x, float y);
extern void func_003640(float x, int a, float y, int b);
extern void func_003A18(void);
extern void func_003C38(void);
extern void func_0043F0(void);
extern void func_004930(void);
extern void func_004AE0(void);
extern void func_003EA0(void);
extern void func_005F68(void);
extern void func_005CF0(void);
extern int func_006FB0(float f);
extern void func_0079E8(void);
extern void func_009078(void);
extern void func_00A128(void);
extern void func_0093B0(void);
extern void func_00A4C8(void);
extern void func_00A500(void);
extern void func_00AC10(void);

Glob *func_002A20(void)
{
    int i = 0;
    float base = D_001BFED4->base;
    float a;
    float t;

    for (;;) {
        t = D_001BFED4->f0;
        func_003A18();
        func_003C38();
        func_0043F0();
        func_004930();
        func_004AE0();
        func_003EA0();
        func_005F68();
        func_005CF0();
        if (i >= D_001BFED8) {
            D_001BFED4->state = 5;
            break;
        }
        if (func_006FB0(t)) {
            break;
        }
        a = (base - 3.1415927f) + (1.0f - 2.0f * (float)(i & 1)) * D_001BFEDC * (float)(i >> 1);
        if (a > 3.1415927f) {
            a -= 6.2831855f;
        } else if (a < -3.1415927f) {
            a += 6.2831855f;
        }
        i++;
        func_003408(1000, 3, a, 0.0f);
        func_003640(D_001BFED4->f1, 1000, 0.0f, 3);
    }
    func_0079E8();
    func_009078();
    func_00A128();
    func_0093B0();
    func_00A4C8();
    func_00A500();
    func_00AC10();
    return D_001BFED4;
}
