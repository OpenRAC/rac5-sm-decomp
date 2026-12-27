/* RAC5 role
 * Symbol: func_143CF8
 * Name: InitBeeMineThrow
 * Kind: descriptive
 * Subsystem: Weapons / Bee Mine Glove
 * Confidence: high
 * Behavior: Resets the shared vector and sets up the mine trajectory for a nonnull
 *   argument and ID 0xFFFF. Sets the drop to 1.25 and launch speed to 0.96.
 * Evidence: func_1438D8 uses gravity from D_0039AD70 to reach a lower landing point and
 *   passes the fixed speed to func_140D90 otherwise.
 * Scope: SCES_550.19, LEVEL_10.REL + 0x145010
 */
typedef struct { float f[2]; int flag; } Vec12;
typedef struct { int a, b, c; float d; } Head;
typedef struct {
    Vec12 v;
    float f0C, f10, f14, f18, f1C, f20;
    unsigned char f24;
} Body;

extern Head D_0039AD60;
extern Body D_0039AD70;
extern float D_002254E8;
extern Vec12 D_002256F0;
extern void *memset(void *s, int c, unsigned int n);

void func_143CF8(void *p, int flag) {
    if (flag == 0xFFFF && p != 0) {
        D_0039AD60.a = 0;
        D_0039AD60.b = 0;
        D_0039AD60.c = 0;
        D_0039AD60.d = 1.0f;
        memset(&D_0039AD70, 0, 40);
        D_0039AD70.v = D_002256F0;
        D_0039AD70.f0C = 1.25f;
        D_0039AD70.f10 = D_002254E8;
        D_0039AD70.f14 = 0.96f;
        D_0039AD70.f18 = 0.7f;
        D_0039AD70.f1C = 0.99215674f;
        D_0039AD70.f20 = -0.125f;
        D_0039AD70.f24 = 1;
    }
}
