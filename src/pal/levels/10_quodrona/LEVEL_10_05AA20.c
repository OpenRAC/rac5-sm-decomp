/* RAC5 role
 * Symbol: func_05AA20
 * Name: UpdateGrindrailView
 * Kind: inferred
 * Subsystem: Camera
 * Confidence: medium
 * Behavior: Applies the stored view settings until player state 0x37 latches a flag.
 *   Optionally lowers a target value by 0.24 toward zero.
 * Evidence: GrindrailLock calls this routine. Separate flags gate the camera calls and
 *   the clamped decrease, whose visual effect is uncertain.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x05ABA8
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

extern unsigned char D_001FD834;
extern State D_00242310;
extern World D_0023E540;

extern void func_03A4E8(World *w);
extern void func_003668(void *p, int a, int b, float f);
extern void func_003498(int a, float f0, float f1, int b);
extern void func_0034C8(int a, float f0, float f1, int b);
extern void func_0035E8(float f0, int a, float f1, int b);
extern void func_003960(int a);

void func_05AA20(void)
{
    Target *t;
    float v;
    float z;
    float *pv;
    float *pz;
    float *p;

    if (D_001FD834 == 0) {
        return;
    }
    if (D_00242310.b04 == 0) {
        return;
    }
    if (D_0023E540.h100 == 0x37) {
        D_00242310.b05 = 1;
    }
    if (D_00242310.b05 == 0) {
        func_03A4E8(&D_0023E540);
        func_003668(D_00242310.blk08, 0, 2, 1.0f);
        func_003498(0, D_00242310.f14, 1.0f, 1);
        func_0034C8(0, D_00242310.f18, 1.0f, 1);
        func_0035E8(D_00242310.f1C, 0, 1.0f, 1);
    }
    if (D_00242310.b20 != 0) {
        t = D_0023E540.target;
        if (t != 0) {
            v = t->f14 - 0.23999998f;
            z = 0.0f;
            pv = &v;
            pz = &z;
            p = (z < v) ? pv : pz;
            t->f14 = *p;
        }
    }
    func_003960(0);
}
