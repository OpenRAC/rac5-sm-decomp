/* RAC5 role
 * Symbol: func_1422E8
 * Name: InitBeeMineThrow
 * Kind: descriptive
 * Subsystem: Weapons / Bee Mine Glove
 * Confidence: high
 * Behavior: Resets the shared vector and sets up the mine trajectory for a nonnull
 *   argument and ID 0xFFFF. Sets the drop to 1.25 and launch speed to 0.96.
 * Evidence: func_141EC8 uses gravity from D_0037D8F0 to reach a lower landing point and
 *   passes the fixed speed to func_13F380 otherwise.
 * Scope: SCES_550.19, LEVEL_05.REL + 0x1435F0
 */
typedef struct { float f[2]; int flag; } Vec12;
typedef struct { int a, b, c; float d; } Head;
typedef struct {
    Vec12 v;
    float f0C, f10, f14, f18, f1C, f20;
    unsigned char f24;
} Body;

extern Head D_0037D8E0;
extern Body D_0037D8F0;
extern float D_0020B3C8;
extern Vec12 D_0020B5D0;
extern void *memset(void *s, int c, unsigned int n);

void func_1422E8(void *p, int flag) {
    if (flag == 0xFFFF && p != 0) {
        D_0037D8E0.a = 0;
        D_0037D8E0.b = 0;
        D_0037D8E0.c = 0;
        D_0037D8E0.d = 1.0f;
        memset(&D_0037D8F0, 0, 40);
        D_0037D8F0.v = D_0020B5D0;
        D_0037D8F0.f0C = 1.25f;
        D_0037D8F0.f10 = D_0020B3C8;
        D_0037D8F0.f14 = 0.96f;
        D_0037D8F0.f18 = 0.7f;
        D_0037D8F0.f1C = 0.99215674f;
        D_0037D8F0.f20 = -0.125f;
        D_0037D8F0.f24 = 1;
    }
}
