/* RAC5 role
 * Symbol: func_149C20
 * Name: InitBeeMineThrow
 * Kind: descriptive
 * Subsystem: Weapons / Bee Mine Glove
 * Confidence: high
 * Behavior: Resets the shared vector and sets up the mine trajectory for a nonnull
 *   argument and ID 0xFFFF. Sets the drop to 1.25 and launch speed to 0.96.
 * Evidence: func_1464D8 uses gravity from D_00391A30 to reach a lower landing point and
 *   passes the fixed speed to func_143990 otherwise.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x14AF28
 */
typedef struct { float f[2]; int flag; } Vec12;
typedef struct { int a, b, c; float d; } Head;
typedef struct {
    Vec12 v;
    float f0C, f10, f14, f18, f1C, f20;
    unsigned char f24;
} Body;

extern Head D_003A7330;
extern Body D_003A7340;
extern float D_00231418;
extern Vec12 D_00231620;
extern void *memset(void *s, int c, unsigned int n);

void func_149C20(void *p, int flag) {
    if (flag == 0xFFFF && p != 0) {
        D_003A7330.a = 0;
        D_003A7330.b = 0;
        D_003A7330.c = 0;
        D_003A7330.d = 1.0f;
        memset(&D_003A7340, 0, 40);
        D_003A7340.v = D_00231620;
        D_003A7340.f0C = 1.25f;
        D_003A7340.f10 = D_00231418;
        D_003A7340.f14 = 0.96f;
        D_003A7340.f18 = 0.7f;
        D_003A7340.f1C = 0.99215674f;
        D_003A7340.f20 = -0.125f;
        D_003A7340.f24 = 1;
    }
}
