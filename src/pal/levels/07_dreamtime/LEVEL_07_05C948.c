/* RAC5 role
 * Symbol: func_05C948
 * Name: UpdateGrindrailView
 * Kind: inferred
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Applies the stored view settings until player state 0x37 latches a flag.
 *   Optionally lowers a target value by 0.24 toward zero.
 * Evidence: GrindrailLock calls this routine. Separate flags gate the camera calls and
 *   the clamped decrease, whose visual effect is uncertain.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x05CAD0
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

extern unsigned char D_00208B34;
extern State D_0024E810;
extern World D_0024AA40;

extern void func_03C3B0(World *w);
extern void func_0038B8(void *p, int a, int b, float f);
extern void func_0036E8(int a, float f0, float f1, int b);
extern void func_003718(int a, float f0, float f1, int b);
extern void func_003838(float f0, int a, float f1, int b);
extern void func_003BA0(int a);

void func_05C948(void)
{
    Target *t;
    float v;
    float z;
    float *pv;
    float *pz;
    float *p;

    if (D_00208B34 == 0) {
        return;
    }
    if (D_0024E810.b04 == 0) {
        return;
    }
    if (D_0024AA40.h100 == 0x37) {
        D_0024E810.b05 = 1;
    }
    if (D_0024E810.b05 == 0) {
        func_03C3B0(&D_0024AA40);
        func_0038B8(D_0024E810.blk08, 0, 2, 1.0f);
        func_0036E8(0, D_0024E810.f14, 1.0f, 1);
        func_003718(0, D_0024E810.f18, 1.0f, 1);
        func_003838(D_0024E810.f1C, 0, 1.0f, 1);
    }
    if (D_0024E810.b20 != 0) {
        t = D_0024AA40.target;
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
