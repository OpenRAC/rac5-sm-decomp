/* RAC5 role
 * Symbol: func_058A18
 * Name: UpdateGrindrailView
 * Kind: inferred
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Applies the stored view settings until player state 0x37 latches a flag.
 *   Optionally lowers a target value by 0.24 toward zero.
 * Evidence: GrindrailLock calls this routine. Separate flags gate the camera calls and
 *   the clamped decrease, whose visual effect is uncertain.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x058BA0
 */
typedef struct {
    char pad00[4];
    unsigned char b04;
    unsigned char b05;
    char pad06[2];
    char blk08[0xC];
    float f14;
    float f18;
    float f1C;
    unsigned char b20;
} State;

typedef struct {
    char pad00[0x14];
    float f14;
} Target;

typedef struct {
    char pad000[0x100];
    short h100;
    char pad102[0xCF0 - 0x102];
    Target *target;
} World;

extern unsigned char D_001E3734;
extern State D_00225C90;
extern World D_00221EC0;

extern void func_038528(World *w);
extern void func_0038B8(void *p, int a, int b, float f);
extern void func_0036E8(int a, float f0, float f1, int b);
extern void func_003718(int a, float f0, float f1, int b);
extern void func_003838(float f0, int a, float f1, int b);
extern void func_003BA0(int a);

void func_058A18(void)
{
    Target *t;
    float v;
    float z;
    float *pv;
    float *pz;
    float *p;

    if (D_001E3734 == 0) {
        return;
    }
    if (D_00225C90.b04 == 0) {
        return;
    }
    if (D_00221EC0.h100 == 0x37) {
        D_00225C90.b05 = 1;
    }
    if (D_00225C90.b05 == 0) {
        func_038528(&D_00221EC0);
        func_0038B8(D_00225C90.blk08, 0, 2, 1.0f);
        func_0036E8(0, D_00225C90.f14, 1.0f, 1);
        func_003718(0, D_00225C90.f18, 1.0f, 1);
        func_003838(D_00225C90.f1C, 0, 1.0f, 1);
    }
    if (D_00225C90.b20 != 0) {
        t = D_00221EC0.target;
        if (t != 0) {
            v = t->f14 - 0.23999998f;
            z = 0.0f;
            pv = &v;
            pz = &z;
            p = (z < v) ? pv : pz;
            t->f14 = *p;
        }
    }
    func_003BA0(0);
}
