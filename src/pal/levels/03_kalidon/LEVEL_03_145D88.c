/* RAC5 role
 * Symbol: func_145D88
 * Name: InitBeeMineThrow
 * Kind: descriptive
 * Subsystem: Weapons / Bee Mine Glove
 * Confidence: high
 * Behavior: Resets the shared vector and sets up the mine trajectory for a nonnull
 *   argument and ID 0xFFFF. Sets the drop to 1.25 and launch speed to 0.96.
 * Evidence: func_145968 uses gravity from D_003AC900 to reach a lower landing point and
 *   passes the fixed speed to func_142E20 otherwise.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1470A0
 */
typedef struct { float f[2]; int flag; } Vec12;
typedef struct { int a, b, c; float d; } Head;
typedef struct {
    Vec12 v;
    float f0C, f10, f14, f18, f1C, f20;
    unsigned char f24;
} Body;

extern Head D_003AC8F0;
extern Body D_003AC900;
extern float D_00235918;
extern Vec12 D_00235B20;
extern void *memset(void *s, int c, unsigned int n);

void func_145D88(void *p, int flag) {
    if (flag == 0xFFFF && p != 0) {
        D_003AC8F0.a = 0;
        D_003AC8F0.b = 0;
        D_003AC8F0.c = 0;
        D_003AC8F0.d = 1.0f;
        memset(&D_003AC900, 0, 40);
        D_003AC900.v = D_00235B20;
        D_003AC900.f0C = 1.25f;
        D_003AC900.f10 = D_00235918;
        D_003AC900.f14 = 0.96f;
        D_003AC900.f18 = 0.7f;
        D_003AC900.f1C = 0.99215674f;
        D_003AC900.f20 = -0.125f;
        D_003AC900.f24 = 1;
    }
}
